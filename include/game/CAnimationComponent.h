#pragma once

// CAnimationComponent: functions and globals of this translation unit that other files use (tools/tu_map.py unit 2720,
// 0x7101174bd0-0x710117f300), and two of other units it calls: fn_71002d58e4 (unit 399) and
// SetKeyEntryInListSortedByValueDesc (unit 1135). One declaration per function: include this instead of
// declaring one.
// Names and layouts are placeholders.
//
// Names, layouts and comments in this file: (checked #1412)
#include "base/reflection/CClass.h"
#include "base/global/CStrId.h"
#include "base/global/CRntVector.h"
#include "base/UnkCountedDeferredSet.h"
#include "game/UnkId64.h"
#include "base/math/Matrix44.h"
#include "types.h"

struct UnkAnimResRef_b52;
struct UnkAnimComponent_ovb0009;
struct UnkAnimMaskHolder_b47a3;
struct UnkReturnAreaEntries_la064c4;
struct UnkCutsceneTimeline;
struct UnkStruct_71007142e8;
struct UnkAnimTags_ovb0010;
struct UnkFlags_7101176ea8;
struct AnimTimeRef;
struct ActionBlendTime;
struct UnkTrack;
struct UnkWeakTarget;
struct UnkActionSwitcherAnimation_b48;
struct UnkActorTarget;
struct UnkAnimActionSetsOwner;
struct UnkAnimFlagsHolder_b47a3;
struct UnkAnimationComponent;
struct UnkCls_710117af10;
struct UnkMtx44_b46a2;
struct UnkRequest_7101176ea8;
struct UnkShakernautCtrl_b53;
struct UnkShakernautId_b53;
struct UnkStateSet_1441;
struct UnkStruct_7101176ea8;
struct UnkStruct_710117af10;
struct UnkTakumakuComponent;
void fn_71011785a8(UnkShakernautCtrl_b53*, const UnkShakernautId_b53*, bool, bool);
void fn_7101178564(UnkShakernautCtrl_b53* self, const UnkShakernautId_b53* id, bool a, bool b);
bool fn_7101178e6c(UnkTakumakuComponent* component, u32 kind);
bool CAnimationComponent_IsPlayingActionNameContaining(UnkStruct_710117af10*, UnkCls_710117af10**, bool);
bool CAnimationComponent_SendActionRequestRecordToTrack(UnkStruct_7101176ea8* self, const UnkRequest_7101176ea8* req, u64 key);
void* fn_7101176e0c(UnkStruct_7101176ea8* self, u64 a, u64 b);
void fn_710117abfc(void* target, bool, void* a2, u64 key);
void fn_710117ad18(UnkActionSwitcherAnimation_b48* self, bool flag, f32 value);
void fn_7101176a88(UnkActorTarget* target, bool);
bool fn_7101178524(UnkAnimFlagsHolder_b47a3* self, u32 bit);
bool fn_7101179870(UnkStateSet_1441* self);
void fn_710117774c(UnkShakernautCtrl_b53* ctrl);
void fn_7101178010(void* target, u64 id, bool flag, f32 time);
bool fn_7101179878(UnkAnimActionSetsOwner* anim, void* entry, u32 a, u64 key, f32 frame, UnkMtx44_b46a2* out, u32 b);
// fn_7101179878 for the action `id` names, at `seconds` turned into frames on its clock; false when there is no
// such action.
bool fn_7101179de0(UnkAnimActionSetsOwner* self, void* id, u64 key, f32 seconds, UnkMtx44_b46a2* out, u32 b);
void fn_710117ab64(UnkAnimationComponent* self, bool, const void* arg);
void fn_710117b3e8(UnkWeakTarget* target, void* link);
void* fn_7101177d2c(UnkAnimationComponent* self, u64 key);
bool fn_7101179c3c(UnkAnimationComponent* self, u64 key);
UnkTrack* CAnimationComponent_FindTrackByNameHash(void* handle, u64 key);
// Hands the track the hash `key` names (null when there is none) to fn_710070d5dc.
void fn_7101177a70(void* handle, u64 key);
bool fn_71011782ec(UnkAnimationComponent* self, u64 key);
void* fn_7101176d34(UnkStruct_7101176ea8* self, void* arg);  // The action whose name hash `arg` is.
s32 fn_7101177da8(void* object, u64 hash);
bool fn_710117aaac(void* self, const base::reflection::CClass* track_class, f32 frames);
bool fn_7101177044(UnkStruct_7101176ea8* self, void* r, s32 idx, void* data, UnkFlags_7101176ea8 flags, const ActionBlendTime& time, const AnimTimeRef& start, UnkFlags_7101176ea8 c);
const base::global::CStrId* fn_7101177ae8(UnkAnimationComponent* self, u64 key);
f32 fn_710117808c(UnkAnimationComponent* self, u64 key);
void fn_710117b794(void* list, u32 capacity, u32 a, u32 step, base::IAllocator* allocator);
extern void* g_unk_7101cb46c0[];
extern char g_unk_7101cb4840[];
extern char g_unk_7101cb4860[];
extern void* g_unk_7101cb4880[];
void fn_710117662c(UnkActorTarget* target, u32 key, u32 value, bool c, bool d, f32 e);
void fn_71011787dc(UnkAnimTags_ovb0010* self, bool flag);
void fn_7101178e08(UnkActorTarget* target, u32 value, bool apply, bool flag, f32 time);
bool fn_7101176e78(UnkStruct_7101176ea8* self, void* key, void** out);
void fn_710117eb1c(base::UnkCountedDeferredSet<void>* self, void* value);
void fn_710117ecb0(base::UnkCountedDeferredWalk<void>* walk);
void fn_7101179d08(UnkAnimationComponent* self, UnkStruct_71007142e8* motion, const void* key);

struct UnkAnimationComponent;
UnkId64 fn_7101177be0(UnkAnimationComponent* self, u64 key);

struct UnkParent_71002d58e4;
void fn_71002d58e4(UnkParent_71002d58e4* self, const float* dt);
struct UnkOwner_710070f098;
void SetKeyEntryInListSortedByValueDesc(UnkOwner_710070f098* self, u32 key, u32 value);
bool fn_7101179e68(void* anim, UnkCutsceneTimeline* timeline, u64 key, base::math::Matrix44* out, u32 b);
bool fn_7101176ce8(UnkStruct_7101176ea8* self, UnkReturnAreaEntries_la064c4* out, void* key);
void fn_710117ab48(UnkAnimationComponent* self, bool flag);
bool fn_7101179808(UnkAnimationComponent* self);
bool fn_7101179cbc(UnkAnimMaskHolder_b47a3* self, const u32* bits);
bool fn_7101178394(UnkAnimComponent_ovb0009* self, u64 key, void* id, const u32* flags);
bool fn_7101177258(UnkAnimationComponent* self, void* id, u64 variant, u64 key, const u32& flags, const ActionBlendTime& time, const AnimTimeRef& start, const u32& c);
void fn_710117c2e4(base::global::CRntVector<UnkAnimResRef_b52>* self, u32 capacity);
