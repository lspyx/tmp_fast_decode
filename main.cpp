#include <iostream>
#include <type_traits>
#include <utility>
#include <vector>

namespace fast {

template <typename T>
concept Numeric = std::is_arithmetic_v<T>;

template <typename T>
concept FastInteger = std::is_integral_v<T>;

template <typename T>
struct DecodeResult {
    T value;
    const char* next;
};

template <>
struct DecodeResult<void> {
    const char* next;
};

namespace detail {
    inline uint8_t get_byte(const char* ptr)
    {
        return static_cast<uint8_t>(*ptr);
    }
}

template <FastInteger T>
    requires std::is_unsigned_v<T>
[[nodiscard]] inline DecodeResult<T> decode_uint(const char* ptr)
{
    T value {};
    while (true) {
        uint8_t byte = detail::get_byte(ptr);
        value = (value << 7) | (byte & 0x7F);
        ptr++;
        if (byte & 0x80)
            break;
    }
    return { value, ptr };
}

template <FastInteger T>
    requires std::is_signed_v<T>
[[nodiscard]] inline DecodeResult<T> decode_int(const char* ptr)
{
    using UT = std::make_unsigned_t<T>;
    UT raw_value {};

    bool is_negative = detail::get_byte(ptr) & 0x40;
    int shift_accum = 0;
    while (true) {
        uint8_t byte = detail::get_byte(ptr);
        raw_value = (raw_value << 7) | (byte & 0x7F);
        shift_accum += 7;
        ptr++;
        if (byte & 0x80)
            break;
    };

    T result {};
    if (is_negative && shift_accum < sizeof(T) * 8) {
        // sign extension
        const T mask = (~static_cast<T>(0)) << shift_accum;
        result = static_cast<T>(raw_value | static_cast<UT>(mask));
    } else {
        result = static_cast<T>(raw_value);
    }
    return { result, ptr };
}

template <typename OutputIt>
[[nodiscard]] inline DecodeResult<void> decode_string(const char* ptr, OutputIt output)
{
    while (true) {
        uint8_t byte = detail::get_byte(ptr);
        *output = static_cast<char>(byte & 0x7F);
        ++output;
        ptr++;
        if (byte & 0x80)
            break;
    };
    return { ptr };
}

template <FastInteger T>
    requires std::is_unsigned_v<T>
[[nodiscard]]
inline DecodeResult<std::optional<T>> decode_nullable_uint(const char* ptr)
{
    auto [raw_val, next_ptr] = decode_uint<T>(ptr);
    if (raw_val == 0)
        return { std::nullopt, next_ptr };
    return { static_cast<T>(raw_val - 1), next_ptr };
}

template <FastInteger T>
    requires std::is_signed_v<T>
[[nodiscard]]
inline DecodeResult<std::optional<T>> decode_nullable_int(const char* ptr)
{
    auto [raw_val, next_ptr] = decode_int<T>(ptr);
    if (raw_val == 0)
        return { std::nullopt, next_ptr };
    return { static_cast<T>(raw_val - 1), next_ptr };
}

template <typename T>
static auto decode_numeric(const char* ptr)
{
    if constexpr (std::is_unsigned_v<T>)
        return decode_uint<T>(ptr);
    else
        return decode_int<T>(ptr);
}

template <typename T>
static auto decode_nullable_numeric(const char* ptr)
{
    if constexpr (std::is_unsigned_v<T>)
        return decode_nullable_uint<T>(ptr);
    else
        return decode_nullable_int<T>(ptr);
}

template <typename OutputIt>
[[nodiscard]]
inline DecodeResult<void> decode_nullable_string(const char* ptr, OutputIt out, bool& is_null)
{
    uint8_t first_byte = detail::get_byte(ptr);
    if (first_byte == 0x80) {
        is_null = true;
        return { ptr + 1 };
    }

    is_null = false;
    return decode_string(ptr, out);
}

class PresenceMap {
private:
    uint64_t bits_ = 0;
    int bits_remaining_ = 0;

public:
    const char* read(const char* ptr)
    {
        uint64_t value {};
        while (true) {
            uint8_t byte = detail::get_byte(ptr);
            value = (value << 7) | (byte & 0x7F);
            ptr++;
            bits_remaining_ += 7;
            if (byte & 0x80)
                break;
        }
        bits_ = value;
        return ptr;
    }

    bool next()
    {
        if (bits_remaining_ <= 0)
            return false;
        bits_remaining_--;
        return (bits_ >> bits_remaining_) & 1;
    }

