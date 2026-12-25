#pragma once

// UnkTU2727: functions and globals of this translation unit that other files use (tools/tu_map.py unit 2727,
// 0x71011902d4-0x7101192628). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkMenuSoundOwner_l191198;

namespace base::global {
class CRntString;
}

struct UnkNamedObject;
struct UnkNamedUser;
// The user registered for `name` with the named object.
UnkNamedUser* fn_7101190890(UnkNamedObject* self, base::global::CRntString name);
extern void* g_unk_7101cb51b8[];
char* fn_7101192390(char* p0);
void fn_7101191198(UnkMenuSoundOwner_l191198* self, f32 value);
