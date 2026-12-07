// GUI::CIngameMenu: the Samus menu composition, created on first use, as a CSamusMenuComposition.
// Names and layouts are placeholders.
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "types.h"

using base::reflection::ReflectedObject;

struct UnkIngameMenu_b30d00 {
    u8 pad_0x0[0x2c0];
    ReflectedObject* field_0x2c0;
};

void fn_7100b2cc40(UnkIngameMenu_b30d00* self);

static inline ReflectedObject* CastToSamusMenu(ReflectedObject* object) {
    if (!object)
        return nullptr;
    return fn_710009d50c(object->refl_GetDynamicClass(), fn_7100b65dc0()) ? object : nullptr;
}

ReflectedObject* fn_7100b30d00(UnkIngameMenu_b30d00* self) {
    if (self->field_0x2c0)
        return CastToSamusMenu(self->field_0x2c0);
    fn_7100b2cc40(self);
    return CastToSamusMenu(self->field_0x2c0);
}