    bool test()
    {
        uint8_t test_value = 0b10010001;
        PresenceMap pmap;
        pmap.read(reinterpret_cast<const char*>(&test_value));
        bool answers[8] = {};
        for (int i = 0; i < 8; i++) {
            answers[i] = pmap.next();
            std::cout << answers[i];
        }
        std::cout << std::endl;
        return !answers[0]
            && !answers[1]
            && answers[2]
            && !answers[3]
            && !answers[4]
            && !answers[5]
            && answers[6];
    }
};

namespace meta {
    template <size_t N>
    struct FixedString {
        char buf[N + 1] {};
        consteval FixedString(const char (&str)[N + 1])
        {
            for (size_t i = 0; i < N; ++i)
                buf[i] = str[i];
            buf[N] = '\0';
        }
        constexpr operator char const*() const { return buf; }
        constexpr std::string_view view() const { return { buf, N }; }
    };
    template <unsigned N>
    FixedString(const char (&)[N]) -> FixedString<N - 1>;

    struct FastDecimal {
        int64_t mantissa;
        int32_t exponent;

        FastDecimal& operator+=(const FastDecimal& other)
        {
            if (exponent == other.exponent) {
                mantissa += other.mantissa;
            } else {
                mantissa += other.mantissa;
                exponent = other.exponent;
            }
            return *this;
        }

        friend std::ostream& operator<<(std::ostream& os, const FastDecimal& d)
        {
            return os << d.mantissa << "e" << d.exponent;
        }
    };

    enum class Operator {
        None, // no extra logic
        Copy, // if pmap=1 -> new_value, otherwise -> from dictionary
        Delta, // new_value = from dictionary + delta
        Increment, // if pmap=1 -> new_value, otherwise new_value = from dictionary + 1
        Constant, // always constant, never sent
        Default // if pmap=1 -> new_value, otherwise -> default_value
    };

    struct TypeInt32 { };
    struct TypeUInt32 { };
    struct TypeInt64 { };
    struct TypeUInt64 { };
    struct TypeString { };
    struct TypeSequence { };
    struct TypeDecimal { };

    template <
        FixedString Name,
        typename TypeTag,
        Operator Op = Operator::None,
        bool IsOptional = false>
    struct Field {
        static constexpr auto name = Name;
        using Tag = TypeTag;
        static constexpr Operator op = Op;
        static constexpr bool is_optional = IsOptional;

        static constexpr bool needs_pmap_bit()
        {
            if (Op == Operator::Default
                || Op == Operator::Copy
                || Op == Operator::Increment)
                return true;
            return false;
        }
    };

    template <uint32_t TemplateId, typename... Fields>
    struct MessageTemplate {
        static constexpr uint32_t id = TemplateId;
        static constexpr size_t field_count = sizeof...(Fields);
        using FieldsTuple = std::tuple<Fields...>;
    };

    template <typename Tag>
    struct TagToType;
    template <>
    struct TagToType<TypeInt32> {
        using type = int32_t;
    };
    template <>
    struct TagToType<TypeUInt32> {
        using type = uint32_t;
    };
    template <>
    struct TagToType<TypeInt64> {
        using type = int64_t;
    };
    template <>
    struct TagToType<TypeUInt64> {
        using type = uint64_t;
    };
    template <>
    struct TagToType<TypeString> {
        using type = std::string;
    };
    template <>
    struct TagToType<TypeDecimal> {
        using type = FastDecimal;
    };

    template <typename FieldT>
    struct FieldToCppType {
        using RawType = typename TagToType<typename FieldT::Tag>::type;

        using type = std::conditional_t<
            FieldT::is_optional,
            std::optional<RawType>,
            RawType>;
    };

    template <typename LengthFieldT, typename... SeqFields>
    struct Sequence {
        using Tag = TypeSequence;

        static constexpr auto name = LengthFieldT::name;
        static constexpr bool is_optional = LengthFieldT::is_optional;

        using LengthField = LengthFieldT;
        using ItemsTuple = std::tuple<SeqFields...>;
    };

    template <typename... SeqFields>
    struct SequenceToVector {
        using RowTuple = std::tuple<typename FieldToCppType<SeqFields>::type...>;
        using type = std::vector<RowTuple>;
    };

    template <typename LenT, typename... Items>
    struct FieldToCppType<Sequence<LenT, Items...>> {
        using type = typename SequenceToVector<Items...>::type;
    };

    template <typename FieldT>
    using field_cpp_type_t = typename FieldToCppType<FieldT>::type;

