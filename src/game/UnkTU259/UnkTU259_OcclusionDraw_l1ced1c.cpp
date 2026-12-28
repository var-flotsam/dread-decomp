// Unit 259 (graphics): when the "OCC_DRAW" parameter is above one half, draws the queued objects once
// with the occlusion state (stencil push, depth compare, one uniform), then restores the pass state.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/CVector4D.h"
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

struct UnkParamEntry_l1ced1c {
    u8 pad_0x0[0x8];
    base::math::CVector4D value;  // 0x8
};

struct UnkParamTable_l1ced1c {
    UnkParamEntry_l1ced1c* values;  // 0x8
    u64* keys;                      // 0x10
    u32 count;                      // 0x18
    UnkParamEntry_l1ced1c* Find(u64 key) {
        u64 i = 0;
        while (i < count && keys[i] != key)
            i++;
        return &values[i];
    }
};

struct UnkStencilRequest_l1ced1c {
    u64 a;
    u64 b;
    u64 c;
    u16 flags;
};

struct UnkDrawObject_l1ced1c {
    u8 pad_0x0[0x40];
    void (*callback)(UnkDrawObject_l1ced1c* self);  // 0x40
};

struct UnkGfx_l1ced1c {
    u8 pad_0x0[0x8];
    UnkParamEntry_l1ced1c* param_values;  // 0x8
    u64* param_keys;                      // 0x10
    u32 param_count;                      // 0x18
    u8 pad_0x1c[0x100160 - 0x1c];
    UnkDrawObject_l1ced1c* objects[0x2000];  // 0x100160
    u32 object_count;                        // 0x110160
    u8 pad_0x110164[0x317a998 - 0x110164];
    u32 pass;  // 0x317a998
    u8 pad_0x317a99c[0x317acc0 - 0x317a99c];
    u64 field_0x317acc0;
    u8 pad_0x317acc8[0x317af68 - 0x317acc8];
    UnkUniformTables* state;    // 0x317af68
    void* program;  // 0x317af70
    u8 pad_0x317af78[0x317af7c - 0x317af78];
    u8 field_0x317af7c;
    u8 pad_0x317af7d[0x318366a - 0x317af7d];
    u16 field_0x318366a;
    u8 pad_0x318366c[0x318366d - 0x318366c];
    u8 field_0x318366d;
};

// Uploads the colour uniform of the occlusion program.
inline void SetOcclusionColor(UnkGfx_l1ced1c* self, const base::math::UnkVector4D& color) {
    u64 location;
    if (fn_71001aa0b4(self->program, 1, fn_7100167cc0(0), &location)) {
        base::math::UnkVector4D value(color);
        fn_710015e1f0(self->state, 1, location, 4, &value.x);
    }
}

void fn_71001ced1c(UnkRenderTargetA1* target) {
    UnkGfx_l1ced1c* self = reinterpret_cast<UnkGfx_l1ced1c*>(target);
    if (g_unk_716e554910 == g_unk_7101d58e48)
        return;
    if (self->object_count == 0)
        return;
    base::math::UnkVector4D param;
    UnkParamTable_l1ced1c* table = reinterpret_cast<UnkParamTable_l1ced1c*>(&self->param_values);
    UnkParamEntry_l1ced1c* entry = table->Find(StringCrc64("OCC_DRAW", 8));
    if (!entry)
        return;
    fn_710007b518(&param, &entry->value);
    if (!(param.w > 0.5f))
        return;
    self->pass = 1;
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
    UnkStencilRequest_l1ced1c request;
    request.flags = 1;
    request.c = 0x400000007;
    request.a = 0;
    request.b = 0x300000000;
    PushStencilStateAndApply(reinterpret_cast<UnkFlags_b0237*>(&request));
    fn_710015a860(1);
    fn_710015aa20(0);
    fn_710015a0e0(1);
    fn_710015a260(1);
    SetDepthCompareFunc(6);
    SetOcclusionColor(self, param);
    u32 remaining = self->object_count;
    UnkDrawObject_l1ced1c** next = self->objects;
    while (remaining) {
        UnkDrawObject_l1ced1c* object = *next++;
        object->callback(object);
        remaining--;
    }
    PopStateStackAndApplyNewTop(true);
    self->pass = 1;
    self->field_0x317acc0 = 0;
    g_unk_716e554938 = 0;
}
