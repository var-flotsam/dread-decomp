// Getters building a value of kind 2 (fn_71000a18d4 fills in the rest from the type the value is
// described by): words of the translation unit's globals, a zero, flags of an object and a vector.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkAngleSource.h"
#include "base/UnkFlagSource.h"
#include "base/UnkStateObject.h"
#include "base/UnkVector3.h"
#include "base/UnkVectorSource.h"
#include "base/animation/CBlendSpaceResource.h"
#include "base/reflection.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/ReflectedAttributes.h"  // the type getters (refl_GetType<T>)
#include "base/reflection/UnkReflTypeGlobals.h"
#include "base/reflection/UnkReflValue.h"
#include "game/CBossAIComponent.h"
#include "game/CReserveTankInfo.h"
#include "game/UnkArgument.h"
#include "game/UnkDefIterValue.h"
#include "game/UnkTU0.h"
#include "game/UnkTU1633.h"
#include "game/UnkTU2200.h"
#include "game/UnkTU2577.h"
#include "game/UnkTU437.h"
#include "types.h"
#include "game/sound/CMusicManager.h"

using base::reflection::CType;
using base::reflection::UnkReflValue;

static inline UnkReflValue MakeValue(const CType* type, const void* value) {
    UnkReflValue result;
    result.data = nullptr;
    result.type = nullptr;
    result.alloc_flags = 2;
    fn_71000a18d4(&result, type, value, 0);
    return result;
}

// fn_7100014768 (int), fn_7100005178 (unsigned), fn_710000abbc (float), fn_710000d228 (bool) and
// fn_71000246e4 (CVector3D) are the type getters ReflectedAttributes.h declares.

UnkReflValue fn_7100ad4b54() {
    u32 value = g_unk_7172756b90;
    return MakeValue(base::reflection::ValueType<s32>(), &value);
}
UnkReflValue fn_7100ad4ba0() {
    u32 value = g_unk_7172756cbc;
    return MakeValue(base::reflection::ValueType<u32>(), &value);
}
UnkReflValue fn_7100ad4bec() {
    u64 value = g_unk_7172756b98;
    return MakeValue(fn_7100010e58(), &value);
}
UnkReflValue fn_7100ad4c38() {
    u32 value = g_unk_7172756ba0;  // a float's bits, copied as a word
    return MakeValue(base::reflection::ValueType<f32>(), &value);
}

UnkReflValue CText_InvokeGetter_Text() {
    u32 value = 0;
    return MakeValue(base::reflection::ValueType<s32>(), &value);
}

UnkReflValue CCharClassTweakActionBaseTrack_InvokeGetter_bMaintainFrameUsePercentage(void* unused, UnkArgument<UnkStateObject>* argument) {
    bool value = argument->field_0x8->field_0x24 == 2;
    return MakeValue(base::reflection::ValueType<bool>(), &value);
}

// Flags of the argument's object (at 0xd63d6b, 0xd641c4 and 0xd641c5).
template <u32 Offset>
static inline UnkReflValue GetFlag(UnkArgument<bool>* argument) {
    bool value = argument->field_0x8[Offset];
    return MakeValue(base::reflection::ValueType<bool>(), &value);
}

UnkReflValue fn_7100eaa1c4(void* unused, UnkArgument<bool>* argument) { return GetFlag<0xd63d6b>(argument); }
UnkReflValue fn_7100eaa53c(void* unused, UnkArgument<bool>* argument) { return GetFlag<0xd641c4>(argument); }
UnkReflValue fn_7100eaa5f8(void* unused, UnkArgument<bool>* argument) { return GetFlag<0xd641c5>(argument); }

UnkReflValue CShape_InvokeGetter_vPos(void* unused, UnkArgument<UnkVectorSource>* argument) {
    UnkVector3 value = argument->field_0x8->vf_0x68();
    return MakeValue(base::reflection::ValueType<base::math::CVector3D>(), &value);
}

static inline UnkReflValue GetVirtualFlag(UnkArgument<UnkFlagSource>* argument) {
    bool value = argument->field_0x8->vf_0x58();
    return MakeValue(base::reflection::ValueType<bool>(), &value);
}

