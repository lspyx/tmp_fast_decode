import xml.etree.ElementTree as ET
import sys
import os

# Пространство имен FAST шаблонов
NS = {'td': 'http://www.fixprotocol.org/ns/fast/td/1.1'}

# Типы данных FAST и их C++ эквиваленты в вашем парсере
TYPE_MAP = {
    'int32': 'Int32',
    'uInt32': 'UInt32',
    'int64': 'Int64',
    'uInt64': 'UInt64',
    'decimal': 'Decimal',
    'string': 'String',
    'byteVector': 'ByteVector',
    'sequence': 'Sequence'
}

def error(msg):
    print(f"\033[91mError: {msg}\033[0m", file=sys.stderr)
    sys.exit(1)

def get_attr(el, name, default=None):
    return el.attrib.get(name, default)

def parse_operator(el):
    ops = ['constant', 'default', 'copy', 'increment', 'delta', 'tail']
    found_op = "Operator::None"

    for op in ops:
        child = el.find(f"td:{op}", NS)
        if child is not None:
            if op == 'tail':
                error(f"Field '{get_attr(el, 'name')}' uses 'tail' operator, which is not supported.")
            if 'dictionary' in child.attrib:
                 error(f"Field '{get_attr(el, 'name')}' uses explicit dictionary '{child.attrib['dictionary']}'. Complex dictionaries are not supported.")

            op_map = {
                'constant': 'Operator::Constant',
                'default': 'Operator::Default',
                'copy': 'Operator::Copy',
                'increment': 'Operator::Increment',
                'delta': 'Operator::Delta'
            }
            return op_map[op]
    return found_op

def is_optional(el):
    return get_attr(el, 'presence') == 'optional'

def parse_fields(elem_list, depth=0):
    fields = []
    for child in elem_list:
        tag_name = child.tag.split('}')[-1]

        if tag_name in TYPE_MAP:
            name = get_attr(child, 'name')
            if not name: continue

            if 'dictionary' in child.attrib:
                 error(f"Field '{name}' uses explicit dictionary. Not supported.")

            field_info = {
                'tag': tag_name,
                'name': name,
                'optional': is_optional(child),
                'operator': parse_operator(child),
                'children': []
            }

            if tag_name == 'string':
                charset = get_attr(child, 'charset')
                if charset == 'unicode':
                    field_info['cpp_meta_type'] = 'UnicodeString'
                else:
                    field_info['cpp_meta_type'] = 'String'
            elif tag_name == 'byteVector':
                field_info['cpp_meta_type'] = 'ByteVector'
            elif tag_name == 'sequence':
                field_info['cpp_meta_type'] = 'Sequence'
                len_tag = child.find('td:length', NS)
                if len_tag is not None:
                    len_name = get_attr(len_tag, 'name')
                    field_info['length_name'] = len_name
                else:
                    field_info['length_name'] = name + "Length"

                sub_elements = [c for c in child if c.tag.split('}')[-1] != 'length']
                field_info['children'] = parse_fields(sub_elements, depth + 1)
            elif tag_name == 'decimal':
                field_info['cpp_meta_type'] = 'Decimal'
            else:
                field_info['cpp_meta_type'] = TYPE_MAP[tag_name]

            fields.append(field_info)
    return fields

def generate_cpp_meta(fields):
    lines = []
    for f in fields:
        name = f['name']
        meta_type = f['cpp_meta_type']
        op = f['operator']
        is_opt = "true" if f['optional'] else "false"

        if meta_type == 'Sequence':
            len_name = f.get('length_name', 'Len')
            len_def = f'UInt32<"{len_name}">'
            children_meta = generate_cpp_meta(f['children'])
            children_str = ",\n            ".join(children_meta)
            line = f'Sequence<\n            {len_def},\n            {children_str}>'
            lines.append(line)
        elif meta_type == 'Decimal':
            line = f'Decimal<"{name}", {op}, {op}, {op}, {is_opt}>'
            lines.append(line)
        else:
            line = f'{meta_type}<"{name}", {op}, {is_opt}>'
            lines.append(line)
    return lines

