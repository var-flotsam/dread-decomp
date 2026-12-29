// Reflected invokers of the CAnimationNavMeshItemComponent (unit 1473, fn_71009b84d0) and CLogicPathNavMeshItemComponent
// (unit 1480, fn_71009bd120) units: take a source descriptor (by pointer) and an argument, look the owner's source up by
// the descriptor's id (fn_71009c0e24) and, when it is the unit's stage class (CAnimationNavMeshItemStage /
// CLogicPathNavMeshItemStage), pass it the argument (fn_71009c5ab8, as fn_71009c28b8 in
// src/game/CNavMeshItemComponent/fn_71009c2d74.cpp).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "base/reflection/UnkReflValue.h"
#include "game/CNavMeshItemComponent.h"
#include "game/CNavMeshItemStage.h"
#include "types.h"

using base::reflection::refl_ArgValue;
using base::reflection::refl_EmptyValue;
using base::reflection::ReflectedObject;
using base::reflection::UnkReflValue;

struct UnkSource;
struct UnkSourceArg;

struct UnkStageDesc_A4_b75 {
    u8 pad_0x0[0x30];
    u64 id;
};

template <const base::reflection::CClass* (*GetClass)()>
static inline UnkReflValue InvokeStage(char* obj, UnkReflValue* const* values) {
    UnkReflValue* args = *values;
    void* owner = reinterpret_cast<base::reflection::UnkReflTypedPtr*>(obj)->ptr;
    UnkStageDesc_A4_b75* const* desc =
        args[0].type ? refl_ArgValue<UnkStageDesc_A4_b75*>(&args[0]) : nullptr;
    UnkSourceArg* arg = args[1].type ? const_cast<UnkSourceArg*>(refl_ArgValue<UnkSourceArg>(&args[1])) : nullptr;
    if (ReflectedObject* src = fn_71009c0e24(owner, (*desc)->id)) {
        if (fn_710009d50c(src->refl_GetDynamicClass(), GetClass()))
            CNavMeshItemStage_AppendIdEntry(reinterpret_cast<UnkSource*>(src), arg);
    }
    return refl_EmptyValue();
}

UnkReflValue CAnimationNavMeshItemComponent_InvokeAddStageColliderWithOffSet(void*, char* obj, UnkReflValue* const* values) {
    return InvokeStage<fn_71009b8664>(obj, values);
}

UnkReflValue CLogicPathNavMeshItemComponent_InvokeAddStageColliderWithOffSet(void*, char* obj, UnkReflValue* const* values) {
    return InvokeStage<fn_71009bd2b4>(obj, values);
}