UnkReflValue CAABoxShape2D_InvokeGetter_bOutwardsNormal(void* unused, UnkArgument<UnkFlagSource>* argument) { return GetVirtualFlag(argument); }
UnkReflValue CCapsuleShape2D_InvokeGetter_bOutwardsNormal(void* unused, UnkArgument<UnkFlagSource>* argument) { return GetVirtualFlag(argument); }
UnkReflValue CCircleShape2D_InvokeGetter_bOutwardsNormal(void* unused, UnkArgument<UnkFlagSource>* argument) { return GetVirtualFlag(argument); }
UnkReflValue COBoxShape2D_InvokeGetter_bOutwardsNormal(void* unused, UnkArgument<UnkFlagSource>* argument) { return GetVirtualFlag(argument); }

// The same getters in the CBaseLightComponent unit (unit 1389 of tools/tu_map.py), calling other virtual
// slots: the slot is read off the object's vtable.
template <class R, u32 Slot>
static inline R CallSlot(void* object) {
    return (*reinterpret_cast<R (***)(void*)>(object))[Slot / 8](object);
}

template <u32 Slot>
static inline UnkReflValue GetVirtualFlagAt(UnkArgument<UnkFlagSource>* argument) {
    bool value = CallSlot<bool, Slot>(argument->field_0x8);
    return MakeValue(base::reflection::ValueType<bool>(), &value);
}

UnkReflValue CBaseLightComponent_InvokeGetter_vLightPos(void* unused, UnkArgument<UnkVectorSource>* argument) {
    UnkVector3 value = CallSlot<UnkVector3, 0x170>(argument->field_0x8);
    return MakeValue(base::reflection::ValueType<base::math::CVector3D>(), &value);
}
UnkReflValue CBaseLightComponent_InvokeGetter_bVertexLight(void* unused, UnkArgument<UnkFlagSource>* argument) { return GetVirtualFlagAt<0x1f0>(argument); }
UnkReflValue CBaseLightComponent_InvokeGetter_bSubstractive(void* unused, UnkArgument<UnkFlagSource>* argument) { return GetVirtualFlagAt<0x220>(argument); }
UnkReflValue CBaseLightComponent_InvokeGetter_bUseFaceCull(void* unused, UnkArgument<UnkFlagSource>* argument) { return GetVirtualFlagAt<0x230>(argument); }
UnkReflValue CBaseLightComponent_InvokeGetter_bUseSpecular(void* unused, UnkArgument<UnkFlagSource>* argument) { return GetVirtualFlagAt<0x240>(argument); }

// Values of kind 2 referring (flag 1) to a cutscene definition held by an iterator value: in place
// at 0x8, or through the pointer there when the state (after the Size-byte value) is 2. The class
// getter is called first, so the class (whose reflected data is at the descriptor) is set up.

template <u32 Size, const base::reflection::CClass* (*GetClass)(), const CType* Descriptor>
static inline UnkReflValue GetDef(UnkArgument<UnkDefIterValue<Size>>* argument) {
    void* def = argument->field_0x8->Get();
    GetClass();
    UnkReflValue result;
    result.data = nullptr;
    result.type = nullptr;
    result.alloc_flags = 2;
    fn_71000a18d4(&result, Descriptor, def, 1);
    return result;
}

UnkReflValue fn_7100c8e85c(void* unused, UnkArgument<UnkDefIterValue<0xa0>>* argument) {
    return GetDef<0xa0, fn_7100c828a4, &g_unk_7172794c08>(argument);
}
UnkReflValue fn_7100c8e9c4(void* unused, UnkArgument<UnkDefIterValue<0xa0>>* argument) {
    return GetDef<0xa0, fn_7100c828a4, &g_unk_7172794c08>(argument);
}
UnkReflValue fn_7100c9022c(void* unused, UnkArgument<UnkDefIterValue<0x18>>* argument) {
    return GetDef<0x18, fn_7100c84768, &g_unk_7172794d40>(argument);
}
UnkReflValue fn_7100c90448(void* unused, UnkArgument<UnkDefIterValue<0x18>>* argument) {
    return GetDef<0x18, fn_7100c84768, &g_unk_7172794d40>(argument);
}
UnkReflValue fn_7100c91b80(void* unused, UnkArgument<UnkDefIterValue<0x40>>* argument) {
    return GetDef<0x40, fn_7100c85d3c, &g_unk_7172794e78>(argument);
}
UnkReflValue fn_7100c91e70(void* unused, UnkArgument<UnkDefIterValue<0x40>>* argument) {
    return GetDef<0x40, fn_7100c85d3c, &g_unk_7172794e78>(argument);
}

