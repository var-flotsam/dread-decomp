// Unit 259 (graphics): when the "OCC_DRAW" parameter is above one half, draws the queued objects once
// with the occlusion state (stencil push, depth compare, one uniform), then restores the pass state.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/CVector4D.h"
#include "game/UnkBlendStack.h"
#include "game/UnkGfx_71001cea20.h"
#include "game/UnkRenderTargetA1.h"
#include "game/UnkTU177.h"
#include "game/UnkTU194.h"
#include "game/UnkTU204.h"
#include "game/UnkTU230.h"
#include "game/UnkTU259.h"
#include "game/UnkTU58.h"
#include "types.h"

#include "game/UnkTU180.h"

extern UnkRegistry_710014c790* g_unk_710b372d68;

// Uploads the colour uniform of the occlusion program.
static inline void SetOcclusionColor(UnkGfx_71001cea20* self, const base::math::UnkVector4D& color) {
    u64 location;
    if (fn_71001aa0b4(self->program, 1, fn_7100167cc0(0), &location)) {
        base::math::UnkVector4D value(color);
        fn_710015e1f0(self->uniforms, 1, location, 4, &value.x);
    }
}

void fn_71001ced1c(UnkRenderTargetA1* target) {
    UnkGfx_71001cea20* self = reinterpret_cast<UnkGfx_71001cea20*>(target);
    if (g_unk_716e554910 == g_unk_7101d58e48)
        return;
    if (self->object_count == 0)
        return;
    base::math::UnkVector4D param;
    UnkVectorMap_71001cea20* table = reinterpret_cast<UnkVectorMap_71001cea20*>(&self->values);
    UnkVectorElement_71001cea20* entry = table->Find(StringCrc64("OCC_DRAW", 8));
    if (!entry)
        return;
    fn_710007b518(&param, &entry->value);
    if (!(param.w > 0.5f))
        return;
    self->field_0x317a998 = 1;
    self->field_0x317acc0 = 0;
    g_unk_716e554938 = 0;
    fn_71001cafa0(reinterpret_cast<UnkGraphicsSystem*>(self), false, false, 0);
    fn_71001cc608(reinterpret_cast<UnkGraphicsSystem_l1cc608*>(self), fn_7100169be4(g_unk_710b372d68, g_unk_716e595bf8));
    fn_710015aa80(0);
    fn_710015ab00(3);
    fn_710015a7d0(0);
    self->field_0x318366a = 0;
    self->field_0x317af7c = 0;
    fn_710015a3e0(0);
    self->field_0x318366d = 0;
    UnkBlendState request;
    request.enable = true;
    request.field_0x19 = 0;
    request.field_0x10 = 7;
    request.field_0x14 = 4;
    request.field_0x0 = 0;
    request.field_0x4 = 0;
    request.field_0x8 = 0;
    request.mode = 3;
    PushStencilStateAndApply(reinterpret_cast<UnkFlags_b0237*>(&request));
    fn_710015a860(1);
    fn_710015aa20(0);
    fn_710015a0e0(1);
    fn_710015a260(1);
    SetDepthCompareFunc(6);
    SetOcclusionColor(self, param);
    u32 remaining = self->object_count;
    UnkCallbackObject_71001cea20** next = self->objects;
    while (remaining) {
        UnkCallbackObject_71001cea20* object = *next++;
        object->callback(object);
        remaining--;
    }
    PopStateStackAndApplyNewTop(true);
    self->field_0x317a998 = 1;
    self->field_0x317acc0 = 0;
    g_unk_716e554938 = 0;
}