def generate_view_struct(struct_name, fields, base_tuple_type, indent="    "):
    # Генерирует структуру-обертку (View) с методами доступа
    lines = []
    lines.append(f"{indent}struct {struct_name} {{");
    lines.append(f"{indent}    const {base_tuple_type}& m_data;");
    lines.append(f"{indent}    {struct_name}(const {base_tuple_type}& data) : m_data(data) {{}}");
    lines.append("");

    idx = 0
    for f in fields:
        fname = f['name']
        ftype = f['cpp_meta_type']

        if ftype == 'Sequence':
            row_view_name = f"{fname}RowView"

            # --- FIX: Используем std::tuple_element_t от base_tuple_type (локального кортежа),
            # а не MetaTuple (глобального) ---

            # Тип поля в кортеже (это std::vector<Row>)
            seq_field_type = f"typename std::tuple_element_t<{idx}, {base_tuple_type}>"
            # Тип элемента вектора (Row)
            row_tuple_type = f"typename {seq_field_type}::value_type"

            # Генерируем View для элемента последовательности
            view_code = generate_view_struct(row_view_name, f['children'], row_tuple_type, indent + "    ")
            lines.extend(view_code)

            # Метод доступа к последовательности
            lines.append(f"{indent}    // Sequence: {fname}")
            lines.append(f"{indent}    struct {fname}SequenceView {{");
            lines.append(f"{indent}        const {seq_field_type}& seq_data;");
            lines.append(f"{indent}        size_t size() const {{ return seq_data.size(); }}");
            lines.append(f"{indent}        {row_view_name} operator[](size_t i) const {{ return {row_view_name}(seq_data[i]); }}");
            lines.append(f"{indent}        // Iterator support");
            lines.append(f"{indent}        struct Iterator {{");
            lines.append(f"{indent}            typename {seq_field_type}::const_iterator it;");
            lines.append(f"{indent}            bool operator!=(const Iterator& other) const {{ return it != other.it; }}");
            lines.append(f"{indent}            void operator++() {{ ++it; }}");
            lines.append(f"{indent}            {row_view_name} operator*() const {{ return {row_view_name}(*it); }}");
            lines.append(f"{indent}        }};");
            lines.append(f"{indent}        Iterator begin() const {{ return {{seq_data.begin()}}; }}");
            lines.append(f"{indent}        Iterator end() const {{ return {{seq_data.end()}}; }}");
            lines.append(f"{indent}    }};");
            lines.append(f"{indent}    {fname}SequenceView {fname}() const {{ return {fname}SequenceView{{std::get<{idx}>(m_data)}}; }}");

        else:
            # Обычное поле
            lines.append(f"{indent}    auto {fname}() const {{ return std::get<{idx}>(m_data); }}");

        idx += 1

    lines.append(f"{indent}}};");
    return lines

def main():
    if len(sys.argv) < 2:
        print("Usage: python fast_gen.py <templates.xml>")
        sys.exit(1)

    xml_file = sys.argv[1]
    tree = ET.parse(xml_file)
    root = tree.getroot()

    print("// GENERATED FILE. DO NOT EDIT.")
    print("#pragma once")
    print('#include "main.cpp" // Или путь к вашему main.cpp / fast_decoder.h')
    print("")
    print("namespace Generated {")
    print("    using namespace fast::meta;")
    print("")

    templates = root.findall('td:template', NS)

    # 1. Сначала генерируем Мета-типы
    for tmpl in templates:
        t_name = get_attr(tmpl, 'name').replace('-', '_')
        t_id = get_attr(tmpl, 'id')

        print(f"    // Template: {t_name} (ID: {t_id})")
        fields = parse_fields(tmpl)
        meta_lines = generate_cpp_meta(fields)
        print(f"    using Meta_{t_name} = MessageTemplate<{t_id},")
        print("        " + ",\n        ".join(meta_lines))
        print("    >;")
        print("")

    # 2. Генерируем удобные View классы
    for tmpl in templates:
        t_name = get_attr(tmpl, 'name').replace('-', '_')
        fields = parse_fields(tmpl)

        struct_name = t_name
        if len(struct_name) > 0 and struct_name[0].isdigit():
            struct_name = f"_{struct_name}"

        print(f"    struct {struct_name} {{")
        print(f"        using Meta = Meta_{t_name};")
        print(f"        using ValuesTuple = fast::MessageDecoder<Meta>::ValuesTuple;")
        print(f"        ")
        print(f"        ValuesTuple m_values;")
        print(f"        ")

        # Корневой tuple
        idx = 0
        for f in fields:
            fname = f['name']
            if f['cpp_meta_type'] == 'Sequence':
                row_view_name = f"{fname}Row"
                # Используем тип ValuesTuple для извлечения типа строки (1-й уровень вложенности)
                seq_type = f"typename std::tuple_element_t<{idx}, ValuesTuple>"
                row_tuple_type = f"{seq_type}::value_type"

                view_lines = generate_view_struct(row_view_name, f['children'], row_tuple_type, "        ")
                for l in view_lines: print(l)

                # Accessor для Sequence
                print(f"        // Sequence Accessor")
                print(f"        struct {fname}Accessor {{")
                print(f"            const {seq_type}& vec;")
                print(f"            size_t size() const {{ return vec.size(); }}")
                print(f"            {row_view_name} operator[](size_t i) const {{ return {row_view_name}(vec[i]); }}")
                print(f"            struct Iterator {{")
                print(f"                typename {seq_type}::const_iterator it;")
                print(f"                bool operator!=(const Iterator& other) const {{ return it != other.it; }}")
                print(f"                void operator++() {{ ++it; }}")
                print(f"                {row_view_name} operator*() const {{ return {row_view_name}(*it); }}")
                print(f"            }};")
                print(f"            Iterator begin() const {{ return {{vec.begin()}}; }}")
                print(f"            Iterator end() const {{ return {{vec.end()}}; }}")
                print(f"        }};")
                print(f"        {fname}Accessor {fname}() const {{ return {{std::get<{idx}>(m_values)}}; }}")
            else:
                print(f"        auto {fname}() const {{ return std::get<{idx}>(m_values); }}")
            idx += 1

        print("    };")
        print("")

    # 3. Генерируем общий Schema using
    print("    // Combined Schema")
    print("    using AllTemplatesSchema = fast::Schema<")
    t_names = ["Meta_" + get_attr(t, 'name').replace('-', '_') for t in templates]
    print("        " + ",\n        ".join(t_names))
    print("    >;")
    print("}")

if __name__ == "__main__":
    main()
