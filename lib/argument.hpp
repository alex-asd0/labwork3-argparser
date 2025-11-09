#pragma once

#include "argparser.h"

namespace arg_status{
bool IsRequired(nargparse::argument::Argument& arg);

bool IsMissed(nargparse::argument::Argument& arg);

bool IsManyValues(nargparse::argument::Argument& arg);
} // namespace arg_status


namespace arg_values {
void FreeArgValues(nargparse::argument::Argument& arg);

void AllocateMemoryArgValues(nargparse::ArgumentParser& parser,
    nargparse::argument::Argument& arg, void* values
);

void AddValueToArg(nargparse::ArgumentParser& parser,
    nargparse::argument::Argument& arg, const void* value);

    
int GetArgIndexByName(nargparse::ArgumentParser& parser, const char* name);

int GetRepeatedArgumentIndex(
    nargparse::ArgumentParser& parser, const char* name, int index
);
} // namespace arg_values
