// CSpotLightComponent's unit: a reflected setter for a float of the light reached through the owner's
// +0x58 object (+0x138, +0x78; the value at +0x110), kept at 0.01 or more. Answers the empty status
// {0, 0, 2, 1} (CEmmyValveComponent_ReflInvoker_A5_b65.cpp).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/reflection/UnkReflTypedPtr.h"
#include "base/reflection/UnkReflValue.h"
#include "reflected/CSpotLightComponent.h"
#include "types.h"

using base::reflection::UnkReflTypedPtr;
using base::reflection::UnkReflValue;

static inline void* ArgPtr_A5_b66(UnkReflValue* arg) {
    if (arg->by_reference == 1 || arg->type->m_size > 8)
        return arg->data;
    return arg;
}

UnkReflValue fn_71008fa600(void*, char* obj, UnkReflValue* const* args) {
    auto* target = static_cast<CSpotLightComponent*>(reinterpret_cast<const UnkReflTypedPtr*>(obj)->ptr);
    f32 value = *static_cast<const f32*>(ArgPtr_A5_b66(&args[0][0]));
    char* a = reinterpret_cast<char*>(target->light);
    char* b = *reinterpret_cast<char**>(a + 0x138);
    char* light = *reinterpret_cast<char**>(b + 0x78);
    *reinterpret_cast<f32*>(light + 0x110) = value < 0.01f ? 0.01f : value;
    UnkReflValue r;
    r.data = nullptr;
    r.type = nullptr;
    r.alloc_flags = 2;
    r.by_reference = 1;
    return r;
}
