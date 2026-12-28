#pragma once

// CCameraComponent: functions and globals of this translation unit that other files use (tools/tu_map.py unit 2691,
// 0x71010df6c0-0x71010e7f8c). One declaration per function: include this instead of declaring one.
// Names and layouts are placeholders; the class is reflected/CCameraComponent.h.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/CClass.h"
#include "base/global/CStrId.h"
#include "game/CameraLists.h"
#include "types.h"

class CCameraComponent;
struct PropertyBag;
struct UnkArg1_71010e2278;
struct UnkArg2_71010e2278;
struct UnkBagPair;
struct UnkCamCtrl_ovb5;
struct UnkCamTarget2_ovb5;
struct UnkCamTarget_ovb5;
struct UnkCamViewBox_l0e54f4;
struct UnkCameraCtrl;
struct UnkPlayer;
struct UnkWeakTarget;
namespace base::math {
struct CVector3D;
}  // namespace base::math
UnkCameraCtrl* fn_71010e389c(CCameraComponent* holder, void* key);
void fn_71010e41e0(CCameraComponent* self, CCameraCtrl* entry, bool flag);
base::reflection::ReflectedObject* fn_71010e37f4(CCameraComponent* camera);
void fn_71010e4168(CCameraComponent* self, const base::global::CStrId* id, bool flag);
void fn_71010e4a80(CCameraComponent* self, base::global::CStrId* id);
void fn_71010e46cc(CCameraComponent* self, bool flag);
const base::reflection::CType* fn_71010df6c0();
void fn_71010e7a04(base::global::CRntSmallDictionary<base::global::CStrId, CCameraCtrl*>* list, u32 n);
extern char g_unk_7101cb1390[];
extern char g_unk_7101cb1510[];
extern char g_unk_7101cb1530[];
extern char g_unk_7172a045f0[] __attribute__((visibility("hidden")));
void fn_71010e560c(CCameraComponent* receiver, PropertyBag* bag, void* target, void* info, const UnkBagPair& a, const UnkBagPair& b);
void fn_71010e51e4(CCameraComponent* self);
void fn_71010e530c(CCameraComponent* self, char* p1);
char* fn_71010e217c(CCameraComponent* self);
void fn_71010e1b40(CCameraComponent* self);
void fn_71010e1b78(CCameraComponent* self);
void fn_71010e21f0(CCameraComponent* self);
void CCameraComponent_CreateSceneObjectAndControllers(CCameraComponent* self, UnkArg1_71010e2278* a1,
                                                      UnkArg2_71010e2278* a2, f32 x, f32 y, f32 z);
void CCameraComponent_RemoveAllQueuedCameras(CCameraComponent* self);
void fn_71010e380c(CCameraComponent* self, bool value);
u64 fn_71010e383c(CCameraComponent* self);
bool fn_71010e390c(CCameraComponent* self, const base::global::CStrId* id);
void fn_71010e3940(CCameraComponent* self);
void fn_71010e4798(CCameraComponent* self);
bool fn_71010e4998(CCameraComponent* self, void* value);
f32 CCameraComponent_GetTargetDepthDistance(CCameraComponent* self, UnkPlayer* target, const base::math::CVector3D* pos,
                                            f32 margin);
void fn_71010e4a78(CCameraComponent* self, const void* id, f32 value);
u64 fn_71010e4a98(CCameraComponent* self);
u64 fn_71010e4aa0(CCameraComponent* self);
void fn_71010e4aa8(CCameraComponent* self);
void fn_71010e4ab0(CCameraComponent* self);
void fn_71010e5344(CCameraComponent* self, char* p1);
const void* fn_71010e53ac(CCameraComponent* holder);
bool fn_71010e54f4(CCameraComponent* self, UnkCamViewBox_l0e54f4* box);
bool fn_71010e5cfc(CCameraComponent* self);
void fn_71010e5da4(CCameraComponent* self, UnkCamCtrl_ovb5* ctrl, bool flag, bool a, bool b);
void fn_71010e6038(CCameraComponent* self, UnkWeakTarget* other);
void fn_71010e6158(CCameraComponent* self, UnkWeakTarget* other);
void fn_71010e6278(CCameraComponent* self, UnkCamTarget2_ovb5* target, f32 a, f32 b, f32 time);
bool fn_71010e63ec(CCameraComponent* self, UnkCamTarget_ovb5* target, f32 a, f32, f32 dt);
void fn_71010e6470(CCameraComponent* self, UnkCamTarget_ovb5* target, bool both, f32 a, f32 b);
void fn_71010e64a4(CCameraComponent* self, const base::global::CRntString& name, bool flag);
bool fn_71010e6680(CCameraComponent* self, const base::math::CVector3D* position, const f32* facing, f32* ahead,
                   f32* behind, f32* width);