    template <FixedString Name, Operator Op = Operator::None, bool IsOpt = false>
    using Int32 = Field<Name, TypeInt32, Op, IsOpt>;

    template <FixedString Name, Operator Op = Operator::None, bool IsOpt = false>
    using UInt32 = Field<Name, TypeUInt32, Op, IsOpt>;

    template <FixedString Name, Operator Op = Operator::None, bool IsOpt = false>
    using Int64 = Field<Name, TypeInt64, Op, IsOpt>;

    template <FixedString Name, Operator Op = Operator::None, bool IsOpt = false>
    using UInt64 = Field<Name, TypeUInt64, Op, IsOpt>;

    template <FixedString Name, Operator Op = Operator::None, bool IsOpt = false>
    using String = Field<Name, TypeString, Op, IsOpt>;

    template <FixedString Name, Operator Op = Operator::None>
    using Int32Opt = Field<Name, TypeInt32, Op, true>;

    template <FixedString Name, Operator Op = Operator::None>
    using UInt32Opt = Field<Name, TypeUInt32, Op, true>;

    template <FixedString Name, Operator Op = Operator::None>
    using StringOpt = Field<Name, TypeString, Op, true>;

    template <
        FixedString Name,
        Operator MainOp = Operator::None, ///< Для случая <decimal><copy/></decimal>
        Operator ExpOp = Operator::None, ///< Для случая <exponent>...</exponent>
        Operator MantOp = Operator::None, ///< Для случая <mantissa>...</mantissa>
        bool IsOptional = false>
    struct Decimal {
        using Tag = TypeDecimal;
        static constexpr auto name = Name;
        static constexpr bool is_optional = IsOptional;

        static constexpr Operator op = MainOp;
        static constexpr Operator exp_op = ExpOp;
        static constexpr Operator mant_op = MantOp;

