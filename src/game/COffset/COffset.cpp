// In the unit of COffset (CCharClassNailongAIComponent, CShootDCBones, CPattern): fn_7100615118 reads
// the float at +0x76c of `self` when `other`'s AI component (+0x240) is a CNailongAIComponent for
// which fn_7100622194 holds, else the float at +0x414.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CNailongAIComponent.h"
#include "types.h"

using base::reflection::ReflectedObject;

struct UnkNailongOther {
    u8 pad_0x0[0x240];
    ReflectedObject* ai;
};

struct UnkNailongOffsets {
    u8 pad_0x0[0x414];
    f32 field_0x414;
    u8 pad_0x418[0x76c - 0x418];
    f32 field_0x76c;
};

f32 fn_7100615118(UnkNailongOffsets* self, UnkNailongOther* other) {
    ReflectedObject* ai = other->ai;
    if (ai && fn_710009d50c(ai->refl_GetDynamicClass(), fn_710061f464()) && fn_7100622194(ai))
        return self->field_0x76c;
    return self->field_0x414;
}
