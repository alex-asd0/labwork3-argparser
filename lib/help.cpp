#include "help.h"

#include "argparser.h"

#include <cstring>

namespace help {
void AllocateMemory(char* help, int iter, int& size, const char* info) {
    if (iter + std::strlen(info) < size) {
        return;
    }
    size *= 2;
    char* new_help = new char[size];
    std::strcpy(new_help, help);
    delete[] help;
    help = new_help;

    AllocateMemory(help, iter, size, info);
}

void AddInfo(const char* info, char* help, int& iter, int& size) {
    AllocateMemory(help, iter, size, info);

    std::strcpy(&help[iter], info);
    iter += std::strlen(info);
    if (info == kLineDelimeter) {
        return;
    }
    std::strcpy(&help[iter], kDataDelimeter);
    iter += std::strlen(kDataDelimeter);
}

void AddTypeInfo(nargparse::argument::Argument& arg, char* help, int& iter, int& size) {
    namespace argum = nargparse::argument;
    switch (arg.type){
        case argum::ArgumentType::kChars:
            AddInfo(kCharTypeName, help, iter, size);
            break;
        case argum::ArgumentType::kFlag:
            AddInfo(kFlagTypeName, help, iter, size);
            break;
        case argum::ArgumentType::kFloat:
            AddInfo(kFloatTypeName, help, iter, size);
            break;
        case argum::ArgumentType::kInt:
            AddInfo(kIntTypeName, help, iter, size);
            break;
    }
}

void AddValuesModeInfo(nargparse::argument::Argument& arg, char* help, int& iter, int& size) {
    switch (arg.values_mode) {
        case nargparse::ArgumentValuesMode::kNargsOneOrMore:
            AddInfo(kOneOrMoreName, help, iter, size);
            break;
        case nargparse::ArgumentValuesMode::kNargsOptional:
            AddInfo(kOptionalName, help, iter, size);
            break;
        case nargparse::ArgumentValuesMode::kNargsRequired:
            AddInfo(kRequiredName, help, iter, size);
            break;
        case nargparse::ArgumentValuesMode::kNargsZeroOrMore:
            AddInfo(kZeroOrMoreName, help, iter, size);
            break;
    }
}

void AddNameInfo(nargparse::argument::Argument& arg, char* help, int& iter, int& size) {
    if (arg.short_name) {
        AddInfo(arg.short_name, help, iter, size);
    }
    if (arg.full_name) {
        AddInfo(arg.full_name, help, iter, size);
    } 
    if (arg.name) {
        AddInfo(arg.name, help, iter, size);
    }
    if (arg.description) {
        AddInfo(arg.description, help, iter, size);
    }
}

void Generate(nargparse::ArgumentParser& parser) {
    int help_iter = 0;
    int help_size = 1;
    for (int i = 0; i < parser.size; ++i) {
        nargparse::argument::Argument& arg = parser.args[i];
        AddNameInfo(arg, parser.help, help_iter, help_size);
        AddTypeInfo(arg, parser.help, help_iter, help_size);
        AddValuesModeInfo(arg, parser.help, help_iter, help_size);

        AddInfo(kLineDelimeter, parser.help, help_iter, help_size);
    }
}
} // namespace help