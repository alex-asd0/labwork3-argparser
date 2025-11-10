#pragma once

#include "argparser.h"
#include "struct.h"

namespace arg {
void AllocateMemory(nargparse::ArgumentParser& parser);

void Add(
    nargparse::ArgumentParser& parser,
    const arg::Argument& arg
);

namespace status{
bool IsRequired(arg::Argument& arg);

bool IsMissed(arg::Argument& arg);

bool IsManyValues(arg::Argument& arg);
} // namespace status


namespace values {
void Free(arg::Argument& arg);

void AllocateMemory(nargparse::ArgumentParser& parser,
    arg::Argument& arg, void* values
);

void Add(nargparse::ArgumentParser& parser,
    arg::Argument& arg, const void* value);

int GetArgIndexByName(nargparse::ArgumentParser& parser, const char* name);

int GetRepeatedArgumentIndex(
    nargparse::ArgumentParser& parser, const char* name, int index
);
} // namespace values
} // namespace arg