#include "argparser.h"

#include <cstring>
#include <iostream>

nargparse::ArgumentParser nargparse::CreateParser(
    const char* name, int max_arg_length
) {
    nargparse::ArgumentParser parser = {
        .name = name,
        .args = new nargparse::structures::Argument[1],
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

    namespace s = nargparse::structures;
    s::Argument* args = parser.args;

    parser.capacity *= 2;
    s::Argument* new_args = new s::Argument[parser.capacity];

    for (int i = 0; i < parser.size; ++i) {
        new_args[i] = args[i];
    }
    delete[] args;
    parser.args = new_args;
}

bool IsManyValuesInArgument(nargparse::ArgumentParser& parser, int index) {
    nargparse::ArgumentsCount arg_count = parser.args[index].arg_count;
    return (arg_count == nargparse::ArgumentsCount::kNargsOneOrMore
        || arg_count == nargparse::ArgumentsCount::kNargsZeroOrMore);
}

void AddArgumentToArray(
    nargparse::ArgumentParser& parser,
    const nargparse::structures::Argument& arg
) {
    AllocateMemoryArgs(parser);

    parser.args[parser.size++] = arg;
    namespace s = nargparse::structures;
    if (IsManyValuesInArgument(parser, parser.size - 1)) {
        if (parser.args[parser.size - 1].type == s::ArgumentType::kInt) {
            parser.args[parser.size - 1].values.values_int = new int[1];
        }
        else if (parser.args[parser.size - 1].type == s::ArgumentType::kFloat) {
            parser.args[parser.size - 1].values.values_float = new float[1];
        }
        else if (parser.args[parser.size - 1].type == s::ArgumentType::kChars) {
            parser.args[parser.size - 1].values.values_char = new char*[1];
            parser.args[parser.size - 1].values.values_char[0] = 
            new char[parser.max_char_arg_length];
        }
    }
}

void nargparse::AddFlag(
    ArgumentParser& parser, 
    const char* short_name, const char* full_name, 
    bool* flag, const char* verbose_name, bool default_value) {

    *flag = default_value;
    AddArgumentToArray(
        parser,
        structures::Argument{
            .type=structures::ArgumentType::kFlag,
            .arg_count=ArgumentsCount::kNargsOptional,
            .short_name=short_name,
            .full_name=full_name,
            .verbose_name=verbose_name,
            .value_bool=flag,
        }
    );
}

void nargparse::AddArgument(
    ArgumentParser& parser, const char* short_name, const char* full_name,
    int* value, const char* name, ArgumentsCount arg_count, 
    bool (*validate)(const int&), const char* description
) {
    AddArgumentToArray(
        parser,
        nargparse::structures::Argument{
            .type = structures::ArgumentType::kInt,
            .arg_count = arg_count,
            .name=name,
            .short_name = short_name,
            .full_name = full_name,
            .verbose_name = description,
            .value_int = value,
            .validate_int = validate,
        }
    );
}

void nargparse::AddArgument(
    ArgumentParser& parser, const char* short_name, const char* full_name,
    float* value, const char* name, ArgumentsCount arg_count, 
    bool (*validate)(const float&), const char* description
) {
    AddArgumentToArray(
        parser,
        nargparse::structures::Argument{
            .type = structures::ArgumentType::kFloat,
            .arg_count = arg_count,
            .name=name,
            .short_name = short_name,
            .full_name = full_name,
            .verbose_name = description,
            .value_float = value,
            .validate_float = validate,
        }
    );
}

void nargparse::AddArgument(
    ArgumentParser& parser, const char* short_name, const char* full_name,
    char (*value)[], const char* name, ArgumentsCount arg_count, 
    bool (*validate)(const char* const&), const char* description
) {
    AddArgumentToArray(
        parser,
        nargparse::structures::Argument{
            .type = structures::ArgumentType::kChars,
            .arg_count = arg_count,
            .name=name,
            .short_name = short_name,
            .full_name = full_name,
            .verbose_name = description,
            .value_chars = value,
            .validate_char = validate,
        }
    );
}

void nargparse::AddArgument(
    ArgumentParser& parser, int* value, 
    const char* name, ArgumentsCount args_count, 
    bool (*validate)(const int&), const char* verbose_name
) {
    AddArgumentToArray(
        parser,
        {
            .type=structures::ArgumentType::kInt,
            .arg_count=args_count,
            .name=name,
            .verbose_name=verbose_name,
            .value_int=value,
            .validate_int=validate,
        }
    );
}

void nargparse::AddArgument(
    ArgumentParser& parser, float* value, 
    const char* name, ArgumentsCount args_count, 
    bool (*validate)(const float&), const char* verbose_name
) {
    AddArgumentToArray(
        parser,
        {
            .type=structures::ArgumentType::kFloat,
            .arg_count=args_count,
            .name=name,
            .verbose_name=verbose_name,
            .value_float=value,
            .validate_float=validate,
        }
    );
}

void nargparse::AddArgument(
    ArgumentParser& parser, char (*value)[], 
    const char* name, ArgumentsCount args_count, 
    bool (*validate)(const char* const&), const char* verbose_name
) {
    AddArgumentToArray(
        parser,
        {
            .type=structures::ArgumentType::kChars,
            .arg_count=args_count,
            .name=name,
            .verbose_name=verbose_name,
            .value_chars=value,
            .validate_char=validate,
        }
    );
}

void nargparse::AddHelp(ArgumentParser& parser, char* help) {
    if (help) {
        for (int i = 0; help[i] != '\0'; ++i) {
            parser.help[i] = help[i];
            parser.help[i + 1] = '\0';
        }
        return;
    }
    int help_iter = 0;
    for (int i = 0; i < parser.size; ++i) {
        if (parser.args[i].short_name) {
            std::strcpy(&parser.help[help_iter], parser.args[i].short_name);
            help_iter += std::strlen(parser.args[i].short_name);
            parser.help[help_iter++] = ' ';
        }
        if (parser.args[i].full_name) {
            std::strcpy(&parser.help[help_iter], parser.args[i].full_name);
            help_iter += std::strlen(parser.args[i].full_name);
            parser.help[help_iter++] = ' ';
        } 
        if (parser.args[i].name) {
            std::strcpy(&parser.help[help_iter], parser.args[i].name);
            help_iter += std::strlen(parser.args[i].name);
            parser.help[help_iter++] = ' ';
        }
        if (parser.args[i].verbose_name) {
            std::strcpy(&parser.help[help_iter], parser.args[i].verbose_name);
            help_iter += std::strlen(parser.args[i].verbose_name);
        }
        parser.help[help_iter++] = '\n';
    }
    parser.help[help_iter] = '\0';
    // AddArgumentToArray(
    //     parser, 
    //     {
    //     .type=structures::ArgumentType::kChars,
    //     .arg_count=kNargsZeroOrMore,
    //     .full_name="--help",
    //     // .value_chars = &(new char[parser.max_char_arg_length])
    //     }
    // );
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

void AllocateMemoryArgValues(
    nargparse::structures::Argument& arg, void* values
) {
    if (arg.values.size < arg.values.capacity) {
        return;
    }
    arg.values.capacity *= 2;
    namespace s = nargparse::structures;
    
    if (arg.type == s::ArgumentType::kInt) {
        arg.values.values_int = new int[arg.values.capacity];
    } else if (arg.type == s::ArgumentType::kFloat) {
        arg.values.values_float = new float[arg.values.capacity];
    } else {
        arg.values.values_char = new char*[arg.values.capacity];
    }
    for (int i = 0; i < arg.values.size; ++i) {
        if (arg.type == s::ArgumentType::kInt) {
            arg.values.values_int[i] = static_cast<int*>(values)[i];
        } else if (arg.type == s::ArgumentType::kFloat) {
            arg.values.values_float[i] = static_cast<float*>(values)[i];
        } else {
            arg.values.values_char[i] = static_cast<char**>(values)[i]; // TODO: fix void* into char*
            delete[] static_cast<char**>(values)[i];
        }
    }
    if (arg.type == s::ArgumentType::kInt) {
        delete[] static_cast<int*>(values);
    }
    else if (arg.type == s::ArgumentType::kFloat) {
        delete[] static_cast<float*>(values);
    }
    else if (arg.type == s::ArgumentType::kChars) {
        delete[] static_cast<char*>(values);
    }
}

void AddValueToArg(nargparse::structures::Argument& arg, void* value) {
    if (arg.type == nargparse::structures::ArgumentType::kInt) {
        AllocateMemoryArgValues(arg, arg.values.values_int);
        arg.values.values_int[arg.values.size++] = *static_cast<int*>(value);
    }
    // TODO: for other types
    arg.written = true;
}

int FindArgByName(nargparse::ArgumentParser& parser, const char* const name) {
    for (int i = 0; i < parser.size; ++i) {
        nargparse::structures::Argument& arg = parser.args[i];
        if (arg.short_name && ::strcmp(arg.short_name, name) == 0
        || arg.full_name && ::strcmp(arg.full_name, name) == 0) {
            return i;
        }
    }
    return -1;
}

int FindNextPositionalArg(nargparse::ArgumentParser& parser, int current_pos_arg) {
    if (current_pos_arg == 0) {
        current_pos_arg = -1;
    }
    for (int i = current_pos_arg + 1; i < parser.size; ++i) {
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

bool IsManyArgValues(nargparse::structures::Argument& arg) {
    if (arg.arg_count == nargparse::ArgumentsCount::kNargsOneOrMore
    || arg.arg_count == nargparse::ArgumentsCount::kNargsZeroOrMore) {
        return true;
    }
    return false;
}

bool IsArgRequired(nargparse::structures::Argument& arg) {
    return (arg.arg_count == nargparse::ArgumentsCount::kNargsOneOrMore
    || arg.arg_count == nargparse::ArgumentsCount::kNargsRequired);
}

bool IsMissingArg(nargparse::structures::Argument& arg) {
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
        } else if (index == -1) {
            pos_arg_index = FindNextPositionalArg(parser, pos_arg_index);
            if (pos_arg_index == -1) {
                // no more positional args
                return false;
            }
            // arg = parser.args[pos_arg_index];
            index = pos_arg_index;
            i--;
        }

        structures::Argument& arg = parser.args[index];
        if (arg.type == structures::ArgumentType::kFlag) {
            *arg.value_bool = true;
            continue;
        }
        if (IsManyArgValues(arg)) {
            if (arg.type == structures::ArgumentType::kInt) {
                while (i + 1 < argc && IsInt(argv[i + 1])) {
                    int val = atoi(argv[++i]);
                    if (arg.validate_int && !arg.validate_int(val)) {
                        return false;
                    }
                    if (arg.values.size == 0) {
                        *arg.value_int = val;
                    }
                    AddValueToArg(arg, &val);
                }
            }
            else if (arg.type == structures::ArgumentType::kFloat) {
                while (i + 1 < argc && IsFloat(argv[i + 1])) {
                    float val = atof(argv[++i]);
                    if (arg.validate_float && !arg.validate_float(val)) {
                        return false;
                    }
                    if (arg.values.size == 0) {
                        *arg.value_float = val;
                    }
                    AddValueToArg(arg, &val);
                }
            } 
            else {
                while (i + 1 < argc && !IsInt(argv[i + 1]) && !IsFloat(argv[i + 1])
                && std::strlen(argv[i + 1]) < parser.max_char_arg_length) {
                    const char* val = argv[++i];
                    if (arg.validate_char && !arg.validate_char(val)) {
                        return false;
                    }
                    if (arg.values.size == 0) {
                        std::strcpy(*arg.value_chars, val);
                    }
                    AddValueToArg(arg, &val);
                }
            }
        }
        else {
            i++;
            if (i >= argc || arg.written) {
                return false;
            }
            if (arg.type == structures::ArgumentType::kInt) {
                if (!IsInt(argv[i])) {
                    return false;
                }
                int val = atoi(argv[i]);
                if (arg.validate_int && !arg.validate_int(val)) {
                    return false;
                }
                *arg.value_int = val;
            }
            else if (arg.type == structures::ArgumentType::kFloat) {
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
                || std::strlen(argv[i]) > parser.max_char_arg_length) {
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
    if (parser.args[arg_index].type == structures::ArgumentType::kInt) {
        *static_cast<int*>(value) = parser.args[arg_index].values.values_int[index];
    }
    if (parser.args[arg_index].type == structures::ArgumentType::kFloat) {
        *static_cast<float*>(value) = parser.args[arg_index].values.values_int[index];
    }
    if (parser.args[arg_index].type == structures::ArgumentType::kChars) {
        *static_cast<char*>(value) = parser.args[arg_index].values.values_int[index];
    }
    return true;
}


void nargparse::FreeParser(ArgumentParser& parser) {
    // for (int i = 0; i < parser.size; ++i) {
    //     if (IsManyValuesInArgument(parser, i)) {
    //         delete[] parser.args[i].values.values_int;
    //     }
    // }
    delete[] parser.args;
}
