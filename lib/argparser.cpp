#include "argparser.h"
#include "help.cpp"

#include <cstring>
#include <iostream>
#include <cstdlib>

nargparse::ArgumentParser nargparse::CreateParser(
    const char* name, size_t max_arg_length
) {
    nargparse::ArgumentParser parser = {
        .name = name,
        .args = new nargparse::argument::Argument[1],
        .capacity = 1,
        .size = 0,
        .max_char_arg_length = max_arg_length,
    };

    return parser;
}

void AllocateMemoryArgs(nargparse::ArgumentParser& parser) {
    if (parser.size < parser.capacity) {
        return;
    }

    namespace argum = nargparse::argument;
    argum::Argument* args = parser.args;

    parser.capacity *= 2;
    argum::Argument* new_args = new argum::Argument[parser.capacity];

    for (int i = 0; i < parser.size; ++i) {
        new_args[i] = args[i];
    }
    delete[] args;
    parser.args = new_args;
}

bool IsManyValuesInArgument(nargparse::ArgumentParser& parser, int index) {
    nargparse::ArgumentValuesMode values_mode = parser.args[index].values_mode;
    return (values_mode == nargparse::ArgumentValuesMode::kNargsOneOrMore
        || values_mode == nargparse::ArgumentValuesMode::kNargsZeroOrMore);
}

void AddArgumentToArray(
    nargparse::ArgumentParser& parser,
    const nargparse::argument::Argument& arg
) {
    AllocateMemoryArgs(parser);

    parser.args[parser.size++] = arg;
    namespace argum = nargparse::argument;
    if (parser.args[parser.size - 1].type == argum::ArgumentType::kInt) {
        parser.args[parser.size - 1].values.ints = new int[1];
    }
    else if (parser.args[parser.size - 1].type == argum::ArgumentType::kFloat) {
        parser.args[parser.size - 1].values.floats = new float[1];
    }
    else if (parser.args[parser.size - 1].type == argum::ArgumentType::kChars) {
        parser.args[parser.size - 1].values.chars = new char*[1];
        parser.args[parser.size - 1].values.chars[0] = 
        new char[parser.max_char_arg_length];
    }
    
}

void nargparse::AddFlag(
    ArgumentParser& parser, 
    const char* short_name, const char* full_name, 
    bool* flag, const char* description, bool default_value) {

    *flag = default_value;
    AddArgumentToArray(
        parser,
        argument::Argument{
            .type=argument::ArgumentType::kFlag,
            .values_mode=ArgumentValuesMode::kNargsOptional,
            .short_name=short_name,
            .full_name=full_name,
            .description=description,
            .value_bool=flag,
        }
    );
}

void nargparse::AddArgument(
    ArgumentParser& parser, const char* short_name, const char* full_name,
    int* value, const char* name, ArgumentValuesMode values_mode, 
    bool (*validate)(const int&), const char* description
) {
    AddArgumentToArray(
        parser,
        nargparse::argument::Argument{
            .type = argument::ArgumentType::kInt,
            .values_mode = values_mode,
            .name=name,
            .short_name = short_name,
            .full_name = full_name,
            .description = description,
            .value_int = value,
            .validate_int = validate,
        }
    );
}

void nargparse::AddArgument(
    ArgumentParser& parser, const char* short_name, const char* full_name,
    float* value, const char* name, ArgumentValuesMode values_mode, 
    bool (*validate)(const float&), const char* description
) {
    AddArgumentToArray(
        parser,
        nargparse::argument::Argument{
            .type = argument::ArgumentType::kFloat,
            .values_mode = values_mode,
            .name=name,
            .short_name = short_name,
            .full_name = full_name,
            .description = description,
            .value_float = value,
            .validate_float = validate,
        }
    );
}

void nargparse::AddArgument(
    ArgumentParser& parser, const char* short_name, const char* full_name,
    char (*value)[], const char* name, ArgumentValuesMode values_mode, 
    bool (*validate)(const char* const&), const char* description
) {
    AddArgumentToArray(
        parser,
        nargparse::argument::Argument{
            .type = argument::ArgumentType::kChars,
            .values_mode = values_mode,
            .name = name,
            .short_name = short_name,
            .full_name = full_name,
            .description = description,
            .value_chars = value,
            .validate_char = validate,
        }
    );
}

