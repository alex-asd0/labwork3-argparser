#include "argparser.h"
#include "help.h"
#include "argument.hpp"
#include "parser.hpp"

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
        int index = parsing::FindArgByName(parser, argv[i]);

        if (check_types::IsEqualSignSyntax(argv[i])) {
            index = parsing::FindArgByNameEqualSyntax(parser, argv[i]);
            argv[i] = &(argv[i][parsing::FindEqualInArgv(argv[i]) + 1]);
            i--;
        } 
        else if (index == -1) {
            pos_arg_index = parsing::FindNextPositionalArg(parser, pos_arg_index);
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
        while (i + 1 < argc && parsing::ReadValueToArg(parser, arg, argv[i + 1], code)) {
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
    int arg_index = arg_values::GetArgIndexByName(parser, name);
    if (arg_index == -1) {
        return -1;
    }
    argument::Argument& arg = parser.args[arg_index];
    if (!arg_status::IsManyValues(arg)) {
        return -1;
    }
    return arg.values.size;
}

bool nargparse::GetRepeated(
    ArgumentParser& parser, const char* name, int index, void* value
) {
    int arg_index = arg_values::GetRepeatedArgumentIndex(parser, name, index);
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
        arg_values::FreeArgValues(parser.args[i]);
    }
    delete[] parser.args;
}
