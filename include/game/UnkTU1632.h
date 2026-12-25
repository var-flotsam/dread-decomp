#pragma once

// UnkTU1632: functions and globals of this translation unit that other files use (tools/tu_map.py unit 1632,
// 0x7100ad2d8c-0x7100ad3ce4). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntString.h"
#include "base/reflection/TypeConverter.h"
#include "types.h"

struct UnkTUHeader;
struct UnkValue;

void* fn_7100ad37c0(void*, void*) __attribute__((visibility("hidden")));
extern char g_unk_7172756940;
extern UnkValue g_unk_7172756968;
extern UnkValue g_unk_7172756978;
extern UnkValue g_unk_7172756988;
extern UnkTUHeader g_unk_7172756998 __attribute__((visibility("hidden")));
base::global::CRntString JoinValueListIntoSeparatedString(void* source);
extern base::reflection::TypeConverter g_unk_7172756948;
