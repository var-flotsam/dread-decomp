#pragma once

// CTunableAIManager: functions and globals of this translation unit that other files use (tools/tu_map.py unit 2540,
// 0x7100da7404-0x7100daf1cc). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/reflection/TypeConverter.h"
#include "types.h"
#include "base/reflection/TypeObject.h"

struct UnkSlotOwner_b0025;
struct UnkSwitchObject;
struct UnkWeakTarget;
struct UnkDoorKeyOwner_dae8a4;
struct UnkManager_71726af468;
struct UnkReflType;
struct UnkTUData;
struct UnkTUHeader;
struct UnkTunable;
struct UnkAIManager_da92b0;
struct UnkAITarget_da92b0;
struct UnkEmmyRegistry_b55;
struct UnkGrabVec_b58a3;
struct UnkTimedRef;
void fn_7100daeb50(UnkEmmyRegistry_b55* registry, u32 kind, const UnkGrabVec_b58a3* pos, const UnkGrabVec_b58a3* dir);
void fn_7100da684c();
void fn_7100da6ab8();
void fn_7100da6e50(void*) __attribute__((visibility("hidden")));  // Destroys an array.
void fn_7100da6f50(void*) __attribute__((visibility("hidden")));  // Destroys an array.
void fn_7100da9194(UnkTimedRef* self);
void fn_7100da9bd4(UnkAIManager_da92b0* self, UnkAITarget_da92b0* object);
void fn_7100dab9bc(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_7100dab9c8(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_7100dab9d4(void* dst, const void* src) __attribute__((visibility("hidden")));
void fn_7100dab9e0(void* dst, const void* src) __attribute__((visibility("hidden")));
extern char g_unk_71727bc3a8;
extern char g_unk_71727bc508;
extern char g_unk_71727bc550;
bool fn_7100da9254(UnkManager_71726af468* self);
void fn_7100da928c(UnkManager_71726af468* manager);
namespace CAIManager { enum class EAIGroup : s32; }
template <> UnkReflType base::reflection::TypeObject<CAIManager::EAIGroup, UnkReflType>::object asm("g_type_CAIManager_EAIGroup");
void fn_7100da929c(UnkManager_71726af468* self, f32 value);
namespace CAIManager { enum class EBumpMode : s32; }
template <> UnkReflType base::reflection::TypeObject<CAIManager::EBumpMode, UnkReflType>::object asm("g_type_CAIManager_EBumpMode");
extern UnkTUHeader g_unk_71727bc598 __attribute__((visibility("hidden")));
extern UnkTUData g_unk_71727bc5b0 __attribute__((visibility("hidden")));
extern UnkTunable g_tunable_ai_manager;  // The AI tunables (unit 2539's data).
void fn_7100daa92c(UnkManager_71726af468* self, base::global::CStrId name, u32 value);
void fn_7100daa638(UnkManager_71726af468* self, base::global::CStrId name, u32 value, const base::math::CVector3D& pos);
extern base::reflection::TypeConverter g_unk_71727bc3b0;
extern base::reflection::TypeConverter g_unk_71727bc3d0;
extern base::reflection::TypeConverter g_unk_71727bc510;
extern base::reflection::TypeConverter g_unk_71727bc530;
void fn_7100da6938(UnkReflType* self, const base::global::CStrId& name, void (*init)(), void* extra);
void fn_7100da6cc4(UnkReflType* self, const base::global::CStrId& name, void (*init)(), void* extra);
extern void* g_unk_7101aa9328[];
void fn_7100dae8a4(UnkDoorKeyOwner_dae8a4* self, bool add, base::global::CStrId* key);
bool fn_7100da9018(UnkTimedRef* self, UnkWeakTarget* target, f32 time);
f32 fn_7100da9260(UnkManager_71726af468* self);
void fn_7100da8f00(UnkSlotOwner_b0025* self, UnkSwitchObject* object);
UnkSwitchObject* fn_7100daaf3c(UnkManager_71726af468* self, const u64* key, bool flag);

// A colour of the debug text.
struct UnkDebugColor_l165f30 {
    f32 r;
    f32 g;
    f32 b;

    UnkDebugColor_l165f30(f32 red, f32 green, f32 blue) : r(red), g(green), b(blue) {}
};

// Shows the damage done to someone at `position`.
void fn_7100dab61c(UnkManager_71726af468* self, const base::math::CVector3D* position, f32 amount,
                   const UnkDebugColor_l165f30& color);
