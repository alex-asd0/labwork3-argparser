#pragma once

#include "argparser.h"

namespace help {
    static const char* kCharTypeName = "word";
    static const char* kIntTypeName = "int";
    static const char* kFloatTypeName = "float";
    static const char* kFlagTypeName = "flag";

    static const char* kDataDelimeter = " ";
    static const char* kLineDelimeter = "\n";

    static const char* kOneOrMoreName = "required many values argument";
    static const char* kRequiredName = "one required argument";
    static const char* kOptionalName =  "optional argument";
    static const char* kZeroOrMoreName = "optional many values argument";

    void AddInfo(const char* info, char* help, int& iter);

    void AddTypeInfo(nargparse::argument::Argument& arg, char* help, int& iter);

    void AddValuesModeInfo(nargparse::argument::Argument& arg, char* help, int& iter);

    void AddNameInfo(nargparse::argument::Argument& arg, char* help, int& iter);

    void Generate(nargparse::ArgumentParser& parser);
} // namespace help
