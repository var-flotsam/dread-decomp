// GUI::CIngameMenu: the Samus menu composition, set up on first use, as a CSamusMenuComposition.
// Names and layouts are placeholders.
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "types.h"

using base::reflection::CClass;
using base::reflection::ReflectedObject;

struct UnkGuiDisplayObjectContainer;
struct UnkIngameSub_b0007;

struct UnkIngameMenu {
    u8 pad_0x0[0x2c0];
    UnkGuiDisplayObjectContainer* composition;
};

struct UnkStateOwner;
void fn_7100b2cc40(UnkStateOwner* self);

template <const CClass* (*Class)()>
static inline ReflectedObject* Cast(ReflectedObject* object) {
    if (!object)
        return nullptr;
    return fn_710009d50c(object->refl_GetDynamicClass(), Class()) ? object : nullptr;
}

static inline ReflectedObject* GetComposition(UnkIngameMenu* self) {
    if (!self->composition)
        fn_7100b2cc40(reinterpret_cast<UnkStateOwner*>(self));
    return reinterpret_cast<ReflectedObject*>(self->composition);
}

UnkIngameSub_b0007* fn_7100b30d00(UnkIngameMenu* self) {
    return reinterpret_cast<UnkIngameSub_b0007*>(
        Cast<fn_7100b65dc0>(GetComposition(self)));
}
