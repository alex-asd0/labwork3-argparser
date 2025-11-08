#include "argparser.h"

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
    if (IsManyValuesInArgument(parser, parser.size - 1)) {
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

namespace help {
    const char* kCharTypeName = "word";
    const char* kIntTypeName = "int";
    const char* kFloatTypeName = "float";
    const char* kFlagTypeName = "flag";

    const char* kDataDelimeter = " ";
    const char* kLineDelimeter = "\n";

    const char* kOneOrMoreName = "required many values argument";
    const char* kRequiredName = "one required argument";
    const char* kOptionalName =  "optional argument";
    const char* kZeroOrMoreName = "optional many values argument";

    void AddInfo(const char* info, char* help, int& iter) {
        std::strcpy(&help[iter], info);
        iter += std::strlen(info);
        if (info == kLineDelimeter) {
            return;
        }
        std::strcpy(&help[iter], kDataDelimeter);
        iter += std::strlen(kDataDelimeter);
    }

    void AddTypeInfo(nargparse::argument::Argument& arg, char* help, int& iter) {
        namespace argum = nargparse::argument;
        switch (arg.type){
            case argum::ArgumentType::kChars:
                AddInfo(kCharTypeName, help, iter);
                break;
            case argum::ArgumentType::kFlag:
                AddInfo(kFlagTypeName, help, iter);
                break;
            case argum::ArgumentType::kFloat:
                AddInfo(kFloatTypeName, help, iter);
                break;
            case argum::ArgumentType::kInt:
                AddInfo(kIntTypeName, help, iter);
                break;
        }
    }

    void AddValuesModeInfo(nargparse::argument::Argument& arg, char* help, int& iter) {
        switch (arg.values_mode) {
            case nargparse::ArgumentValuesMode::kNargsOneOrMore:
                AddInfo(kOneOrMoreName, help, iter);
                break;
            case nargparse::ArgumentValuesMode::kNargsOptional:
                AddInfo(kOptionalName, help, iter);
                break;
            case nargparse::ArgumentValuesMode::kNargsRequired:
                AddInfo(kRequiredName, help, iter);
                break;
            case nargparse::ArgumentValuesMode::kNargsZeroOrMore:
                AddInfo(kZeroOrMoreName, help, iter);
                break;
        }
    }

    void AddNameInfo(nargparse::argument::Argument& arg, char* help, int& iter) {
        if (arg.short_name) {
            AddInfo(arg.short_name, help, iter);
            AddInfo(arg.full_name, help, iter);
        } 
        if (arg.name) {
            AddInfo(arg.name, help, iter);
        }
        if (arg.description) {
            AddInfo(arg.description, help, iter);
        }
    }

    void Generate(nargparse::ArgumentParser& parser) {
        int help_iter = 0;
        for (int i = 0; i < parser.size; ++i) {
            nargparse::argument::Argument& arg = parser.args[i];
            AddNameInfo(arg, parser.help, help_iter);
            AddTypeInfo(arg, parser.help, help_iter);
            AddValuesModeInfo(arg, parser.help, help_iter);

            AddInfo(kLineDelimeter, parser.help, help_iter);
        }
    }
} // namespace help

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

bool IsManyArgValues(nargparse::argument::Argument& arg) {
    if (arg.values_mode == nargparse::ArgumentValuesMode::kNargsOneOrMore
    || arg.values_mode == nargparse::ArgumentValuesMode::kNargsZeroOrMore) {
        return true;
    }
    return false;
}

int FindNextPositionalArg(nargparse::ArgumentParser& parser, int current_pos_arg) {
    if (current_pos_arg == 0) {
        current_pos_arg = -1;
    }
    for (int i = current_pos_arg + 1; i < parser.size; ++i) {
        if (!IsManyArgValues(parser.args[i]) && parser.args[i].written) {
            continue;
        }
        if (!parser.args[i].full_name && !parser.args[i].short_name) {
            return i;
        }
    }
    return -1;
}

int Abs(int n) {
    if (n < 0) {
        return -n;
    }
    return n;
}

bool IsInt(const char* s) {
    for (const char* i = s; *i != '\0'; ++i) {
        if (('9' - *i > 9 || '9' - *i < 0) && (*i != '-' || i != s)) {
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

bool IsArgRequired(nargparse::argument::Argument& arg) {
    return (arg.values_mode == nargparse::ArgumentValuesMode::kNargsOneOrMore
    || arg.values_mode == nargparse::ArgumentValuesMode::kNargsRequired);
}

bool IsMissingArg(nargparse::argument::Argument& arg) {
    return (IsArgRequired(arg) && !arg.written);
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

bool IsCharArgument(const char* s) {
    return s[0] == '-';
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

        if (IsEqualSignSyntax(argv[i])) {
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
        
        if (IsManyArgValues(arg)) {
            if (arg.type == argument::ArgumentType::kInt) {
                while (i + 1 < argc && IsInt(argv[i + 1])) {
                    int val = atoi(argv[++i]);
                    if (arg.validate_int && !arg.validate_int(val)) {
                        return false;
                    }
                    if (arg.values.size == 0) {
                        *arg.value_int = val;
                    }
                    AddValueToArg(parser, arg, &val);
                }
            }
            else if (arg.type == argument::ArgumentType::kFloat) {
                while (i + 1 < argc && IsFloat(argv[i + 1])) {
                    float val = atof(argv[++i]);
                    if (arg.validate_float && !arg.validate_float(val)) {
                        return false;
                    }
                    if (arg.values.size == 0) {
                        *arg.value_float = val;
                    }
                    AddValueToArg(parser, arg, &val);
                }
            } 
            else {
                while (i + 1 < argc && !IsInt(argv[i + 1]) && !IsFloat(argv[i + 1])
                && std::strlen(argv[i + 1]) <= parser.max_char_arg_length
                && !IsCharArgument(argv[i + 1])) {
                    const char* val = argv[++i];
                    if (arg.validate_char && !arg.validate_char(val)) {
                        return false;
                    }
                    if (arg.values.size == 0) {
                        std::strcpy(*arg.value_chars, val);
                    }
                    AddValueToArg(parser, arg, val);
                }
            }
        }
        else {
            i++;
            if (i >= argc || arg.written) {
                return false;
            }
            if (arg.type == argument::ArgumentType::kInt) {
                if (!IsInt(argv[i])) {
                    return false;
                }
                int val = atoi(argv[i]);
                if (arg.validate_int && !arg.validate_int(val)) {
                    return false;
                }
                *arg.value_int = val;
            }
            else if (arg.type == argument::ArgumentType::kFloat) {
                if (!IsFloat(argv[i])) {
                    return false;
                }
                float val = atof(argv[i]);
                if (arg.validate_float && !arg.validate_float(val)) {
                    return false;
                }
                *arg.value_float = val;
            }
            else {
                if (IsInt(argv[i]) || IsFloat(argv[i]) 
                || std::strlen(argv[i]) >= parser.max_char_arg_length) {
                    return false;
                }
                if (arg.validate_char && !arg.validate_char(argv[i])) {
                    return false;
                }
                std::strcpy(*arg.value_chars, argv[i]);
            }
            arg.written = true;
        }
    }
    
    for (int i = 0; i < parser.size; ++i) {
        if (IsMissingArg(parser.args[i])) {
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
    if (!IsManyArgValues(arg)) {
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
        if (IsManyArgValues(arg)) {
            FreeArgValues(arg);
        }
    }
    delete[] parser.args;
}
