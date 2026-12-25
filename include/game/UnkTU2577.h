#pragma once

// UnkTU2577: functions and globals of this translation unit that other files use (tools/tu_map.py unit 2577,
// 0x7100edf654-0x7100ef3494). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "UnkLeftoverReg.h"
#include "base/global/CStrId.h"
#include "base/global/CRntVector.h"
#include "base/reflection/CClass.h"
#include "base/math/CVector.h"
#include "types.h"

struct UnkObjB_b189;
struct UnkObjMgrB_b189;
struct UnkRecB_b189;
struct UnkSubAreaEntry_lee2aa0;
struct UnkSubAreaMgr_lee2aa0;
struct UnkNamedIds;
struct UnkPoppedRequest;
struct UnkNamedObjectPtr_b190;
struct UnkMask;
struct UnkSubArea;
struct UnkTunable;
struct CSubAreaManager;
struct UnkIdSet;
struct UnkSubAreaChange_b190;
// The two settings steps take an empty value first: their callers leave x0 as it is.
struct UnkSubAreaTag : UnkLeftoverReg {};
// Hands the sub-area's settings for the slots set in `mask` to the environment manager.
void SubArea_ApplyEnvironmentSettings(UnkSubAreaTag, UnkSubArea* area, bool a, bool b, const UnkMask& mask);
// Hands the sub-area's camera settings to the main camera's controller.
void SubArea_ApplyCameraSettings(UnkSubAreaTag, UnkSubArea* area, bool flag);
void fn_7100eeaa48(CSubAreaManager* self, const base::global::CStrId& prev_a, const base::global::CStrId& prev_b,
                   const base::global::CStrId& cur_a, const base::global::CStrId& cur_b, bool flag);
void fn_7100ee6ae4(CSubAreaManager* self);          // takes the player as the follow actor
void fn_7100ee4d34(CSubAreaManager* self, f32 dt);  // steps the sub-area change by its state
void fn_7100eeaed0(CSubAreaManager* self);          // enters the current sub-area
void CSubAreaManager_Reset(CSubAreaManager* self);
void fn_7100ee1548(void* self);  // An array's destructor (its callers register it).
void fn_7100ee8044(CSubAreaManager* self, void* prev, void* cur, UnkIdSet* set);
bool fn_7100eef674(void*);
bool fn_7100eea7b0(void* manager);
void fn_7100ef1608(void* set, const UnkSubAreaChange_b190* change);
extern UnkTunable g_tunable_sub_area_manager;
// The sub-area manager's constructor (0xae8 bytes; the singleton is created on first use).
void fn_7100ee1f34(void* self);
void fn_7100eea3fc(void* manager, const base::global::CStrId* id, bool a, bool b);
void fn_7100eea334(void* manager, const base::global::CStrId* id, bool a, bool b);
void fn_7100eee1f8(void* manager, base::global::CStrId* subArea, const base::global::CStrId* setup, bool a, bool b);
void fn_7100eed3a4(void* manager, const base::global::CStrId* id, UnkMask mask, bool flag);
// Enters a sub-area; for the current one without the flag, the sub-area that holds the camera boundary.
void fn_7100eed550(void* manager, UnkSubArea* area, UnkMask mask, bool a, bool b);
void fn_7100eee61c(void* manager, base::global::CStrId* a, base::global::CStrId* b, bool flag, bool other);
void fn_7100eeeda4(void* manager, const base::global::CStrId* setup, bool enable, const u32* mask);
extern base::global::StrIdBase g_unk_71729daa38[/* 9; unsized: x86-64 would assume 16-byte alignment */];
UnkNamedObjectPtr_b190* fn_7100eee97c(base::global::CRntVector<UnkNamedObjectPtr_b190>* v, u32 index);
void fn_7100ee4550(CSubAreaManager* self, const UnkPoppedRequest* request, bool a, bool b);
void fn_7100ee4704(CSubAreaManager* self, const UnkPoppedRequest* request, bool a, bool b);
void fn_7100ef1e1c(UnkNamedIds* self);
const base::reflection::CType* fn_7100ef0e00();
void fn_7100ee62bc(CSubAreaManager* self, UnkSubArea* area);
// Defined in this unit and called from other units' files (placeholder name).
void fn_7100ee6884(CSubAreaManager* self);
void fn_7100eed85c(void* self, void* key, bool a, bool b);
bool fn_7100eef684(char* p0);
void fn_7100ee5dcc(CSubAreaManager* self);
void fn_7100eeb87c(CSubAreaManager* self, const base::global::CStrId* key, base::global::CRntVector<base::global::CStrId>* out);
extern base::global::StrIdBase g_unk_71729da9f0[9];
UnkRecB_b189* fn_7100ee2d84(UnkObjMgrB_b189* manager, const base::global::CStrId* id);
UnkSubAreaEntry_lee2aa0* fn_7100ee2aa0(UnkSubAreaMgr_lee2aa0* self, const base::global::CStrId* id);
bool fn_7100ee2bd8(UnkObjMgrB_b189* self, base::global::CRntVector<UnkRecB_b189*>* out, const base::math::CVector2D* pos, u32 mask, UnkObjB_b189* skip);
