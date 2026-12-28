#pragma once

// UnkTU2523: functions and globals of this translation unit that other files use (tools/tu_map.py unit 2523,
// 0x7100d70c1c-0x7100d8b794). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/global/CRntVector.h"
#include "base/snd/SoundHandle.h"
#include "base/UnkStrIdPathPair.h"
#include "game/UnkXformNode.h"
#include "types.h"

struct UnkGroundEntity;
struct UnkGroundPoint;
struct UnkBossOwner_b49;
struct UnkEntityCollided;
struct UnkEntry_b43a3;
struct UnkSpawnedActor_ovb0065;
struct UnkHyperBeamEffectDesc;
struct UnkHyperBeamEffectHandle;
struct UnkActorPosition;
struct WeakHandle;
struct UnkActor;
struct UnkActor_7101105e44;
struct UnkDropCameraVec3;
struct UnkEntityBounds;
struct UnkEntityBox;
struct UnkEntityWithSound;
struct UnkKraidCreatureVec;
struct UnkPlayer;
struct UnkShipRechargeEntity_b49a4;
namespace base::snd { struct SoundHandle; }
struct UnkWeakTarget;
void* fn_7100d7842c(void* self);
UnkKraidCreatureVec fn_7100d7be08(void* actor);
void fn_7100d7c510(UnkShipRechargeEntity_b49a4* entity, base::snd::SoundHandle* handle, f32 fade, f32 delay);
const UnkDropCameraVec3* fn_7100d7c9f4(UnkPlayer* player);
base::snd::SoundHandle fn_7100d7c45c(UnkEntityWithSound* self, void* a, void* b, u32 c);
// Plays a sound description (game/sound/UnkSoundDesc.h) on the entity, if it has a sound component.
base::snd::SoundHandle fn_7100d7c374(UnkEntityWithSound* self, void* desc, void* b, bool c, bool d, bool e);
void fn_7100d7b054(void* target, f32 delay);
void fn_7100d7c548(UnkActor* self, const UnkStrIdPathPair* ids, f32 fade_out, f32 delay);
UnkEntityBox fn_7100d7bc70(const UnkEntityBounds* self);
void fn_7100d7add4(UnkActor_7101105e44* actor, bool value);
void fn_7100d7babc(UnkWeakTarget* entity, bool flag, f32 value);
void fn_7100d7c48c(void* target, void* name, f32 a, f32 b);
void fn_7100d80b84(void* self);  // Re-points `current` at (index, element).
extern void* g_unk_71727b85d0;
WeakHandle* fn_7100d78378(UnkWeakTarget* self);
void fn_7100d7c94c(UnkActor*, const u64*);
bool fn_7100d7bea0(UnkActor* owner, u32 mode);
UnkActorPosition fn_7100d7b7a8(UnkActor* actor);
const base::global::CStrId* fn_7100d7ba84(UnkSpawnedActor_ovb0065*);
UnkHyperBeamEffectHandle fn_7100d7c614(UnkActor* owner, const UnkHyperBeamEffectDesc* desc, const base::global::CStrId* name, u32 a, u32 b, u32 c);
void fn_7100d8865c(base::global::CRntVector<UnkEntry_b43a3>* self, const UnkEntry_b43a3* value);
char* fn_7100d7820c(char* p0, u32 p1, u32 p2, u32 p3, u32 p4);
// Defined in this unit and called from other units' files (placeholder name).
base::snd::SoundHandle fn_7100d7c42c(UnkEntityWithSound* self, void* a, void* b, void* c, u32 group);
extern void* g_unk_7101aa8e80[];
base::math::Vector3 fn_7100d7c7a0(const UnkEntityCollided* self);
void* fn_7100d7c214(char* self);
base::snd::SoundHandle fn_7100d7c2f0(UnkEntityWithSound* self, const u32* params, bool a, bool b, bool c);
bool fn_7100d7b184(UnkBossOwner_b49* owner);
// The entity's step, and the factor its time is scaled by.
struct UnkEntityUpd_b0220;
struct UnkFactorEntity;
void fn_7100d7b068(f32 dt, UnkEntityUpd_b0220* self, bool flag);
f32 fn_7100d7ce40(UnkFactorEntity* self);
struct UnkEntityGuarded;
void fn_7100d7b238(UnkEntityGuarded* self, void* a);
void fn_7100d7b1c0(void* entity, bool flag, f32 dt);
UnkGroundPoint fn_7100d7b540(UnkGroundEntity* self, const UnkGroundPoint* pos);
void fn_7100d7c604(void* owner, u64* path);
