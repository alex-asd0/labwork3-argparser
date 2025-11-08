#pragma once

#include <cinttypes>

namespace nargparse{
    enum ArgumentsCount{
        kNargsZeroOrMore,
        kNargsOneOrMore,
        kNargsRequired,
        kNargsOptional
    };
    namespace structures {
        struct MultipleArgumentValues{
            int capacity = 1;
            int size = 0;
            int* values_int;
            float* values_float;
            char** values_char;
        };

        enum class ArgumentType {
            kFlag = 0,
            kInt,
            kFloat,
            kChars,
        };
        struct Argument{
            ArgumentType type;
            ArgumentsCount arg_count = ArgumentsCount::kNargsRequired;

            bool written = false;

            const char* name = nullptr; // unique name
            const char* short_name = nullptr; // command names
            const char* full_name = nullptr;
            const char* verbose_name = nullptr;

            bool* value_bool = nullptr;
            int* value_int = nullptr;
            float* value_float = nullptr;
            char (*value_chars)[] = nullptr;
            MultipleArgumentValues values;
            
            bool (*validate_int)(const int&) = nullptr;
            bool (*validate_float)(const float&) = nullptr;
            bool (*validate_char)(const char* const&) = nullptr;
        };
    } // namespace structures

    struct ArgumentParser {
        const char* name;
        
        structures::Argument* args;
        int capacity = 1;
        int size = 0;
        int required_args_num = 0;
        
        int max_char_arg_length;
        char help[500];
    };

    ArgumentParser CreateParser(const char* name, int max_char_arg_length=0);

    void AddFlag(
        ArgumentParser& parser, const char* short_name, 
        const char* full_name, bool* flag, const char* verbose_name=nullptr, 
        bool default_value=false
    );

    void AddArgument(
        ArgumentParser& parser, const char* short_name, const char* full_name,
        int* value, const char* name=nullptr, ArgumentsCount arg_count=kNargsRequired, 
        bool (*validate)(const int&)=nullptr, const char* description=nullptr
    );

    void AddArgument(
        ArgumentParser& parser, const char* short_name, const char* full_name,
        float* value, const char* name=nullptr, ArgumentsCount arg_count=kNargsRequired,
        bool (*validate)(const float&)=nullptr, const char* description=nullptr
    );

    void AddArgument(
        ArgumentParser& parser, const char* short_name, const char* full_name,
        char (*value)[], const char* name=nullptr, ArgumentsCount arg_type=kNargsRequired,
        bool (*validate)(const char* const&)=nullptr, const char* description=nullptr
    );


    void AddArgument(
        ArgumentParser& parser, int* value, const char* name,
        ArgumentsCount arg_count=kNargsRequired, 
        bool (*condition)(const int&)=nullptr, const char* verbose_name=nullptr
    );

     void AddArgument(
        ArgumentParser& parser, float* value, const char* name,
        ArgumentsCount arg_count=kNargsRequired, 
        bool (*condition)(const float&)=nullptr, const char* verbose_name=nullptr
    );

    void AddArgument(
        ArgumentParser& parser, char (*value)[], const char* name,
        ArgumentsCount arg_count=kNargsRequired, 
        bool (*condition)(const char* const&)=nullptr, const char* verbose_name=nullptr
    );

    void AddHelp(ArgumentParser& parser, char* help=nullptr);

    void PrintHelp(ArgumentParser& parser);

    bool Parse(ArgumentParser& parser, int argc, const char** argv);

    bool Parse(ArgumentParser& parser, int argc, char** argv);

    int GetRepeatedCount(ArgumentParser& parser, const char* name);

    bool GetRepeated(ArgumentParser& parser, const char* name, int index, void* value);

    void FreeParser(ArgumentParser& parser);
} // namespace nargparse
