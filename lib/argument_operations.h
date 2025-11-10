#pragma once

#include "argparser.h"

namespace arg_operations {
void AllocateMemory(nargparse::ArgumentParser& parser);

void Add(
    nargparse::ArgumentParser& parser,
    const nargparse::argument::Argument& arg
);

namespace status{
bool IsRequired(nargparse::argument::Argument& arg);

bool IsMissed(nargparse::argument::Argument& arg);

bool IsManyValues(nargparse::argument::Argument& arg);
} // namespace status


namespace values {
void Free(nargparse::argument::Argument& arg);

void AllocateMemory(nargparse::ArgumentParser& parser,
    nargparse::argument::Argument& arg, void* values
);

void Add(nargparse::ArgumentParser& parser,
    nargparse::argument::Argument& arg, const void* value);

int GetArgIndexByName(nargparse::ArgumentParser& parser, const char* name);

int GetRepeatedArgumentIndex(
    nargparse::ArgumentParser& parser, const char* name, int index
);
} // namespace values
} // namespace arg