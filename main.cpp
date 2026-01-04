#include <iostream>
#include <type_traits>
#include <utility>
#include <variant>
#include <vector>

namespace fast {

template <typename T>
concept Numeric = std::is_arithmetic_v<T>;

template <typename T>
concept FastInteger = std::is_integral_v<T>;

enum class eErrorCode {
    None,
    EndOfBuffer,
    NullMandatoryField,
    Malformed,
    UnknownTemplateId
};

struct ResultState {
    const char* ptr;
    eErrorCode error = eErrorCode::None;

    bool ok() const { return error == eErrorCode::None; }
};

template <typename T>
struct DecodeResult {
    T value;
    ResultState state;
};

template <>
struct DecodeResult<void> {
    ResultState state;
};

namespace detail {
    inline uint8_t get_byte(const char* ptr)
    {
        return static_cast<uint8_t>(*ptr);
    }
}

template <FastInteger T>
    requires std::is_unsigned_v<T>
[[nodiscard]] inline DecodeResult<T> decode_uint(const char* ptr, const char* end_ptr)
{
    T value {};
    while (true) {
        if (ptr >= end_ptr) [[unlikely]]
            return { {}, { ptr, eErrorCode::EndOfBuffer } };

        uint8_t byte = detail::get_byte(ptr);
        value = (value << 7) | (byte & 0x7F);
        ptr++;
        if (byte & 0x80)
            break;
    }
    return { value, { ptr, eErrorCode::None } };
}

template <FastInteger T>
    requires std::is_signed_v<T>
[[nodiscard]] inline DecodeResult<T> decode_int(const char* ptr, const char* end_ptr)
{
    using UT = std::make_unsigned_t<T>;
    UT raw_value {};

    if (ptr >= end_ptr) [[unlikely]]
        return { {}, { ptr, eErrorCode::EndOfBuffer } };

    bool is_negative = detail::get_byte(ptr) & 0x40;
    int shift_accum = 0;

    while (true) {
        if (ptr >= end_ptr) [[unlikely]]
            return { {}, { ptr, eErrorCode::EndOfBuffer } };

        uint8_t byte = detail::get_byte(ptr);
        raw_value = (raw_value << 7) | (byte & 0x7F);
        shift_accum += 7;
        ptr++;

        if (byte & 0x80)
            break;
    }

    T result {};

    if (is_negative && shift_accum < sizeof(T) * 8) {
        const T mask = (~static_cast<T>(0)) << shift_accum;
        result = static_cast<T>(raw_value | static_cast<UT>(mask));
    } else {
        result = static_cast<T>(raw_value);
    }
    return { result, { ptr, eErrorCode::None } };
}

template <typename OutputIt>
[[nodiscard]] inline DecodeResult<void> decode_string(const char* ptr, const char* end_ptr, OutputIt output)
{
    while (true) {
        if (ptr >= end_ptr) [[unlikely]]
            return { ptr, eErrorCode::EndOfBuffer };

        uint8_t byte = detail::get_byte(ptr);
        *output = static_cast<char>(byte & 0x7F);
        ++output;
        ptr++;
        if (byte & 0x80)
            break;
    };
    return { ptr, eErrorCode::None };
}

template <FastInteger T>
    requires std::is_unsigned_v<T>
[[nodiscard]]
inline DecodeResult<std::optional<T>> decode_nullable_uint(const char* ptr, const char* end_ptr)
{
    auto [raw_val, next_ptr] = decode_uint<T>(ptr, end_ptr);
    if (raw_val == 0)
        return { std::nullopt, next_ptr };
    return { static_cast<T>(raw_val - 1), next_ptr };
}

template <FastInteger T>
    requires std::is_signed_v<T>
[[nodiscard]]
inline DecodeResult<std::optional<T>> decode_nullable_int(const char* ptr, const char* end_ptr)
{
    auto [raw_val, state] = decode_int<T>(ptr, end_ptr);
    if (!state.ok())
        return { std::nullopt, state };
    if (raw_val == 0)
        return { std::nullopt, state };
    return { static_cast<T>(raw_val - 1), state };
}

template <typename T>
static auto decode_numeric(const char* ptr, const char* end_ptr)
{
    if constexpr (std::is_unsigned_v<T>)
        return decode_uint<T>(ptr, end_ptr);
    else
        return decode_int<T>(ptr, end_ptr);
}

template <typename T>
static auto decode_nullable_numeric(const char* ptr, const char* end_ptr)
{
    if constexpr (std::is_unsigned_v<T>)
        return decode_nullable_uint<T>(ptr, end_ptr);
    else
        return decode_nullable_int<T>(ptr, end_ptr);
}

template <typename OutputIt>
[[nodiscard]]
inline DecodeResult<void> decode_nullable_string(const char* ptr, const char* end_ptr, OutputIt out, bool& is_null)
{
    uint8_t first_byte = detail::get_byte(ptr);
    if (first_byte == 0x80) {
        is_null = true;
        return { ptr + 1, eErrorCode::None };
    }

    is_null = false;
    return decode_string(ptr, end_ptr, out);
}

[[nodiscard]] inline DecodeResult<std::vector<char>> decode_byte_vector(const char* ptr, const char* end_ptr)
{
    auto [len, state] = decode_uint<uint32_t>(ptr, end_ptr);
    if (!state.ok())
        return { {}, state };

    ptr = state.ptr;

    if (ptr + len > end_ptr) [[unlikely]]
        return { {}, { ptr, eErrorCode::EndOfBuffer } };

    std::vector<char> result(ptr, ptr + len);

    return { result, { ptr + len, eErrorCode::None } };
}

[[nodiscard]] inline DecodeResult<std::optional<std::vector<char>>> decode_nullable_byte_vector(const char* ptr, const char* end_ptr)
{
    auto [len_opt, state] = decode_nullable_uint<uint32_t>(ptr, end_ptr);
    if (!state.ok())
        return { std::nullopt, state };

    ptr = state.ptr;
    if (!len_opt.has_value())
        return { std::nullopt, { ptr, eErrorCode::None } };

    uint32_t len = *len_opt;
    if (ptr + len > end_ptr) [[unlikely]]
        return { std::nullopt, { ptr, eErrorCode::EndOfBuffer } };

    std::vector<char> result(ptr, ptr + len);

    return { result, { ptr + len, eErrorCode::None } };
}

[[nodiscard]] inline DecodeResult<std::string> decode_unicode_string(const char* ptr, const char* end_ptr)
{
    auto [len, state] = decode_uint<uint32_t>(ptr, end_ptr);
    if (!state.ok())
        return { {}, state };

    ptr = state.ptr;
    if (ptr + len > end_ptr) [[unlikely]]
        return { {}, { ptr, eErrorCode::EndOfBuffer } };

    std::string result(ptr, len);
    return { result, { ptr + len, eErrorCode::None } };
}

[[nodiscard]] inline DecodeResult<std::optional<std::string>> decode_nullable_unicode_string(const char* ptr, const char* end_ptr)
{
    auto [len_opt, state] = decode_nullable_uint<uint32_t>(ptr, end_ptr);
    if (!state.ok())
        return { std::nullopt, state };

    ptr = state.ptr;
    if (!len_opt.has_value())
        return { std::nullopt, { ptr, eErrorCode::None } };

    uint32_t len = *len_opt;
    if (ptr + len > end_ptr) [[unlikely]]
        return { std::nullopt, { ptr, eErrorCode::EndOfBuffer } };
    std::string result(ptr, len);

    return { result, { ptr + len, eErrorCode::None } };
}

class PresenceMap {
private:
    uint64_t bits_ = 0;
    int bits_remaining_ = 0;

public:
    ResultState read(const char* ptr, const char* end)
    {
        bits_ = 0;
        bits_remaining_ = 0;

        while (true) {
            if (ptr >= end) [[unlikely]]
                return { ptr, eErrorCode::EndOfBuffer };

            uint8_t byte = detail::get_byte(ptr);
            bits_ = (bits_ << 7) | (byte & 0x7F);
            bits_remaining_ += 7;
            ptr++;

            if (byte & 0x80)
                break;
        }
        return { ptr, eErrorCode::None };
    }