        static constexpr bool needs_pmap_bit()
        {
            if (MainOp == Operator::Copy || MainOp == Operator::Default)
                return true;

            bool exp_needs = (ExpOp == Operator::Copy || ExpOp == Operator::Default);
            bool mant_needs = (MantOp == Operator::Copy || MantOp == Operator::Default);
            return exp_needs || mant_needs;
        }
    };
}
template <typename TemplateT>
struct MessageDecoder;

template <typename MetaTuple, typename ValTuple, typename DictTuple, size_t... Is>
static void parse_segment_impl(PresenceMap& pmap, const char*& ptr, ValTuple& values, DictTuple& dict, std::index_sequence<Is...>);
template <typename FieldT, typename ValT>
static void decode_field(PresenceMap& pmap, ValT& value_ref, ValT& dict_ref, const char*& ptr)
{
    std::cout << "Decoding Field: " << FieldT::name.view() << " -> "; // Debug off

    if constexpr (std::is_same_v<typename FieldT::Tag, meta::TypeDecimal>) {
        // === DECIMAL ===
        constexpr auto ExpOp = FieldT::exp_op;
        constexpr auto MantOp = FieldT::mant_op;

        int32_t exponent = 0;
        int64_t mantissa = 0;
        bool exp_present = true;

        // --- 1. Exponent ---
        if constexpr (ExpOp == meta::Operator::Constant) {
            // Constant (Simplified)
            if constexpr (FieldT::is_optional)
                exponent = dict_ref.value_or(meta::FastDecimal { 0, 0 }).exponent;
            else
                exponent = dict_ref.exponent;
            exp_present = false;

        } else if constexpr (ExpOp == meta::Operator::Copy) {
            bool take = true;
            if constexpr (ExpOp == meta::Operator::Copy || ExpOp == meta::Operator::Default)
                take = pmap.next();

            if (!take) {
                // FIX: Проверка на optional перед доступом к словарю
                if constexpr (FieldT::is_optional)
                    exponent = dict_ref.value_or(meta::FastDecimal { 0, 0 }).exponent;
                else
                    exponent = dict_ref.exponent;
                exp_present = false;
            }
        }

        if (exp_present) {
            if constexpr (FieldT::is_optional) {
                auto res = decode_nullable_int<int32_t>(ptr);
                if (!res.value.has_value()) {
                    value_ref = std::nullopt;
                    ptr = res.next;
                    dict_ref = std::nullopt;
                    return;
                }
                exponent = *res.value;
                ptr = res.next;
            } else {
                auto res = decode_int<int32_t>(ptr);
                exponent = res.value;
                ptr = res.next;
            }

            if constexpr (ExpOp == meta::Operator::Delta) {
                // FIX: Проверка на optional для Delta Exponent
                int32_t prev = 0;
                if constexpr (FieldT::is_optional)
                    prev = dict_ref.value_or(meta::FastDecimal { 0, 0 }).exponent;
                else
                    prev = dict_ref.exponent;
                exponent += prev;
            }
        }

        // --- 2. Mantissa ---
        bool mant_present = true;
        if constexpr (MantOp == meta::Operator::Copy) {
            bool take = pmap.next();
            if (!take) {
                // FIX: Проверка на optional для Mantissa Copy
                if constexpr (FieldT::is_optional)
                    mantissa = dict_ref.value_or(meta::FastDecimal { 0, 0 }).mantissa;
                else
                    mantissa = dict_ref.mantissa;
                mant_present = false;
            }
        }

        if (mant_present) {
            auto res = decode_int<int64_t>(ptr);
            int64_t raw_mant = res.value;
            ptr = res.next;

            if constexpr (MantOp == meta::Operator::Delta) {
                // FIX: Проверка на optional для Mantissa Delta
                int64_t prev = 0;
                if constexpr (FieldT::is_optional)
                    prev = dict_ref.value_or(meta::FastDecimal { 0, 0 }).mantissa;
                else
                    prev = dict_ref.mantissa;

                mantissa = prev + raw_mant;
            } else {
                mantissa = raw_mant;
            }
        }

        // 3. Save Result
        meta::FastDecimal result = { mantissa, exponent };
        value_ref = result;
        dict_ref = result;

    } else if constexpr (std::is_same_v<typename FieldT::Tag, meta::TypeSequence>) {
        // === SEQUENCE ===
        using LengthT = typename FieldT::LengthField;
        auto [length_val, new_ptr] = decode_numeric<size_t>(ptr);
        ptr = new_ptr;

        // Debug
        // std::cout << "SeqLen: " << length_val << std::endl;

        value_ref.resize(length_val);
        using RowMetaTuple = typename FieldT::ItemsTuple;
        constexpr auto row_indices = std::make_index_sequence<std::tuple_size_v<RowMetaTuple>> {};
        using RowValTuple = typename ValT::value_type;
        RowValTuple row_dictionary {};

        for (size_t i = 0; i < length_val; ++i) {
            PresenceMap row_pmap;
            ptr = row_pmap.read(ptr);
            auto& row_tuple = value_ref[i];
            parse_segment_impl<RowMetaTuple>(row_pmap, ptr, row_tuple, row_dictionary, row_indices);
        }

    } else if constexpr (std::is_same_v<typename FieldT::Tag, meta::TypeString>) {
        // === STRING ===
        if constexpr (FieldT::op == meta::Operator::Copy) {
            bool take_from_ptr = true;
            if constexpr (FieldT::needs_pmap_bit())
                take_from_ptr = pmap.next();
            if (take_from_ptr) {
                if constexpr (FieldT::is_optional) {
                    bool is_null = false;
                    std::string temp;
                    auto res = decode_nullable_string(ptr, std::back_inserter(temp), is_null);
                    if (is_null)
                        value_ref = std::nullopt;
                    else
                        value_ref = std::move(temp);
                    ptr = res.next;
                } else {
                    ptr = decode_string(ptr, std::back_inserter(value_ref)).next;
                }
                dict_ref = value_ref;
            } else {
                value_ref = dict_ref;
            }
        } else {
            if constexpr (FieldT::is_optional) {
                bool is_null = false;
                std::string temp;
                auto res = decode_nullable_string(ptr, std::back_inserter(temp), is_null);
                if (is_null)
                    value_ref = std::nullopt;
                else
                    value_ref = temp;
                ptr = res.next;
                dict_ref = temp;
            } else {
                ptr = decode_string(ptr, std::back_inserter(value_ref)).next;
            }
        }
    } else if constexpr (std::is_integral_v<typename meta::FieldToCppType<FieldT>::RawType>) {
        // === INT/UINT ===
        using ValType = typename meta::FieldToCppType<FieldT>::RawType;
        using DeltaType = std::conditional_t<std::is_unsigned_v<ValType>, std::make_signed_t<ValType>, ValType>;

        if constexpr (FieldT::op == meta::Operator::Delta) {
            if constexpr (FieldT::is_optional) {
                auto [delta_opt, new_ptr] = decode_nullable_numeric<DeltaType>(ptr);
                ptr = new_ptr;
                auto& prev_opt = dict_ref;
                if (!delta_opt.has_value()) {
                    prev_opt = std::nullopt;
                    value_ref = std::nullopt;
                } else {
                    ValType base = prev_opt.value_or(0);
                    base += *delta_opt;
                    prev_opt = base;
                    value_ref = base;
                }
            } else {
                auto [delta, new_ptr] = decode_int<DeltaType>(ptr);
                ptr = new_ptr;
                auto& prev_value = dict_ref;
                prev_value += delta;
                value_ref = prev_value;
            }
        } else if constexpr (FieldT::op == meta::Operator::Copy) {
            bool take = true;
            if constexpr (FieldT::needs_pmap_bit())
                take = pmap.next();
            if (take) {
                if constexpr (FieldT::is_optional) {
                    auto res = decode_nullable_uint<ValType>(ptr);
                    value_ref = res.value;
                    ptr = res.next;
                } else {
                    auto res = decode_uint<ValType>(ptr);
                    value_ref = res.value;
                    ptr = res.next;
                }
                dict_ref = value_ref;
            } else {
                value_ref = dict_ref;
            }
        } else {
            if constexpr (FieldT::is_optional) {
                auto res = decode_nullable_numeric<ValType>(ptr);
                value_ref = res.value;
                ptr = res.next;
            } else {
                auto res = decode_numeric<ValType>(ptr);
                value_ref = res.value;
                ptr = res.next;
            }
        }
    }

    // === БЕЗОПАСНЫЙ ВЫВОД ===
    if constexpr (!std::is_same_v<typename FieldT::Tag, meta::TypeSequence>) {
        std::cout << "Field: " << FieldT::name.view() << " = ";
        if constexpr (FieldT::is_optional) {
            if (value_ref)
                std::cout << *value_ref;
            else
                std::cout << "NULL";
        } else {
            std::cout << value_ref;
        }
        std::cout << std::endl;
    }
}

template <typename MetaTuple, typename ValTuple, typename DictTuple, size_t... Is>
static void parse_segment_impl(PresenceMap& pmap, const char*& ptr, ValTuple& values, DictTuple& dict, std::index_sequence<Is...>)
{
    (decode_field<std::tuple_element_t<Is, MetaTuple>>(
         pmap,
         std::get<Is>(values),
         std::get<Is>(dict),
         ptr),
        ...);
}

template <uint32_t Id, typename... Fields>
struct MessageDecoder<meta::MessageTemplate<Id, Fields...>> {
    using MetaTuple = std::tuple<Fields...>;
    using ValuesTuple = std::tuple<typename meta::FieldToCppType<Fields>::type...>;

