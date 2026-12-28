#pragma once

// CAbilityGhostAura: functions and globals of this translation unit that other files use (tools/tu_map.py unit 430,
// 0x7100306910-0x71003162a8). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/UnkTUProperty.h"
#include "types.h"

struct UnkGhostAura_b66a2;
struct UnkGhostAuraTrailPoint_l310164;
struct UnkDoorLifeOwner_b56;
struct UnkDoorLifeShield_b56;
struct UnkAccessTarget_la70e48;
struct CGrappleBeamGun;
struct UnkAuraGunOwner;
struct WeakHandle;
struct UnkWeakTarget;
struct UnkAbility;
struct UnkGhostAura_A2_b70;
struct UnkSelf;
struct UnkSelf_710030c0c0;
const base::global::CStrId& fn_7100308c74();  // The ability's id.
u32 fn_7100309568(UnkAbility* ability);
void fn_7100309fd8(UnkGhostAura_A2_b70* self, u32 a, u32 b);
bool fn_710030b8b4(UnkSelf_710030c0c0* self, void* a2, void* zero);
void fn_710030def0(UnkSelf_710030c0c0* self, void* a1, void* a2, void* a3, f32 f, u32 a4, void* a5, void* a6);
extern void* g_unk_7101a22d48[];  // The vtable of a listener (UnkAttackListener in game/CAttack.h).
extern void* g_unk_7101a22cb8[];
extern void* g_unk_7101a22d18[];
extern char g_unk_7101a22ce8[];
struct UnkWeakRef;
void fn_7100316018(UnkWeakTarget* self, UnkWeakRef* out);
CGrappleBeamGun* fn_710030c5fc(UnkAuraGunOwner* self, const base::global::CStrId& id);
extern void* g_unk_7101a22a88[];
extern f32 g_unk_7101a22a70;
extern f32 g_unk_7101a22a74;
extern f32 g_unk_7101a22a78;
extern f32 g_unk_7101a22a7c;
void fn_710031433c(UnkAccessTarget_la70e48* target, void* params);
extern void* g_unk_7101a22c60[];
UnkDoorLifeShield_b56* fn_710030a820(UnkDoorLifeOwner_b56* owner);
bool fn_710030bf8c(UnkGhostAura_b66a2* self);
extern UnkTunable g_tunable_ability_ghost_aura;
bool fn_710030a7b8(UnkAbility* ability);
void fn_71003104e8(UnkSelf_710030c0c0* self, void* a1, u32 a4, void* a3, void* a5,
                   base::global::CRntVector<UnkGhostAuraTrailPoint_l310164>& trail, u32* out);
