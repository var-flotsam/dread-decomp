#pragma once

// UnkTU437: functions and globals of this translation unit that other files use (tools/tu_map.py unit 437,
// 0x710033fe10-0x710035962c). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "base/reflection/CClass.h"
#include "base/global/CStrId.h"
#include "base/math/Vector3.h"
#include "game/ActionInsertRequest.h"
#include "reflected/CAimComponent/CTunableAim.h"
#include "types.h"

struct UnkAimTurn_ovb0198g;
struct UnkAimCtrl_l3525a4;
struct UnkAim_7100343ca8;
struct UnkAimKeyListOwner;
struct UnkAimUpdate_l351830;
struct UnkDrainNotify_l7738c8;
struct UnkAimUpdate_b49;
struct UnkAimComponent_34f8dc;
struct UnkBeamVec_ovb0138;
struct UnkActor;
struct UnkSelf;
struct UnkSelf_710035131c;
void fn_7100359118(void* self);
void fn_7100350da0(UnkSelf_710035131c*);
extern CAimComponent::CTunableAim g_tunable_aim;
extern void* g_unk_71726b1688;  // The light manager.
extern void* g_unk_7101a23c58[];
extern void* g_unk_7101a23c80[];
void fn_7100352b14(void* body_field, UnkActor* owner, bool flag);
struct UnkAimFilter;
struct UnkAimTarget;
bool fn_7100354b34(UnkAimFilter* self, const UnkAimTarget* target);  // Whether the class filter accepts it.
base::UnkRefPtrMember fn_7100353be8(void* self);  // Returned in memory (x8): a counted reference.
void fn_710034f54c(void* object, u32 id, UnkBeamVec_ovb0138* dir);
bool fn_710034f8dc(UnkAimComponent_34f8dc* self);
base::reflection::ReflectedObject* fn_710034dd54(void* object);
u32 fn_710034f544(char* p0);
void* fn_710034df0c(char* self, const base::global::CStrId* id);
void fn_710034f8d8(void* obj);
bool fn_7100347540(UnkAimUpdate_b49* self);
void* fn_710035379c(void* owner);
void fn_710034ff84(UnkDrainNotify_l7738c8* self, s32 state);
void fn_710034a7b4(UnkAimUpdate_b49* self, f32 value);
void fn_71003448d4(UnkAimKeyListOwner* self, bool on, base::global::CStrId* key);
void fn_71003448ec(UnkAimKeyListOwner* self, bool on, base::global::CStrId* key);
f32 fn_71003460ec(UnkAimUpdate_b49* self, void* aim, u32 mode, f32 dt);
void fn_710034a170(UnkAimUpdate_l351830* self, f32 dt, bool lead);
void fn_7100343ca8(UnkAim_7100343ca8* self, bool request);
void fn_7100343eb4(UnkAim_7100343ca8* self);
bool fn_71003451c8(UnkAimCtrl_l3525a4* ctrl, base::math::Vector3* point);
f32 fn_7100345464(UnkAimCtrl_l3525a4* ctrl, bool flipped);
ActionInsertRequest fn_7100346c38(UnkAimUpdate_l351830* self, u32* kind, u32 keep, u32* angle);
void fn_7100347bd8(UnkAimTurn_ovb0198g* self, f32 angle, f32* out);
void fn_71003493d8(UnkAimTurn_ovb0198g* self, f32* out, f32 b);
extern char g_unk_7101a23ca8[];
// The average translation of each pose track, used as the shooting point's offset from the owner.
__attribute__((visibility("hidden"))) extern base::math::Vector3 g_unk_71726b1740;
__attribute__((visibility("hidden"))) extern base::math::Vector3 g_unk_71726b174c;
__attribute__((visibility("hidden"))) extern base::math::Vector3 g_unk_71726b1758;
__attribute__((visibility("hidden"))) extern base::math::Vector3 g_unk_71726b1764;
__attribute__((visibility("hidden"))) extern base::math::Vector3 g_unk_71726b1770;
__attribute__((visibility("hidden"))) extern base::math::Vector3 g_unk_71726b177c;