    static DecodeResult<ValuesTuple> parse(const char* ptr)
    {
        ValuesTuple values;
        ValuesTuple dictionary;
        PresenceMap pmap;
        ptr = pmap.read(ptr);
        auto indices = std::make_index_sequence<sizeof...(Fields)> {};
        parse_segment_impl<MetaTuple>(pmap, ptr, values, dictionary, indices);
        return { values, ptr };
    }
};

}

int main()
{
    using namespace fast::meta;

    using MDFeed = MessageTemplate<1,
        String<"Sender">,
        Sequence<
            UInt32<"NoEntries">,
            Decimal<"Price", Operator::None, Operator::Copy, Operator::Delta, false>,
            Int32<"Size", Operator::Delta>>>;
    std::vector<char> buffer = {
        (char)0x80, // Msg PMap

        (char)0xCD, // Sender "M"

        (char)0x82, // Length = 2

        // -- Row 1 --
        (char)0xC0,
        (char)0xFE, // Price Exp (-2)

        // (char)0xE4, // БЫЛО: 100 -> интерпретируется как -28
        (char)0xB2, // СТАЛО: 50 (0x32 | 0x80) -> интерпретируется как 50

        (char)0x85, // Size (5)

        // -- Row 2 --
        (char)0x80,
        (char)0x8A, // Price Mant Delta (+10). 50 + 10 = 60
        (char)0x8A // Size (+10). 5 + 10 = 15
    };

    const char* ptr = buffer.data();

    std::cout << "--- Parsing MDFeed with Sequence ---" << std::endl;
    auto result = fast::MessageDecoder<MDFeed>::parse(ptr);
    auto& t = result.value;

    std::cout << "Sender: " << std::get<0>(t) << std::endl;

    auto& entries = std::get<1>(t);
    std::cout << "Entries Count: " << entries.size() << std::endl;

    for (size_t i = 0; i < entries.size(); ++i) {
        std::cout << "  [" << i << "] Price: " << std::get<0>(entries[i])
                  << ", Size: " << std::get<1>(entries[i]) << std::endl;
    }

    return 0;
}
