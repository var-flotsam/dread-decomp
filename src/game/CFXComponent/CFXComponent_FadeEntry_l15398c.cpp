// CFXComponent's unit: applies one fade entry (its item and its value) to the component.
// Inferred names, layouts and comments are unchecked unless marked.
#include "game/CFXComponent.h"
#include "types.h"

struct UnkFXComponent_ovb51;

struct UnkFXFadeEntry_l15398c {
    u8 pad_0x0[0x10];
    u64 field_0x10;
    f32 field_0x18;
};

void fn_710115398c(UnkFXComponent_ovb51* component, UnkFXFadeEntry_l15398c* entry) {
    fn_710115399c(component, &entry->field_0x10, entry->field_0x18);
}