void nargparse::AddArgument(
    ArgumentParser& parser, int* value, 
    const char* name, ArgumentValuesMode values_mode, 
    bool (*validate)(const int&), const char* description
) {
    AddArgumentToArray(
        parser,
        {
            .type=argument::ArgumentType::kInt,
            .values_mode=values_mode,
            .name=name,
            .description=description,
            .value_int=value,
            .validate_int=validate,
        }
    );
}

void nargparse::AddArgument(
    ArgumentParser& parser, float* value, 
    const char* name, ArgumentValuesMode values_mode, 
    bool (*validate)(const float&), const char* description
) {
    AddArgumentToArray(
        parser,
        {
            .type=argument::ArgumentType::kFloat,
            .values_mode=values_mode,
            .name=name,
            .description=description,
            .value_float=value,
            .validate_float=validate,
        }
    );
}

void nargparse::AddArgument(
    ArgumentParser& parser, char (*value)[], 
    const char* name, ArgumentValuesMode values_mode, 
    bool (*validate)(const char* const&), const char* description
) {
    AddArgumentToArray(
        parser,
        {
            .type=argument::ArgumentType::kChars,
            .values_mode=values_mode,
            .name=name,
            .description=description,
            .value_chars=value,
            .validate_char=validate,
        }
    );
}


void nargparse::AddHelp(ArgumentParser& parser, char* help) {
    if (help) {
        std::strcpy(parser.help, help);
        return;
    }
    help::Generate(parser);
}

void nargparse::PrintHelp(ArgumentParser& parser) {
    std::cout << parser.help;
}