    bool next()
    {
        if (bits_remaining_ <= 0)
            return false;
        bits_remaining_--;
        return (bits_ >> bits_remaining_) & 1;
    }
};

namespace meta {
    template <size_t N>
    struct FixedString {
        char buf[N + 1] {};
        consteval FixedString(const char (&str)[N + 1])
        {
            for (size_t i = 0; i < N; i++)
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
    struct TypeByteVector { };
    struct TypeUnicodeString { };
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

    template <bool Cond, typename Head, typename... Tail>
    struct FindHelper { };

    template <typename Head, typename... Tail>
    struct FindHelper<true, Head, Tail...> {
        using Type = Head;
    };

    template <typename... Ts>
    struct FindSequence;

    template <>
    struct FindSequence<> {
        using Type = void;
    };

    template <typename Head, typename... Tail>
    struct FindSequence<Head, Tail...> {
        using Type = typename FindHelper<std::is_same_v<typename Head::Tag, TypeSequence>,
            Head,
            Tail...>::Type;
    };

    template <typename Head, typename... Tail>
    struct FindHelper<false, Head, Tail...> {
        using Type = typename FindSequence<Tail...>::Type;
    };

    template <uint32_t TemplateId, typename... Fields>
    struct MessageTemplate {
        static constexpr uint32_t id = TemplateId;
        static constexpr size_t field_count = sizeof...(Fields);
        using FieldsTuple = std::tuple<Fields...>;
        using SequenceTuple = typename FindSequence<Fields...>::Type;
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
    template <>
    struct TagToType<TypeByteVector> {
        using type = std::vector<char>;
    };
    template <>
    struct TagToType<TypeUnicodeString> {
        using type = std::string;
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

    template <FixedString Name, Operator Op = Operator::None, bool IsOpt = false>
    using ByteVector = Field<Name, TypeByteVector, Op, IsOpt>;

    template <FixedString Name, Operator Op = Operator::None, bool IsOpt = false>
    using UnicodeString = Field<Name, TypeUnicodeString, Op, IsOpt>;

    template <FixedString Name, Operator Op = Operator::None>
    using Int32Opt = Field<Name, TypeInt32, Op, true>;

    template <FixedString Name, Operator Op = Operator::None>
    using UInt32Opt = Field<Name, TypeUInt32, Op, true>;

    template <FixedString Name, Operator Op = Operator::None>
    using StringOpt = Field<Name, TypeString, Op, true>;

    template <FixedString Name, Operator Op = Operator::None>
    using ByteVectorOpt = Field<Name, TypeByteVector, Op, true>;

    template <FixedString Name, Operator Op = Operator::None>
    using UnicodeStringOpt = Field<Name, TypeUnicodeString, Op, true>;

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
static ResultState parse_segment_impl(PresenceMap& pmap,
    const char*& ptr,
    const char* end_ptr,
    ValTuple& values,
    DictTuple& dict,
    std::index_sequence<Is...>);

template <typename FieldT, typename ValT>
static ResultState decode_field(PresenceMap& pmap, ValT& value_ref, ValT& dict_ref, const char*& ptr, const char* end_ptr)
{
    if (ptr >= end_ptr) [[unlikely]]
        return { ptr, eErrorCode::EndOfBuffer };

    if constexpr (std::is_same_v<typename FieldT::Tag, meta::TypeDecimal>) {
        // === DECIMAL ===
        constexpr auto ExpOp = FieldT::exp_op;
        constexpr auto MantOp = FieldT::mant_op;

        int32_t exponent = 0;
        int64_t mantissa = 0;
        bool exp_present = true;

        if constexpr (ExpOp == meta::Operator::Constant) {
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
                if constexpr (FieldT::is_optional)
                    exponent = dict_ref.value_or(meta::FastDecimal { 0, 0 }).exponent;
                else
                    exponent = dict_ref.exponent;
                exp_present = false;
            }
        }

        if (exp_present) {
            if constexpr (FieldT::is_optional) {
                auto res = decode_nullable_int<int32_t>(ptr, end_ptr);
                if (!res.state.ok())
                    return res.state;
                if (!res.value.has_value()) {
                    value_ref = std::nullopt;
                    ptr = res.state.ptr;
                    dict_ref = std::nullopt;
                    return { ptr, eErrorCode::None };
                }
                exponent = *res.value;
                ptr = res.state.ptr;
            } else {
                auto res = decode_int<int32_t>(ptr, end_ptr);
                exponent = res.value;
                ptr = res.state.ptr;
            }

            if constexpr (ExpOp == meta::Operator::Delta) {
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
            auto res = decode_int<int64_t>(ptr, end_ptr);
            int64_t raw_mant = res.value;
            ptr = res.state.ptr;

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

        return { ptr, eErrorCode::None };

    } else if constexpr (std::is_same_v<typename FieldT::Tag, meta::TypeSequence>) {
        // === SEQUENCE ===
        using LengthT = typename FieldT::LengthField;
        auto [length_val, state] = decode_uint<size_t>(ptr, end_ptr);
        if (!state.ok())
            return state;
        ptr = state.ptr;

        value_ref.resize(length_val);

        using RowMetaTuple = typename FieldT::ItemsTuple;
        constexpr auto row_indices = std::make_index_sequence<std::tuple_size_v<RowMetaTuple>> {};
        using RowDictTuple = typename ValT::value_type;
        RowDictTuple row_dict {};

        for (size_t i = 0; i < length_val; i++) {
            PresenceMap row_pmap;
            auto state = row_pmap.read(ptr, end_ptr);
            if (!state.ok())
                return state;
            ptr = state.ptr;
            auto& row_tuple = value_ref[i];
            state = parse_segment_impl<RowMetaTuple>(row_pmap, ptr, end_ptr, row_tuple, row_dict, row_indices);
            if (!state.ok())
                return state;
            ptr = state.ptr;
        }

        return { ptr, eErrorCode::None };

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
                    auto res = decode_nullable_string(ptr, end_ptr, std::back_inserter(temp), is_null);
                    if (is_null)
                        value_ref = std::nullopt;
                    else
                        value_ref = std::move(temp);
                    ptr = res.state.ptr;
                } else {
                    ptr = decode_string(ptr, end_ptr, std::back_inserter(value_ref)).next;
                }
                dict_ref = value_ref;
            } else {
                value_ref = dict_ref;
            }
        } else {
            if constexpr (FieldT::is_optional) {
                bool is_null = false;
                std::string temp;
                auto res = decode_nullable_string(ptr, end_ptr, std::back_inserter(temp), is_null);
                if (is_null)
                    value_ref = std::nullopt;
                else
                    value_ref = temp;
                ptr = res.state.ptr;
                dict_ref = temp;
            } else {
                auto res = decode_string(ptr, end_ptr, std::back_inserter(value_ref));
                if (!res.state.ok())
                    return res.state;
                ptr = res.state.ptr;
            }
        }

        return { ptr, eErrorCode::None };

    } else if constexpr (std::is_integral_v<typename meta::FieldToCppType<FieldT>::RawType>) {
        // === INT/UINT ===
        using ValType = typename meta::FieldToCppType<FieldT>::RawType;
        using DeltaType = std::conditional_t<std::is_unsigned_v<ValType>, std::make_signed_t<ValType>, ValType>;

        if constexpr (FieldT::op == meta::Operator::Delta) {
            if constexpr (FieldT::is_optional) {
                auto [delta_opt, state] = decode_nullable_numeric<DeltaType>(ptr, end_ptr);
                if (!state.ok())
                    return state;
                ptr = state.ptr;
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
                auto [delta, state] = decode_int<DeltaType>(ptr, end_ptr);
                if (!state.ok())
                    return state;
                ptr = state.ptr;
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
                    auto [value, state] = decode_nullable_uint<ValType>(ptr, end_ptr);
                    if (!state.ok())
                        return state;
                    value_ref = value;
                    ptr = state.ptr;
                } else {
                    auto [value, state] = decode_uint<ValType>(ptr, end_ptr);
                    if (!state.ok())
                        return state;
                    value_ref = value;
                    ptr = state.ptr;
                }
                dict_ref = value_ref;
            } else {
                value_ref = dict_ref;
            }
        } else if constexpr (std::is_same_v<typename FieldT::Tag, meta::TypeByteVector>) {
            // === BYTE VECTOR ===
            // Supports: None, Constant, Default, Copy.
            // Note: Delta/Tail not implemented in this iteration.

            if constexpr (FieldT::op == meta::Operator::Copy) {
                bool take_from_ptr = true;
                if constexpr (FieldT::needs_pmap_bit())
                    take_from_ptr = pmap.next();

                if (take_from_ptr) {
                    if constexpr (FieldT::is_optional) {
                        auto [val, state] = decode_nullable_byte_vector(ptr, end_ptr);
                        if (!state.ok())
                            return state;
                        value_ref = val;
                        ptr = state.ptr;
                    } else {
                        auto [val, state] = decode_byte_vector(ptr, end_ptr);
                        if (!state.ok())
                            return state;
                        value_ref = val;
                        ptr = state.ptr;
                    }
                    dict_ref = value_ref;
                } else {
                    value_ref = dict_ref;
                }
            } else {
                // Operator::None or Default
                if constexpr (FieldT::is_optional) {
                    auto [val, state] = decode_nullable_byte_vector(ptr, end_ptr);
                    if (!state.ok())
                        return state;
                    value_ref = val;
                    ptr = state.ptr;
                    dict_ref = val;
                } else {
                    auto [val, state] = decode_byte_vector(ptr, end_ptr);
                    if (!state.ok())
                        return state;
                    value_ref = val;
                    ptr = state.ptr;
                }
            }

            return { ptr, eErrorCode::None };
        } else if constexpr (std::is_same_v<typename FieldT::Tag, meta::TypeUnicodeString>) {
            // === UNICODE STRING ===
            // Wire format is idential to ByteVector, but C++ type is std::string.
            if constexpr (FieldT::op == meta::Operator::Copy) {
                bool take_from_ptr = true;
                if constexpr (FieldT::needs_pmap_bit())
                    take_from_ptr = pmap.next();

                if (take_from_ptr) {
                    if constexpr (FieldT::is_optional) {
                        auto [val, state] = decode_nullable_unicode_string(ptr, end_ptr);
                        if (!state.ok())
                            return state;
                        value_ref = val;
                        ptr = state.ptr;
                    } else {
                        auto [val, state] = decode_unicode_string(ptr, end_ptr);
                        if (!state.ok())
                            return state;
                        value_ref = val;
                        ptr = state.ptr;
                    }
                    dict_ref = value_ref;
                } else {
                    value_ref = dict_ref;
                }
            } else {
                // Operator::None, Constant, Default
                if constexpr (FieldT::is_optional) {
                    auto [val, state] = decode_nullable_unicode_string(ptr, end_ptr);
                    if (!state.ok())
                        return state;
                    value_ref = val;
                    ptr = state.ptr;
                    dict_ref = val;
                } else {
                    auto [val, state] = decode_unicode_string(ptr, end_ptr);
                    if (!state.ok())
                        return state;
                    value_ref = val;
                    ptr = state.ptr;
                }
            }
            return { ptr, eErrorCode::None };
        } else {
            if constexpr (FieldT::is_optional) {
                auto [value, state] = decode_nullable_numeric<ValType>(ptr, end_ptr);
                if (!state.ok())
                    return state;
                value_ref = value;
                ptr = state.ptr;
            } else {
                auto [value, state] = decode_numeric<ValType>(ptr, end_ptr);
                if (!state.ok())
                    return state;
                value_ref = value;
                ptr = state.ptr;
            }
        }

        return { ptr, eErrorCode::None };
    }
}

template <typename MetaTuple, typename ValTuple, typename DictTuple, size_t... Is>
static ResultState parse_segment_impl(PresenceMap& pmap, const char*& ptr,
    const char* end_ptr,
    ValTuple& values, DictTuple& dict, std::index_sequence<Is...>)
{
    ResultState state { ptr, eErrorCode::None };
    ((
         state = decode_field<std::tuple_element_t<Is, MetaTuple>>(
             pmap,
             std::get<Is>(values),
             std::get<Is>(dict),
             ptr,
             end_ptr),
         state.ok())
        && ...);
    return state;
}

template <typename TemplateT>
struct DecoderContext {
    using DictionaryTuple = typename MessageDecoder<TemplateT>::ValuesTuple;
    DictionaryTuple dictionary {};

