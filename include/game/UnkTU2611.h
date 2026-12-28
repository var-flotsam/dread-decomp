#pragma once

// UnkTU2611: functions and globals of this translation unit that other files use (tools/tu_map.py unit 2611,
// 0x7100fa99bc-0x7100fadb10). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkMask.h"
#include "base/global/CStrId.h"
#include "types.h"

struct UnkNameSet_ovb0259;
struct UnkSubAreaRecord_0x188;
struct UnkSubareaIdLists;
struct UnkSubareaNamedEntry;
struct UnkSubareaNamedList;
struct UnkSubArea;
struct UnkSubareaSetupState;
struct UnkSetupNamedDef;
struct UnkGeneratorRecord_ovb0120;
void fn_7100fa99bc(UnkGeneratorRecord_ovb0120* self);
void fn_7100fab18c(UnkGeneratorRecord_ovb0120* self, UnkGeneratorRecord_ovb0120* other);
// Applies `mask` to a sub-area (`c` is the other sub-area of a change, or null).
void fn_7100fac120(UnkSubArea* area, UnkMask mask, bool a, bool b, void* c, bool d);
extern UnkSetupNamedDef g_unk_71729ee018;  // The definition the setup chain is read under.
UnkSubareaNamedEntry* fn_7100fab838(UnkSubareaNamedList* self, const base::global::CStrId* id);
bool fn_7100fad66c(UnkSubareaIdLists* self, const base::global::CStrId* id);
const base::global::CStrId* fn_7100fac818(UnkSubArea*, u32);
// Makes the setup named by `id` the current one of a setup state (false when it is empty, already the last one, or
// unknown).
bool fn_7100fabd60(UnkSubareaSetupState* self, const base::global::CStrId* id, bool refresh, bool handOver);
// Destroys a 0x188-byte sub-area record.
void fn_7100faa3d8(UnkSubAreaRecord_0x188* self);
void fn_7100facf04(UnkSubArea* area, UnkMask mask, bool on);
bool fn_7100fad0bc(UnkSubAreaRecord_0x188* self, const base::global::CStrId* id, bool flag, bool other);
bool fn_7100fab880(UnkNameSet_ovb0259* self, bool flag);
void fn_7100faca84(void* self, char* source);
void fn_7100fad6b0(UnkSubareaSetupState* state, const base::global::CStrId& from, const base::global::CStrId& to);
