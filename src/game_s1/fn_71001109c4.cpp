// Reflection setter (an invoker) of a pair of f32 at offset 0 of the object: copies the first
// argument's value in and returns an empty value. Like base::reflection::refl_SetFieldValue, for
// an 8-byte struct copied member by member. Called only through its function descriptor.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "base/reflection/UnkReflValue.h"
#include "game/CActorComponent.h"
#include "game/CCutsceneComponent.h"
#include "game/CSamusModelUpdaterComponent.h"
#include "game/CSmartObjectComponent.h"
#include "game/UnkTU1376.h"
#include "game/UnkTU2704.h"
#include "reflected/CCubeMapComponent.h"
#include "types.h"

using base::reflection::UnkReflValue;

struct UnkF32Pair_71001109c4 {
    f32 x;
    f32 y;
};

// Defined three times: fn_71001109c4 and its copies in two other units, whose pairs sit at 0xb0c and
// 0xa4 (an inline helper changes how the value is returned).
#define UNK_SET_F32_PAIR(name, at)                                                                          \
    UnkReflValue name(void*, char* obj, UnkReflValue* const* args) {                                        \
        char* target = static_cast<char*>(reinterpret_cast<base::reflection::UnkReflTypedPtr*>(obj)->ptr);  \
        UnkReflValue* arg = args[0];                                                                        \
        auto* field = reinterpret_cast<UnkF32Pair_71001109c4*>(target + at);                                \
        const UnkF32Pair_71001109c4* value = base::reflection::refl_ArgValue<UnkF32Pair_71001109c4>(arg); \
        field->x = value->x;                                                                                \
        field->y = value->y;                                                                                \
        return base::reflection::refl_EmptyValue();                                                        \
    }

UNK_SET_F32_PAIR(fn_71001109c4, 0)
UNK_SET_F32_PAIR(fn_71008a0118, 0xb0c)
UNK_SET_F32_PAIR(fn_7100eaa2b0, 0xa4)

struct UnkF32Sum_7100110a98 {
    u8 pad_0x0[0x20];
    f32 field_0x20;
    f32 field_0x24;
};

// A getter (an invoker) returning the sum of the floats at 0x24 and 0x20 as a reflected float
// (fn_7100110a98).
UnkReflValue fn_7100110a98(void*, char* obj) {
    auto* target = static_cast<UnkF32Sum_7100110a98*>(reinterpret_cast<base::reflection::UnkReflTypedPtr*>(obj)->ptr);
    f32 value = target->field_0x24 + target->field_0x20;
    const base::reflection::CType* type = base::reflection::ValueType<f32>();
    UnkReflValue r;
    r.alloc_flags = 2;
    r.data = nullptr;
    r.type = nullptr;
    fn_71000a18d4(&r, type, &value, false);
    return r;
}

// Invokers of the same shape in other units: a value built after the work, with its type's getter.
template <const base::reflection::CType* (*Getter)(), class T>
static inline UnkReflValue MakeValue(T value) {
    const base::reflection::CType* type = Getter();
    UnkReflValue r;
    r.alloc_flags = 2;
    r.data = nullptr;
    r.type = nullptr;
    fn_71000a18d4(&r, type, &value, false);
    return r;
}

static inline char* Target(char* obj) {
    return static_cast<char*>(reinterpret_cast<base::reflection::UnkReflTypedPtr*>(obj)->ptr);
}

// Clear a word of the object and return 1 as an int.
template <u32 Offset>
static inline UnkReflValue ClearWord(char* obj) {
    *reinterpret_cast<u32*>(Target(obj) + Offset) = 0;
    return MakeValue<base::reflection::ValueType<s32>, s32>(1);
}

UnkReflValue fn_7100f0f090(void*, char* obj) { return ClearWord<0x144>(obj); }
UnkReflValue fn_7100f0f1dc(void*, char* obj) { return ClearWord<0x148>(obj); }
UnkReflValue fn_7100f0f2dc(void*, char* obj) { return ClearWord<0xf0>(obj); }

// Step the same words up or down by one (and return 1 as an int).
template <u32 Offset, s32 Delta>
static inline UnkReflValue StepWord(char* obj) {
    *reinterpret_cast<s32*>(Target(obj) + Offset) += Delta;
    return MakeValue<base::reflection::ValueType<s32>, s32>(1);
}

UnkReflValue fn_7100f0efe0(void*, char* obj) { return StepWord<0x144, 1>(obj); }
UnkReflValue fn_7100f0f038(void*, char* obj) { return StepWord<0x144, -1>(obj); }
UnkReflValue fn_7100f0f12c(void*, char* obj) { return StepWord<0x148, 1>(obj); }
UnkReflValue fn_7100f0f184(void*, char* obj) { return StepWord<0x148, -1>(obj); }
UnkReflValue fn_7100f0f22c(void*, char* obj) { return StepWord<0xf0, 1>(obj); }
UnkReflValue fn_7100f0f284(void*, char* obj) { return StepWord<0xf0, -1>(obj); }

// A flag of the object, and one two pointers away.
UnkReflValue CAIComponent_InvokeGetter_m_bIgnoreAttack(void*, char* obj) {
    return MakeValue<base::reflection::ValueType<bool>, bool>(*reinterpret_cast<bool*>(Target(obj) + 0x178d));
}
struct UnkCubeMap_71001109c4 {
    u8 pad_0x0[0x10f];
    bool field_0x10f;
};
UnkReflValue CCubeMapComponent_InvokeGetter_bEnableCulling(void*, char* obj) {
    auto* cube_map = reinterpret_cast<UnkCubeMap_71001109c4*>(reinterpret_cast<CCubeMapComponent*>(Target(obj))->field_0x50);
    return MakeValue<base::reflection::ValueType<bool>, bool>(cube_map->field_0x10f);
}