    void reset()
    {
        dictionary = {};
    }
};

template <uint32_t Id, typename... Fields>
struct MessageDecoder<meta::MessageTemplate<Id, Fields...>> {
    using TemplateType = meta::MessageTemplate<Id, Fields...>;
    using MetaTuple = std::tuple<Fields...>;
    using ValuesTuple = std::tuple<typename meta::FieldToCppType<Fields>::type...>;
    using Context = DecoderContext<TemplateType>;

    static DecodeResult<ValuesTuple> parse_body(PresenceMap& pmap, const char* ptr, const char* end_ptr, Context& ctx)
    {
        ValuesTuple values;
        auto indices = std::make_index_sequence<sizeof...(Fields)> {};
        parse_segment_impl<MetaTuple>(pmap, ptr, end_ptr, values, ctx.dictionary, indices);
        return { values, ptr };
    }
};

// Хелпер, чтобы достать ID из типа шаблона
template <typename T>
concept MessageType = requires {
    { T::id } -> std::convertible_to<uint32_t>;
};

template <MessageType... Templates>
struct Schema {
    using ResultVariant = std::variant<typename MessageDecoder<Templates>::ValuesTuple...>;

    struct Context {
        std::tuple<typename MessageDecoder<Templates>::Context...> specific_contexts;

