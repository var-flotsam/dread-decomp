// From unit 2654 of tools/tu_map.py (CFXPool::CDefinition): the definition's resource, when it is a
// base::res::CRes, as the base at +0x10.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "reflected/base/res/CRes.h"
#include "types.h"

struct UnkHolder_710104de9c {
    u8 pad_0x0[0x10];
    base::reflection::ReflectedObject* res;  // +0x10
};

struct UnkOwner_710104de9c {
    u8 pad_0x0[0x10];
    UnkHolder_710104de9c** holder;  // +0x10
};

char* fn_710104de9c(UnkOwner_710104de9c* self) {
    base::reflection::ReflectedObject* res = (*self->holder)->res;
    base::res::CRes* r = nullptr;
    if (res && fn_710009d50c(res->refl_GetDynamicClass(), fn_71000e8a5c()))
        r = reinterpret_cast<base::res::CRes*>(res);
    return reinterpret_cast<char*>(&r->asset_id.path);
}