// A flag fn_710020c4a8 reports for a sub-object of the object at +0x58.
bool fn_710020c4a8(void* self);

template <u32 Offset>
static inline UnkReflValue SubFlag(char* obj) {
    char* p = *reinterpret_cast<char**>(Target(obj) + 0x58);
    return MakeValue<base::reflection::ValueType<bool>, bool>(fn_710020c4a8(p + Offset));
}

UnkReflValue CDirLightComponent_InvokeGetter_bCastShadows(void*, char* obj) { return SubFlag<0x20>(obj); }
UnkReflValue COmniLightComponent_InvokeGetter_bCastShadows(void*, char* obj) { return SubFlag<0x28>(obj); }
UnkReflValue CSpotLightComponent_InvokeGetter_bCastShadows(void*, char* obj) { return SubFlag<0x20>(obj); }

// Calls on the object; the first returns a flag (always true) that this caller ignores.
bool fn_71006004d4(void* self);
bool fn_71008d5200(void* self);

UnkReflValue fn_71006020c0(void*, char* obj) {
    fn_71006004d4(Target(obj));
    return MakeValue<base::reflection::ValueType<s32>, s32>(1);
}
UnkReflValue fn_71008dcbb8(void*, char* obj) {
    fn_71008d5200(Target(obj));
    return MakeValue<base::reflection::ValueType<s32>, s32>(1);
}
// Registered by a hand-written source (src/game/CCutsceneComponent/fn_71007a2fb4.cpp), so declared as the
// base::reflection::FunctionInvoker it is stored as.
base::reflection::CTypedValue fn_71007adbe8(void* data, void* object, base::reflection::FunctionArguments* args) {
    return MakeValue<base::reflection::ValueType<bool>, bool>(fn_71007aa610(Target(static_cast<char*>(object))));
}
UnkReflValue fn_71008dcc08(void*, char* obj) { return MakeValue<base::reflection::ValueType<bool>, bool>(OpenDoorUnlessOpen(Target(obj))); }

UnkReflValue fn_7101132928(void*, char* obj) {
    fn_7101126af4(reinterpret_cast<CSpawnPointComponent*>(Target(obj)));
    return MakeValue<base::reflection::ValueType<s32>, s32>(1);
}
UnkReflValue fn_71011329bc(void*, char* obj) {
    return MakeValue<base::reflection::ValueType<bool>, bool>(fn_710112c3dc(reinterpret_cast<CSpawnPointComponent*>(Target(obj))));
}

// More of the same in other units.

UnkReflValue fn_710093b104(void*, char* obj) {
    fn_710093aad0(Target(obj));
    return MakeValue<base::reflection::ValueType<s32>, s32>(1);
}
UnkReflValue fn_7100a05828(void*, char* obj) {
    fn_7100a03118(Target(obj));
    return MakeValue<base::reflection::ValueType<s32>, s32>(1);
}
UnkReflValue fn_71011328d8(void*, char* obj) {
    fn_71011269c0(reinterpret_cast<CSpawnPointComponent*>(Target(obj)));
    return MakeValue<base::reflection::ValueType<s32>, s32>(1);
}
UnkReflValue CComponent_InvokeGetter_bEnabled(void*, char* obj) { return MakeValue<base::reflection::ValueType<bool>, bool>(fn_710024fbc8(Target(obj))); }

// Hand the first argument's value to a method of the object and return what it returns as an int,
// or 0 whatever the method returns (four units' copies, each calling its own method).
s32 CAnimationComponent_ScriptSendNamedActionToMainTrack(void* self, const void* value);
s32 fn_7100873bf8(void* self, const void* value);
s32 fn_7101173ddc(void* self, const void* value);
s32 fn_710117a018(void* self, const void* value);

template <class R, R (*Method)(void*, const void*)>
static inline s32 ReturningZero(void* self, const void* value) {
    Method(self, value);
    return 0;
}

// The value: none without a type, else held in place unless stored out of line or too big. A macro
// writes each invoker's body (an inline helper changes how the result is returned).
#define UNK_CALL_WITH_ARG(method)                                                                \
    char* target = Target(obj);                                                                  \
    UnkReflValue* arg = args[0];                                                                 \
    const void* value;                                                                           \
    if (!arg->type)                                                                              \
        value = nullptr;                                                                         \
    else if (arg->by_reference == 1 || arg->type->m_size > 8)                                    \
        value = arg->data;                                                                       \
    else                                                                                         \
        value = arg;                                                                             \
    return MakeValue<base::reflection::ValueType<s32>, s32>(method(target, value));

UnkReflValue fn_710117bba0(void*, char* obj, UnkReflValue* const* args) { UNK_CALL_WITH_ARG((ReturningZero<s32, CAnimationComponent_ScriptSendNamedActionToMainTrack>)) }
UnkReflValue fn_7100874214(void*, char* obj, UnkReflValue* const* args) { UNK_CALL_WITH_ARG((ReturningZero<s32, fn_7100873bf8>)) }
UnkReflValue fn_71011746a4(void*, char* obj, UnkReflValue* const* args) { UNK_CALL_WITH_ARG(fn_7101173ddc) }
UnkReflValue fn_710117bc1c(void*, char* obj, UnkReflValue* const* args) { UNK_CALL_WITH_ARG((ReturningZero<s32, fn_710117a018>)) }
