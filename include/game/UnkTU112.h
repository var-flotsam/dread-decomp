#pragma once

// UnkTU112: functions and globals of this translation unit that other files use (tools/tu_map.py unit 112,
// 0x71001395b8-0x7100140988). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntString.h"
#include "base/reflection/CClass.h"
#include "types.h"

struct UnkTunableLine;
struct UnkEntry_710013c3c8;
struct UnkTunableObject;
struct UnkTunableRegistry;
UnkTunableObject* FindTunableObjectByName(UnkTunableRegistry* self, const char* name, bool qualified);
void fn_710013ffbc(UnkEntry_710013c3c8*, void*);
// A copy of `str` with every `from` replaced by `to`.
UnkTunableLine ReplaceAllSubstrings(const base::global::CRntString* str, const char* from, const char* to);
extern base::reflection::CType g_unk_710b371c60;  // the tunable registry's type (base::tunable::CTunableManager)
