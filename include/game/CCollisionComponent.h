#pragma once

// CCollisionComponent: functions and globals of this translation unit that other files use (tools/tu_map.py unit 1319,
// 0x710085fc40-0x7100866e84). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/global/CRntVector.h"
#include "game/UnkCollisionRecord.h"
#include "base/reflection/CClass.h"
#include "types.h"

struct UnkCollisionContainer_l864374;
struct UnkCollisionRecord_l864374;
struct UnkCollisionNode_ovb0107;
struct UnkSonarBounds_la0fbd8;
struct WeakHandle;
struct UnkCollisionRecord;
struct UnkPowerBombCollider_ovb0127;
struct UnkPowerBombColliders_ovb0127;
struct UnkCollisionContainer_b42;
struct UnkCollisionFileReader;
struct UnkColliderNode;
struct UnkManager_7100863a8c;
struct UnkCollisionContainer;
struct UnkCollisionObject;
struct UnkPlayerMovementSource;
struct UnkStruct_7100861148;
void* fn_710086406c(UnkPlayerMovementSource*, const void*);
void fn_7100861148(UnkStruct_7100861148* self);
// Picks the record named after the owner's facing direction and resets and re-registers its object.
void fn_7100860c64(UnkCollisionContainer* self);
void fn_71008618cc(void* self);
void fn_71008656d8(void* object, u32 a, u32 b, void* arg);
extern void* g_unk_7101a79c50[];
void CCollisionComponent_SyncAnimationColliderTracks(UnkCollisionContainer* self);
void fn_71008659c4(UnkCollisionContainer*, u32, u32, void*);
void fn_7100863e04(UnkCollisionContainer* self, UnkCollisionObject* object);
base::global::CStrId* fn_7100864018(UnkCollisionContainer* self, void* object);
UnkColliderNode* fn_71008625a0(UnkManager_7100863a8c* self, void* owner, const base::global::CStrId* name);
void fn_7100860830(UnkCollisionFileReader* self, const char* path, base::global::CRntVector<UnkCollisionRecord>* out, bool a, void* b);
base::reflection::ReflectedObject*& fn_7100862088(base::global::CRntVector<base::reflection::ReflectedObject*>* self, u32 index);
void fn_7100861fc8(void* part, bool flag);
void fn_7100861710(UnkCollisionContainer_b42* self, bool force);
UnkPowerBombCollider_ovb0127* fn_710086420c(UnkPowerBombColliders_ovb0127*, u32);
extern base::reflection::CType g_unk_7172728bf0 __attribute__((visibility("hidden")));
UnkCollisionRecord* CCollisionComponent_FindRecordByObject(UnkCollisionContainer* self, const UnkCollisionObject* object);
// Collects the entries of `self` whose key matches into `out` (src/game/CCollisionComponent/fn_71008651c8.cpp
// lays both out).
struct UnkStruct_71008651c8;
struct UnkStruct_71008651c8_Entry;
using UnkOut_71008651c8 = base::global::CRntVector<UnkStruct_71008651c8_Entry*>;
void CCollisionComponent_CollectRecordsBySecondaryId(UnkStruct_71008651c8* self, void* const* key, UnkOut_71008651c8* out);
// The original's unit defines both, so the compiler knows they don't keep the flags' address; noescape says so here.
UnkCollisionObject* CCollisionComponent_AddFlagsToFirstObjectWithId(UnkCollisionContainer* self, const base::global::CStrId* id,
                                                                    const u32* __attribute__((noescape)) extra);
void fn_71008639a8(UnkCollisionContainer* self, const base::global::CStrId* id, const u32* __attribute__((noescape)) extra);
char* fn_7100861048(char* p0);
void fn_7100864cec(base::global::CRntVector<WeakHandle*>* self, u32 capacity);
UnkSonarBounds_la0fbd8 fn_71008653c0(void* object, s32 mask, u32 flags);
void fn_71008633e0(UnkCollisionContainer* self, UnkCollisionNode_ovb0107* node, u32 flags);
void fn_7100863730(void* collision, const base::global::CStrId* name, const u32* flags);
void fn_7100864374(UnkCollisionContainer_l864374* self, u32 mask, base::global::CRntVector<UnkCollisionRecord_l864374*>* out, bool all);
void fn_71008635a4(UnkCollisionContainer* collision, const base::global::CStrId* name, const u32* flags);