        uint32_t last_template_id = 0;

        void reset()
        {
            last_template_id = 0;
            std::apply([](auto&... ctx) { (ctx.reset(), ...); }, specific_contexts);
        }

        template <typename T>
        auto& get() { return std::get<typename MessageDecoder<T>::Context>(specific_contexts); }
    };

    static DecodeResult<ResultVariant> decode(const char* ptr, const char* end, Context& ctx)
    {
        PresenceMap pmap;
        auto pmap_res = pmap.read(ptr, end);
        if (!pmap_res.ok())
            return { {}, { ptr, pmap_res.error } };
        ptr = pmap_res.ptr;

        uint32_t tid = ctx.last_template_id;
        bool tid_present = pmap.next();

        if (tid_present) {
            auto tid_res = decode_uint<uint32_t>(ptr, end);
            if (!tid_res.state.ok())
                return { {}, tid_res.state };
            tid = tid_res.value;
            ptr = tid_res.state.ptr;
            ctx.last_template_id = tid;
        }

        if (tid == 0) {
            return { {}, { ptr, eErrorCode::UnknownTemplateId } };
        }

        // Magic Switch
        ResultVariant result_value;
        bool found = false;
        ResultState final_state { ptr, eErrorCode::UnknownTemplateId };

        ((
             (tid == Templates::id) ? (
                                          [&]() {
                                              found = true;
                                              auto& msg_ctx = ctx.template get<Templates>();
                                              auto parse_res = MessageDecoder<Templates>::parse_body(pmap, ptr, end, msg_ctx);
                                              final_state = parse_res.state;
                                              if (final_state.ok()) {
                                                  result_value = parse_res.value;
                                              }
                                          }(),
                                          true)
                                    : false)
            || ...);

        if (!found) {
            return { {}, { ptr, eErrorCode::UnknownTemplateId } };
        }

        return { result_value, final_state };
    }
};

template <typename T>
consteval void field_name_not_found() { throw "Field Name Not Found in Template"; }

template <typename TupleT, meta::FixedString Name, size_t I = 0>
consteval size_t find_field_index()
{
    if constexpr (I >= std::tuple_size_v<TupleT>) {
        field_name_not_found<TupleT>();
        return -1;
    } else {
        using FieldType = std::tuple_element_t<I, TupleT>;
        if constexpr (std::string_view(FieldType::name) == std::string_view(Name)) {
            return I;
        } else {
            return find_field_index<TupleT, Name, I + 1>();
        }
    }
}

template <typename T>
struct get_schema_tuple_type;

template <uint32_t ID, typename... F>
struct get_schema_tuple_type<meta::MessageTemplate<ID, F...>> {
    using type = typename meta::MessageTemplate<ID, F...>::FieldsTuple;
};

template <typename L, typename... I>
struct get_schema_tuple_type<meta::Sequence<L, I...>> {
    using type = typename meta::Sequence<L, I...>::ItemsTuple;
};

template <meta::FixedString Name, typename SchemaT, typename TupleT>
constexpr decltype(auto) get(TupleT&& t)
{
    using SchemaTuple = typename get_schema_tuple_type<SchemaT>::type;
    constexpr size_t Index = find_field_index<SchemaTuple, Name>();
    return std::get<Index>(std::forward<TupleT>(t));
}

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

