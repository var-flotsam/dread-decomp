#pragma once

// CMeleeComponent: functions and globals of this translation unit that other files use (tools/tu_map.py unit 1421,
// 0x71009285e0-0x71009323c0). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/global/CStrId.h"
#include "base/global/CFilePathStrId.h"
#include "types.h"

struct UnkMelee;
struct UnkMeleeActor_l92b738;
struct UnkMeleeHit_l92b738;
struct UnkMeleeRequest_l92b738;
struct UnkMelee_l92b738;
struct UnkMelee2_ovb0041;
struct UnkMeleeVictim_ovb0041;
struct UnkMeleeTU;
struct UnkTokenList_0x70;
struct UnkWeakTarget;
struct UnkWeakTargetSlot_A5_b63;
struct UnkMeleeComponent;
bool fn_710092b6f8(void* component);
bool fn_710092b604(UnkMeleeComponent* self);
extern char g_unk_7101a838c8[];  // Derived part's vtable.
extern void* g_unk_7101a83750[];
void fn_710092f0b4(UnkWeakTargetSlot_A5_b63* self, UnkWeakTarget* target);
void fn_71009319dc(const char*, const char*, UnkTokenList_0x70*);
void fn_7100931c34(UnkTokenList_0x70*);
s32 fn_710092b970(UnkMelee_l92b738* self, UnkMeleeActor_l92b738* actor, UnkWeakTarget* other, UnkMeleeRequest_l92b738* request, UnkMeleeHit_l92b738* hit);
bool fn_710092e0a8(UnkMelee2_ovb0041* self, const base::math::CVector3D* pos, UnkMeleeVictim_ovb0041* victim, void* extra, bool only_in_front, f32 scale);
extern UnkMeleeTU g_unk_7172738588 __attribute__((visibility("hidden")));
const base::global::CStrId* fn_710092dfd4(bool second);
const base::global::CFilePathStrId& fn_710092f204(UnkMelee* self, s32 kind);