// Values of kind 2 holding a manager singleton, created on first use (allocated with flags 0x3f or
// 3, and constructed in place).
struct UnkManager;
struct UnkMgr_0xf18;

template <class T, T** Instance, u64 Size, void (*Construct)(void*), const CType* (*GetType)(), u32 Flags = 0x3f>
static inline UnkReflValue GetSingleton() {
    void* instance = *Instance;
    if (!instance) {
        instance = AllocateObject(Size, Flags);
        Construct(instance);
        *Instance = static_cast<T*>(instance);
    }
    void* value = instance;
    return MakeValue(GetType(), &value);
}

UnkReflValue fn_7100adaa30() { return GetSingleton<UnkManager, &g_unk_7101d47360, 0xae8, fn_7100ee1f34, fn_7100ad61f8>(); }
UnkReflValue fn_7100adaaa4() { return GetSingleton<void, &g_unk_7101d47368, 0x4c8, fn_7100d8ced8, fn_7100ad62d4>(); }
UnkReflValue fn_7100adabb8() { return GetSingleton<void, &g_unk_71726b1688, 0x198, fn_7100359118, fn_7100ad6568, 3>(); }
UnkReflValue fn_7100adac2c() { return GetSingleton<UnkMgr_0xf18, &g_unk_71726bc560, 0xf18, fn_7100fd3804, fn_7100ad6644>(); }

UnkReflValue COBoxShape2D_InvokeGetter_fDegrees(void* unused, UnkArgument<UnkAngleSource>* argument) {
    UnkAngleSource* source = argument->field_0x8;
    f32 value = (source->field_0xcc + source->field_0xc8) * 180.0f / 3.141592653589793;
    return MakeValue(base::reflection::ValueType<f32>(), &value);
}

// The same getters in the CEmmyAIComponent unit (unit 811 of tools/tu_map.py): flags, and floats
// copied as words, of the argument's object.
template <u32 Offset>
static inline UnkReflValue GetFloatWord(UnkArgument<bool>* argument) {
    u32 value = *reinterpret_cast<u32*>(argument->field_0x8 + Offset);
    return MakeValue(base::reflection::ValueType<f32>(), &value);
}

UnkReflValue CEmmyAIComponent_InvokeGetter_bPerceptionFeedbackEnabled(void* unused, UnkArgument<bool>* argument) { return GetFlag<0x14779>(argument); }
UnkReflValue CEmmyAIComponent_InvokeGetter_bShowBehaviorDebug(void* unused, UnkArgument<bool>* argument) { return GetFlag<0x14778>(argument); }
UnkReflValue CEmmyAIComponent_InvokeGetter_bPlayerNoiseEnabled(void* unused, UnkArgument<bool>* argument) { return GetFlag<0x14c20>(argument); }
UnkReflValue CEmmyAIComponent_InvokeGetter_bTargetDetectionEnabled(void* unused, UnkArgument<bool>* argument) { return GetFlag<0x14c14>(argument); }
UnkReflValue CEmmyAIComponent_InvokeGetter_bTargetInsideEmmyZone(void* unused, UnkArgument<bool>* argument) { return GetFlag<0x14c35>(argument); }
UnkReflValue CEmmyAIComponent_InvokeGetter_fPhaseDisplacementFactor(void* unused, UnkArgument<bool>* argument) { return GetFloatWord<0x14c08>(argument); }
UnkReflValue CEmmyAIComponent_InvokeGetter_fGrabQTEFailTime(void* unused, UnkArgument<bool>* argument) { return GetFloatWord<0x14c1c>(argument); }
UnkReflValue CEmmyAIComponent_InvokeGetter_fPatrolSearchMaxTime(void* unused, UnkArgument<bool>* argument) { return GetFloatWord<0x14c10>(argument); }
UnkReflValue CEmmyAIComponent_InvokeGetter_fGrabZoomOffset(void* unused, UnkArgument<bool>* argument) { return GetFloatWord<0x14c2c>(argument); }
UnkReflValue CEmmyAIComponent_InvokeGetter_fGrabZoomTime(void* unused, UnkArgument<bool>* argument) { return GetFloatWord<0x14c30>(argument); }

