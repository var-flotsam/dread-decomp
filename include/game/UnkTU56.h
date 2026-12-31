#pragma once

// UnkTU56: functions of this translation unit that other files call (tools/tu_map.py unit 56,
// 0x710007bb30-0x710007e6c4). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CRntFile.h"
#include "base/global/CRntString.h"
#include "types.h"

struct UnkFileReader;
struct UnkStrPair_0x10;

s64 CRntFile_ReadFormat(base::global::CRntFile* file, const char* format, ...);
s64 CRntFile_ReadCString(void*, const char**);  // The next string of the stream, in place.
// Copy-constructs a file from another one (its contents copied into a block of its own).
void fn_710007beac(base::global::CRntFile* self, const base::global::CRntFile* other, u32 flags, base::IAllocator* allocator);
// The file's constructor over existing data.
void fn_710007c080(base::global::CRntFile* file, void* data, u32 flags, u64 size);
// Formatted stream write ("i" integer, "b" bool, "f" float, "s" string).
s64 CRntFile_WriteFormat(void* stream, const char* format, ...);
u64 fn_710007c70c(base::global::CRntFile* file, void* dest, u64 size);
bool fn_710007c1ac(UnkFileReader* self, const UnkStrPair_0x10* path, const base::global::CRntString* mode);
// Reads a string from the stream into `buf`.
u64 fn_710007ca94(base::global::CRntFile* file, char* buf);
