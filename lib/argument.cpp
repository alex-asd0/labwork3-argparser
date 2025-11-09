#include "argument.hpp"

#include "argparser.h"

#include <cstring>

namespace arg_status{
bool IsRequired(nargparse::argument::Argument& arg) {
    return (arg.values_mode == nargparse::ArgumentValuesMode::kNargsOneOrMore
    || arg.values_mode == nargparse::ArgumentValuesMode::kNargsRequired);
}

bool IsMissed(nargparse::argument::Argument& arg) {
    return (IsRequired(arg) && !arg.written);
}

bool IsManyValues(nargparse::argument::Argument& arg) {
    if (arg.values_mode == nargparse::ArgumentValuesMode::kNargsOneOrMore
    || arg.values_mode == nargparse::ArgumentValuesMode::kNargsZeroOrMore) {
        return true;
    }
    return false;
}
} // namespace arg_status

namespace arg_values {
void FreeArgValues(nargparse::argument::Argument& arg) {
    namespace argum = nargparse::argument;
    
    if (arg.type == argum::ArgumentType::kInt) {
        delete[] arg.values.ints;
    }
    else if (arg.type == argum::ArgumentType::kFloat) {
        delete[] arg.values.floats;
    }
    else if (arg.type == argum::ArgumentType::kChars) {
        for (int i = 0; i < arg.values.capacity; ++i) {
            delete[] arg.values.chars[i];
        }
        delete[] arg.values.chars;
    }
}

void AllocateMemoryArgValues(nargparse::ArgumentParser& parser,
    nargparse::argument::Argument& arg, void* values
) {
    if (arg.values.size < arg.values.capacity) {
        return;
    }
    arg.values.capacity *= 2;
    namespace argum = nargparse::argument;
    
    if (arg.type == argum::ArgumentType::kInt) {
        arg.values.ints = new int[arg.values.capacity];
    } else if (arg.type == argum::ArgumentType::kFloat) {
        arg.values.floats = new float[arg.values.capacity];
    } else {
        arg.values.chars = new char*[arg.values.capacity];
        for (int i = 0; i < arg.values.capacity; ++i) {
            arg.values.chars[i] = new char[parser.max_char_arg_length];
        }
    }

    for (int i = 0; i < arg.values.size; ++i) {
        if (arg.type == argum::ArgumentType::kInt) {
            arg.values.ints[i] = static_cast<int*>(values)[i];
        } else if (arg.type == argum::ArgumentType::kFloat) {
            arg.values.floats[i] = static_cast<float*>(values)[i];
        } else {
            std::strcpy(arg.values.chars[i], static_cast<char**>(values)[i]);
            delete[] static_cast<char**>(values)[i];
        }
    }
    
    if (arg.type == argum::ArgumentType::kInt) {
        delete[] static_cast<int*>(values);
    }
    else if (arg.type == argum::ArgumentType::kFloat) {
        delete[] static_cast<float*>(values);
    }
    else if (arg.type == argum::ArgumentType::kChars) {
        delete[] static_cast<char**>(values);
    }
}

void AddValueToArg(nargparse::ArgumentParser& parser,
    nargparse::argument::Argument& arg, const void* value) {
    namespace argum = nargparse::argument;
    if (arg.type == argum::ArgumentType::kInt) {
        AllocateMemoryArgValues(parser, arg, arg.values.ints);
        arg.values.ints[arg.values.size++] = *static_cast<const int*>(value);
    }
    else if (arg.type == argum::ArgumentType::kFloat) {
        AllocateMemoryArgValues(parser, arg, arg.values.floats);
        arg.values.floats[arg.values.size++] = *static_cast<const float*>(value);
    }
    else if (arg.type == argum::ArgumentType::kChars) {
        AllocateMemoryArgValues(parser, arg, arg.values.chars);
        std::strcpy(
            arg.values.chars[arg.values.size++], 
            static_cast<const char*>(value)
        );
    }
    arg.written = true;
}

    
int GetArgIndexByName(nargparse::ArgumentParser& parser, const char* name) {
    for (int i = 0; i < parser.size; ++i) {
        if (parser.args[i].name && std::strcmp(parser.args[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

int GetRepeatedArgumentIndex(
    nargparse::ArgumentParser& parser, const char* name, int index
) {
    int arg_index = GetArgIndexByName(parser, name);

    if (arg_index == -1) {
        return -1;
    }
    nargparse::argument::Argument& arg = parser.args[arg_index];
    if (!arg_status::IsManyValues(arg)) {
        return -1;
    }

    if (index >= arg.values.size) {
        return -1;
    }
    return arg_index;
}

} // namespace arg_values
