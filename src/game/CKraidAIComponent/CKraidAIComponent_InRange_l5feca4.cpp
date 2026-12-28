// CKraidAIComponent unit (tools/tu_map.py unit 921). fn_71005feca4: whether `pos` is close enough to Kraid
// for the attack: never while the flag at +0x149c0 is set, the timer has run out or the scenario controller
// (fn_7100917c5c) holds; it then compares the squared 2D distance to the owner's shape point (or its
// position) with the threshold of the class data.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "game/CMagmaKraidScenarioControllerComponent.h"
#include "game/CModelUpdaterComponent.h"
#include "game/UnkActor.h"
#include "game/UnkTU1501.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkMagmaKraidController_b47;

extern const u64 g_unk_710164a250;

struct UnkKraidRecord_l5feca4 {
    u8 pad_0x0[0xf9];
    bool field_0xf9;
};

struct UnkKraidData_l5feca4 {
    u8 pad_0x0[0x538];
    f32 range_sq;
};

struct UnkKraidAI_l5feca4 {
    u8 pad_0x0[0x30];
    UnkActor* owner;
    u8 pad_0x38[0x149b0 - 0x38];
    f32 timer;                                // 0x149b0
    u8 pad_0x149b4[0x4];
    UnkMagmaKraidController_b47* controller;  // 0x149b8
    bool field_0x149c0;
    u8 pad_0x149c1[0x14a14 - 0x149c1];
    bool engaged;                             // 0x14a14
    u8 pad_0x14a15[0x14a30 - 0x14a15];
    UnkKraidData_l5feca4* data;               // 0x14a30
};
static_assert(__builtin_offsetof(UnkKraidAI_l5feca4, controller) == 0x149b8, "layout");
static_assert(__builtin_offsetof(UnkKraidAI_l5feca4, engaged) == 0x14a14, "layout");
static_assert(__builtin_offsetof(UnkKraidAI_l5feca4, data) == 0x14a30, "layout");

bool fn_71005feca4(UnkKraidAI_l5feca4* self, const CVector3D* pos) {
    if (self->field_0x149c0)
        return false;
    if (!(self->timer > 0.0f))
        return false;
    UnkActor* target = fn_7100d7c990(self->owner);
    self->engaged = target &&
                    ((target->field_0x208 && fn_71009e6434(static_cast<UnkHelper*>(target->field_0x208))) ||
                     (self->engaged && static_cast<UnkKraidRecord_l5feca4*>(target->field_0x1f0)->field_0xf9));
    if (self->engaged && fn_7100917c5c(self->controller))
        return false;

    CVector2D at;
    fn_710007b430(&at, pos);
    CVector2D own;
    {
        UnkActor* owner = self->owner;
        f32 x = owner->field_0x44;
        f32 y = owner->field_0x54;
        f32 z = owner->field_0x64;
        CVector3D p = {x, y, z};
        fn_710007b430(&own, &p);
    }
    base::math::Matrix44 m;
    for (int i = 0; i < 16; i++)
        m.m[i] = 0.0f;
    m.m[15] = 1.0f;
    m.m[10] = 1.0f;
    m.m[5] = 1.0f;
    m.m[0] = 1.0f;
    if (fn_71011735e8(reinterpret_cast<UnkEntity*>(self->owner->field_0x228), &g_unk_710164a250, &m, 0)) {
        CVector2D point;
        CVector3D t = {m.m[3], m.m[7], m.m[11]};
        fn_710007b430(&point, &t);
        own.x = point.x;
        own.y = point.y;
    }
    f32 dx = at.x - own.x;
    f32 dy = at.y - own.y;
    return dx * dx + dy * dy < self->data->range_sq;
}
