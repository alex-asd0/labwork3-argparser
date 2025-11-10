#pragma once

namespace nargparse {
enum ArgumentValuesMode{
    kNargsZeroOrMore,
    kNargsOneOrMore,
    kNargsRequired,
    kNargsOptional
};
} // namespace nargparse

namespace arg {
struct MultipleArgumentValues{
    int capacity = 1;
    int size = 0;
    int* ints;
    float* floats;
    char** chars;
};

enum class ArgumentType {
    kFlag = 0,
    kInt,
    kFloat,
    kChars,
};
struct Argument{
    ArgumentType type;
    nargparse::ArgumentValuesMode values_mode = nargparse::ArgumentValuesMode::kNargsRequired;

    bool written = false;

    const char* name = nullptr; // unique name
    const char* short_name = nullptr; // command names
    const char* full_name = nullptr;
    const char* description = nullptr;

    bool* value_bool = nullptr;
    int* value_int = nullptr;
    float* value_float = nullptr;
    char (*value_chars)[] = nullptr;
    MultipleArgumentValues values;
    
    bool (*validate_int)(const int&) = nullptr;
    bool (*validate_float)(const float&) = nullptr;
    bool (*validate_char)(const char* const&) = nullptr;
};
} // namespace arg