    struct TestHandler {
        void operator()(const fast::MessageDecoder<MDFeed>::ValuesTuple& t)
        {
            std::cout << "--- Parsing MDFeed with Sequence ---" << std::endl;
            std::cout << "Sender: " << std::get<0>(t) << std::endl;
            std::cout << "Sender fast::get<\"Sender\">: " << fast::get<"Sender", MDFeed>(t) << std::endl;

            auto& entries = std::get<1>(t);

            std::cout << "Entries Count: " << entries.size() << std::endl;
            for (size_t i = 0; i < entries.size(); i++) {
                std::cout << "  [" << i << "] Price: " << std::get<0>(entries[i])
                          << ", Size: " << std::get<1>(entries[i]) << std::endl;
            }

            auto& entries2 = fast::get<"NoEntries", MDFeed>(t);
            std::cout << "Entries Count fast::get<\"NoEntries\">: " << entries2.size() << std::endl;
            for (int i = 0; const auto& el : entries2) {
                std::cout << "  [" << i++ << "] Price: " << fast::get<"Price", MDFeed::SequenceTuple>(el)
                          << ", Size: " << fast::get<"Size", MDFeed::SequenceTuple>(el) << std::endl;
            }
        }
    };
    std::vector<char> buffer = {
        // --- Message PMap ---
        // Bit 0 = 1 (TID present)
        // Остальные биты 0, Stop bit = 1 (0x80)
        // 1000 0000 | 0100 0000 = 1100 0000
        (char)0xC0,

        // --- Template ID = 1 ---
        // 0x01 | Stop bit (0x80)
        (char)0x81,

        // --- Sender "M" ---
        (char)0xCD,

        // --- Length = 2 ---
        (char)0x82,

        // -- Row 1 --
        (char)0xC0, // PMap
        (char)0xFE, // Price Exp (-2)
        (char)0xB2, // Mantissa: 50
        (char)0x85, // Size (5)

        // -- Row 2 --
        (char)0x80, // PMap
        (char)0x8A, // Price Mant Delta (+10)
        (char)0x8A // Size Delta (+10)
    };

    const char* ptr = buffer.data();
    const char* end_ptr = buffer.data() + buffer.size();

    using Decoder = fast::Schema<MDFeed>;
    typename Decoder::Context ctx;
    TestHandler handler;
    auto [var, state] = Decoder::decode(ptr, end_ptr, ctx);
    if (!state.ok()) {
        std::cout << "Decoding Failed!" << std::endl;
        return 1;
    }
    std::visit(handler, var);
    return 0;
}