int GetArgIndexByName(nargparse::ArgumentParser& parser, const char* name) {
    for (int i = 0; i < parser.size; ++i) {
        if (parser.args[i].name && std::strcmp(parser.args[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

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
} // namespace arg_values

int FindArgByName(nargparse::ArgumentParser& parser, const char* const name) {
    for (int i = 0; i < parser.size; ++i) {
        nargparse::argument::Argument& arg = parser.args[i];
        if (arg.short_name && ::strcmp(arg.short_name, name) == 0
        || arg.full_name && ::strcmp(arg.full_name, name) == 0) {
            return i;
        }
    }
    return -1;
}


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


int FindNextPositionalArg(nargparse::ArgumentParser& parser, int current_pos_arg) {
    if (current_pos_arg == 0) {
        current_pos_arg = -1;
    }
    for (int i = current_pos_arg + 1; i < parser.size; ++i) {
        if (!arg_status::IsManyValues(parser.args[i]) && parser.args[i].written) {
            continue;
        }
        if (!parser.args[i].full_name && !parser.args[i].short_name) {
            return i;
        }
    }
    return -1;
}

namespace check_types {
    int Abs(int n) {
        if (n < 0) {
            return -n;
        }
        return n;
    }

    bool IsInt(const char* s) {
        for (const char* i = s; *i != '\0'; ++i) {
            if (Abs('9' - *i) > 9 && (*i != '-' || i != s)) {
                return false;
            }
        }
        return true;
    }

    bool IsFloat(const char* s) {
        bool was_dot = false;
        for (const char* i = s; *i != '\0'; ++i) {
            if (Abs('9' - *i) > 9) {
                if ((was_dot || *i != '.') && (*i != '-' || i != s)) {
                    return false;
                }
                was_dot = true;
            }
        }
        return true;
    }
    
    bool IsEqualSignSyntax(const char* s) {
        int equals_number = 0;
        for (const char* i = s; *i != '\0'; ++i) {
            if (*i == '=') {
                equals_number++;
            }
        }
        return equals_number == 1;
    }

    bool IsArgument(const char* s) {
        return s[0] == '-';
    }

    bool IsString(const char* s, int max_length, nargparse::argument::Argument& arg) {
        if (arg_status::IsManyValues(arg)) {
            return (!IsInt(s) && !IsFloat(s) && !IsArgument(s) 
        && std::strlen(s) < max_length);
        }
        return (!IsInt(s) && !IsFloat(s) && std::strlen(s) < max_length);
    }
} // namespace check_types

int FindArgByNameEqualSyntax(nargparse::ArgumentParser& parser, const char* s) {
    for (int i = 0; i < parser.size; ++i) {
        if (parser.args[i].full_name 
            && (std::strstr(s, parser.args[i].full_name) 
                || std::strstr(s, parser.args[i].short_name))) {
            return i;
        }
    }
    return -1;
}

int FindEqualInArgv(const char* s) {
    int i = 0;
    for (const char* j = s; *j != '\0'; ++j) {
        if (*j == '=') {
            return i;
        }
        ++i;
    }
    return -1;
}

bool CommonValidate(nargparse::argument::Argument& arg, const void* val) {
    namespace argum = nargparse::argument;
    switch (arg.type){
        case argum::ArgumentType::kInt:
            return !(arg.validate_int && !arg.validate_int(*static_cast<const int*>(val)));
        case argum::ArgumentType::kFloat:
            return !(arg.validate_float && !arg.validate_float(*static_cast<const float*>(val)));
        case argum::ArgumentType::kChars:
            return !(arg.validate_char && !arg.validate_char(*static_cast<const char* const*>(val)));
    }
    return false;
}

void* ConvertStrToInt(const char* s) {
    int* converted = new int;
    *converted = atoi(s);
    return converted;
}

void* ConvertStrToFloat(const char* s) {
    float* converted = new float;
    *converted = atof(s);
    return converted;
}

void* ConvertStrToStr(const char* s) {
    char* converted = new char[std::strlen(s)];
    return converted;
}

void FreeVal(nargparse::argument::Argument& arg, void* val) {
     namespace argum = nargparse::argument;
    switch (arg.type) {
        case argum::ArgumentType::kInt:
            delete static_cast<int*>(val);
            break;
        case argum::ArgumentType::kFloat:
            delete static_cast<float*>(val);
            break;
        case argum::ArgumentType::kChars:
            delete static_cast<char*>(val);
            break;
    }
}
bool ReadValue(nargparse::ArgumentParser& parser, nargparse::argument::Argument& arg,
bool (*check_type)(const char*), void* (*convert)(const char*), 
const char* char_val, bool& code
) {
    if (check_type && !check_type(char_val)) {
        return false;
    }
    void* val = convert(char_val);
    if (!CommonValidate(arg, val)) {
        code = false;
        return false;
    }
    if (arg.values.size == 0) {
        namespace argum = nargparse::argument;
        switch (arg.type) {
            case argum::ArgumentType::kInt:
                *arg.value_int = *static_cast<int*>(val);
                break;
            case argum::ArgumentType::kFloat:
                *arg.value_float = *static_cast<float*>(val);
                break;
            case argum::ArgumentType::kChars:
                std::strcpy(*arg.value_chars, static_cast<char*>(val));
                break;
        }
    }
    arg_values::AddValueToArg(parser, arg, val);
    FreeVal(arg, val);
    return true;
}

bool ReadValueToArg(nargparse::ArgumentParser& parser,
    nargparse::argument::Argument& arg, const char* char_val, bool& code) {
    namespace argum = nargparse::argument;

    if (!arg_status::IsManyValues(arg) && arg.written) {
        code = false;
        return false;
    }
    if (arg.type == argum::ArgumentType::kInt) {
        if (!check_types::IsInt(char_val)) {
            return false;
        }
        int val = atoi(char_val);
        if (arg.validate_int && !arg.validate_int(val)) {
            code = false;
            return false;
        }
        if (arg.values.size == 0) {
            *arg.value_int = val;
        }
        arg_values::AddValueToArg(parser, arg, &val);
    }
    else if (arg.type == argum::ArgumentType::kFloat) {
        if (!check_types::IsFloat(char_val)) {
            return false;
        }
        float val = atof(char_val);
        if (arg.validate_float && !arg.validate_float(val)) {
            code = false;
            return false;
        }
        if (arg.values.size == 0) {
            *arg.value_float = val;
        }
        arg_values::AddValueToArg(parser, arg, &val);
    }
    else {
        if (!check_types::IsString(char_val, parser.max_char_arg_length, arg)) {
            return false;
        }
        const char* val = char_val;
        if (arg.validate_char && !arg.validate_char(val)) {
            code = false;
            return false;
        }
        
        if (arg.values.size == 0) {
            std::strcpy(*arg.value_chars, val);
        }
        arg_values::AddValueToArg(parser, arg, val);
    }
    
    if (!arg_status::IsManyValues(arg)) {
        return false;
    }
    return true;
}

bool nargparse::Parse(nargparse::ArgumentParser& parser, int argc, char** argv) {
    const char* new_argv[argc];
    for (int i = 0; i < argc; ++i) {
        new_argv[i] = argv[i];
    }
    return nargparse::Parse(parser, argc, new_argv);
}

bool nargparse::Parse(nargparse::ArgumentParser& parser, int argc, const char** argv) {
    if (argc == 2 && (std::strcmp(argv[1], "--help") == 0)) {
        PrintHelp(parser);
        return true;
    }

    int pos_arg_index = 0;
    for (int i = 1; i < argc; ++i) {
        int index = FindArgByName(parser, argv[i]);

        if (check_types::IsEqualSignSyntax(argv[i])) {
            index = FindArgByNameEqualSyntax(parser, argv[i]);
            argv[i] = &(argv[i][FindEqualInArgv(argv[i]) + 1]);
            i--;
        } 
        else if (index == -1) {
            pos_arg_index = FindNextPositionalArg(parser, pos_arg_index);
            if (pos_arg_index == -1) {
                // no more positional args
                return false;
            }
            index = pos_arg_index;
            i--;
        }

        argument::Argument& arg = parser.args[index];
        if (arg.type == argument::ArgumentType::kFlag) {
            *arg.value_bool = true;
            continue;
        }
        
            bool code = true;
            while (i + 1 < argc && ReadValueToArg(parser, arg, argv[i + 1], code)) {
                i++;
            }
            if (!code || !arg.written) {
                return false;
            }
                    
        if (!arg_status::IsManyValues(arg)) {
            i++;
            if (i >= argc) {
                return false;
            }
        }
    }
    
    for (int i = 0; i < parser.size; ++i) {
        if (arg_status::IsMissed(parser.args[i])) {
            return false;
        }
    }

    return true;
}

int nargparse::GetRepeatedCount(ArgumentParser& parser, const char* name) {
    int arg_index = GetArgIndexByName(parser, name);
    if (arg_index == -1) {
        return -1;
    }
    if (!IsManyValuesInArgument(parser, arg_index)) {
        return -1;
    }
    return parser.args[arg_index].values.size;
}

int GetRepeatedArgumentIndex(
    nargparse::ArgumentParser& parser, const char* name, int index
) {
    int arg_index = GetArgIndexByName(parser, name);

    if (arg_index == -1) {
        return -1;
    }

    if (!IsManyValuesInArgument(parser, arg_index)) {
        return -1;
    }

    if (index >= parser.args[arg_index].values.size) {
        return -1;
    }
    return arg_index;
}

bool nargparse::GetRepeated(
    ArgumentParser& parser, const char* name, int index, void* value
) {
    int arg_index = GetRepeatedArgumentIndex(parser, name, index);
    if (arg_index == -1) {
        return false;
    }
    argument::Argument& arg = parser.args[arg_index];
    if (!arg_status::IsManyValues(arg)) {
        return false;
    }
    if (index >= arg.values.size) {
        return false;
    }
    if (arg.type == argument::ArgumentType::kInt) {
        *static_cast<int*>(value) = arg.values.ints[index];
    }
    if (arg.type == argument::ArgumentType::kFloat) {        
        *static_cast<float*>(value) = arg.values.floats[index];
    }
    if (arg.type == argument::ArgumentType::kChars) {   
        *static_cast<const char**>(value) = arg.values.chars[index];
    }
    return true;
}


void nargparse::FreeParser(ArgumentParser& parser) {
    for (int i = 0; i < parser.size; ++i) {
        argument::Argument& arg = parser.args[i];
        if (arg_status::IsManyValues(arg)) {
            arg_values::FreeArgValues(arg);
        }
    }
    delete[] parser.args;
}