// Floats two pointers away from the argument's object (copied as words), in the units at
// 0x71007a.. and 0x71008e.. / 0x71008f...
template <u32 First, u32 Second, u32 Offset>
static inline UnkReflValue GetChainedFloatWord(UnkArgument<bool>* argument) {
    u8* p = *reinterpret_cast<u8**>(argument->field_0x8 + First);
    p = *reinterpret_cast<u8**>(p + Second);
    u32 value = *reinterpret_cast<u32*>(p + Offset);
    return MakeValue(base::reflection::ValueType<f32>(), &value);
}

UnkReflValue CCubeMapComponent_InvokeGetter_fAttMin(void* unused, UnkArgument<bool>* argument) { return GetChainedFloatWord<0x50, 0x128, 0x78>(argument); }
UnkReflValue CCubeMapComponent_InvokeGetter_fAttMax(void* unused, UnkArgument<bool>* argument) { return GetChainedFloatWord<0x50, 0x128, 0x74>(argument); }
UnkReflValue CCubeMapComponent_InvokeGetter_fIntensity(void* unused, UnkArgument<bool>* argument) { return GetChainedFloatWord<0x50, 0x128, 0x7c>(argument); }
UnkReflValue CDirLightComponent_InvokeGetter_fAnimFrame(void* unused, UnkArgument<bool>* argument) { return GetChainedFloatWord<0x58, 0x138, 0x88>(argument); }
UnkReflValue CSpotLightComponent_InvokeGetter_fAnimFrame(void* unused, UnkArgument<bool>* argument) { return GetChainedFloatWord<0x58, 0x138, 0x88>(argument); }

// Getters that call something on the argument's object and give 1 as an int: a virtual slot of it
// (fn_7100a05720, fn_7100a05778, fn_7100a057d0), or fn_7100f10bf4 on a part of it (fn_7100f0f32c,
// fn_7100f0f380, fn_7100f0f3d4).
template <u32 Slot>
static inline UnkReflValue CallSlotGetOne(UnkArgument<UnkFlagSource>* argument) {
    CallSlot<void, Slot>(argument->field_0x8);
    s32 value = 1;
    return MakeValue(base::reflection::ValueType<s32>(), &value);
}

template <u32 Offset>
static inline UnkReflValue CallPartGetOne(UnkArgument<bool>* argument) {
    fn_7100f10bf4(argument->field_0x8 + Offset);
    s32 value = 1;
    return MakeValue(base::reflection::ValueType<s32>(), &value);
}

UnkReflValue fn_7100a05720(void* unused, UnkArgument<UnkFlagSource>* argument) { return CallSlotGetOne<0x1a8>(argument); }
UnkReflValue fn_7100a05778(void* unused, UnkArgument<UnkFlagSource>* argument) { return CallSlotGetOne<0x1b0>(argument); }
UnkReflValue fn_7100a057d0(void* unused, UnkArgument<UnkFlagSource>* argument) { return CallSlotGetOne<0x1b8>(argument); }
UnkReflValue fn_7100f0f32c(void* unused, UnkArgument<bool>* argument) { return CallPartGetOne<0x150>(argument); }
UnkReflValue fn_7100f0f380(void* unused, UnkArgument<bool>* argument) { return CallPartGetOne<0x180>(argument); }
UnkReflValue fn_7100f0f3d4(void* unused, UnkArgument<bool>* argument) { return CallPartGetOne<0x1b8>(argument); }

// Whether the argument's object has a non-zero word at +0x710 (fn_71010dced0).
struct UnkCountObject {
    u8 unk_0x0[0x710];
    s32 field_0x710;
};

UnkReflValue CPlayerMovement_InvokeGetter_m_bForcedAnalogInput(void* unused, UnkArgument<UnkCountObject>* argument) {
    bool value = argument->field_0x8->field_0x710 != 0;
    return MakeValue(base::reflection::ValueType<bool>(), &value);
}
