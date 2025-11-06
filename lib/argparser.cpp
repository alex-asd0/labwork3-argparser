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

    nargparse::structures::Argument* args = parser.args;

    parser.capacity *= 2;
    parser.args = new nargparse::structures::Argument[parser.capacity];

    for (int i = 0; i < parser.size; ++i) {
        parser.args[i] = args[i];
    }
    delete[] args;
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

bool IsNumber(const char* s) {
    for (const char* i = s; *i != '\0'; ++i) {
        if (!('0' <= *i && *i <= '9')) {
            return false;
        }
    }
    return true;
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
}

bool nargparse::Parse(nargparse::ArgumentParser& parser, int argc, const char** argv) {
    if (argc == 2 && (std::strcmp(argv[1], "--help") == 0)) {
        PrintHelp(parser);
        return true;
    }
    int pos_args = -1;
    for (int i = 1; i < argc; ++i) {
        int arg_index = -1;
        for (int j = 0; j < parser.size; ++j) {
            if (parser.args[j].full_name && std::strcmp(argv[i], parser.args[j].full_name) == 0
            || parser.args[j].short_name && std::strcmp(argv[i], parser.args[j].short_name) == 0) {
                arg_index = j;
                break;
            }
        }
        if (arg_index == -1) {
            int old_pos_arg = pos_args;
            for (int j = pos_args + 1; j < parser.size; ++j) {
                if (
                parser.args[j].full_name == nullptr && (
                parser.args[j].arg_count == ArgumentsCount::kNargOnePositional
                || IsManyValuesInArgument(parser, j))
                ) {
                    pos_args = j;
                    
                    break;
                }
            }
            if (old_pos_arg == pos_args) {
                return false;
            }
            structures::Argument& arg = parser.args[pos_args];
            if (arg.arg_count == ArgumentsCount::kNargOnePositional) {
                int val = atoi(argv[i]);
                if (arg.validate_int && !arg.validate_int(val)) {
                    return false;
                }
                    
                *arg.value_int = val;
                continue;
            }
            if (arg.type == structures::ArgumentType::kInt) {
                while (i < argc && IsNumber(argv[i])) {
                    int val = atoi(argv[i++]);
                    if (arg.validate_int && !arg.validate_int(val)) {
                        return false;
                    }
                    AddValueToArg(arg, &val);
                }
            } // TODO: other types too

            // сомнительно, может потом можно дополнять, но это странно для позиционного аргумента
            if (arg.arg_count == kNargsZeroOrMore && arg.values.capacity == 0) {
                return false;
            }
            arg.written = true;
            i -= 1;
            continue;
        }

        structures::Argument& arg = parser.args[arg_index];
        arg.written = true;

        if (arg.type == structures::ArgumentType::kFlag) {
            *arg.value_bool = true;
            continue;
        }
        if (IsManyValuesInArgument(parser, arg_index)) {
            AddValueToArg(arg, &argv[++i]);
        }
        if (arg.type == structures::ArgumentType::kInt) {
            int val = atoi(argv[++i]);
            if (arg.validate_int && !arg.validate_int(val)) {
                return false;
            }
            *arg.value_int = val;
            continue;
        }
        else if (arg.type == structures::ArgumentType::kFloat) {
            int val = atof(argv[++i]);
            if (arg.value_float && !arg.validate_float(val)) {
                return false;
            }
            *arg.value_float = val;
            continue;
        }
        else if (arg.type == structures::ArgumentType::kChars) {
            if (std::strlen(argv[++i]) > parser.max_char_arg_length) {
                return false;
            }
            if (arg.validate_char && !arg.validate_char(argv[i])) {
                return false;
            }
            std::strcpy(*arg.value_chars, argv[i]);
        }
    }
    for (int i = 0; i < parser.size; ++i) {
        if (parser.args[i].arg_count == kNargsRequired && !parser.args[i].written) {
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
    for (int i = 0; i < parser.size; ++i) {
        if (IsManyValuesInArgument(parser, i)) {
            delete[] parser.args[i].values.values_int;
        }
    }
    delete[] parser.args;
}
