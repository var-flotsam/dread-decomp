// CSamusMovement's unit (tools/tu_map.py, the name from reflection): a reflected function that reads a bool from
// the argument's stream (fn_710007cf30, "b") and, when the owner's (+0x30 of the movement at +8) component at
// +0x2a8 is a CSamusGunComponent, passes it to fn_710085b76c; it returns the int 1.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s7/UnkPropS7.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "base/reflection/UnkReflValue.h"
#include "game/CSamusGunComponent.h"
#include "types.h"

using base::reflection::CType;
using base::reflection::ReflectedObject;
using base::reflection::UnkReflTypedPtr;
using base::reflection::UnkReflValue;

struct UnkGunOwner_A6_b63 {
    u8 pad_0x0[0x2a8];
    ReflectedObject* gun;
};

struct UnkSamusMovement_A6_b63 {
    u8 pad_0x0[0x30];
    UnkGunOwner_A6_b63* owner;
};

static inline void* ArgPtr_A6s_b63(UnkReflValue* arg) {
    if (!arg->type)
        return nullptr;
    if (arg->by_reference == 1 || arg->type->m_size > 8)
        return arg->data;
    return arg;
}

UnkReflValue fn_71009f0fc4(char* obj, UnkReflValue* const* args) {
    auto* self = static_cast<UnkSamusMovement_A6_b63*>(reinterpret_cast<const UnkReflTypedPtr*>(obj)->ptr);
    void* stream = ArgPtr_A6s_b63(args[0]);
    u8 value = 0;
    s32 one;
    CRntFile_ReadFormat(static_cast<base::global::CRntFile*>(stream), "b", &value);
    u8 flag = value;
    if (ReflectedObject* gun = self->owner->gun) {
        if (fn_710009d50c(gun->refl_GetDynamicClass(), reinterpret_cast<const CType*>(fn_7100857564())))
            fn_710085b76c(gun, flag != 0);
    }
    one = 1;
    const CType* type = base::reflection::ValueType<s32>();
    UnkReflValue r;
    r.alloc_flags = 2;
    r.data = nullptr;
    r.type = nullptr;
    fn_71000a18d4(&r, type, &one, false);
    return r;
}
