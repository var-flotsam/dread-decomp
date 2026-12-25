// Unit 2550: per-frame update of a 0x60-byte singleton that blends a render value in and out (by the
// sub-area, the player's movement and a timer from the render manager) and hands the scaled result to
// the render manager.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/global/StringPool.h"
#include "base/math/Vector3.h"
#include "game/UnkCameraCtrl.h"
#include "game/UnkGameManager.h"
#include "game/UnkRenderManager.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2577.h"
#include "types.h"

struct UnkRenderTimer {
    u8 pad_0x0[0x88];
    f32 field_0x88;
};

f32 fn_710021a0e8(UnkRenderManager* self);
u32 fn_71002197f4(UnkRenderManager* self);
UnkRenderTimer* fn_71002197fc(UnkRenderManager* self, s32 index);
void fn_710021a0c4(UnkRenderManager* self, f32 value);

// The sub-area manager's current sub-area id.
struct UnkSubAreaManagerView {
    u8 pad_0x0[0x3f0];
    const base::global::CStrId* field_0x3f0;
};

struct UnkGameObject_0x60 {
    base::math::Vector3 pos;  // 0x0
    u8 pad_0xc[0x4];
    u64 field_0x10;    // the sub-area key last seen
    f32 field_0x18;    // blend duration
    f32 field_0x1c;
    f32 field_0x20;
    f32 field_0x24;    // blend from
    f32 field_0x28;    // blend to
    f32 field_0x2c;    // blend time left
    f32 field_0x30;    // current value
    f32 field_0x34;    // the scale last seen
    f32 field_0x38;
    f32 field_0x3c;
    f32 field_0x40;
    f32 field_0x44;
    f32 field_0x48;
    f32 field_0x4c;
    f32 field_0x50;
    f32 field_0x54;    // distance threshold
    bool field_0x58;   // active
    bool field_0x59;
    bool field_0x5a;   // enabled
    u8 pad_0x5b[0x5];
};
static_assert(sizeof(UnkGameObject_0x60) == 0x60, "size");

void fn_7100dde7a0(UnkGameObject_0x60* self, f32 dt) {
    f32 scale = fn_710021a0e8(g_unk_7101d47300);
    if (!self->field_0x5a) {
        if (self->field_0x30 < 1.0f) {
            self->field_0x58 = true;
            self->field_0x30 = 1.0f;
            fn_710021a0c4(g_unk_7101d47300, scale);
        }
    }
    if (!self->field_0x5a)
        return;
    if (!fn_71002197f4(g_unk_7101d47300))
        return;
    if (!fn_7100defcec(g_unk_7101d47310))
        return;

    f32 a = self->field_0x4c;
    f32 b = self->field_0x50;
    f32 c = self->field_0x48;
    f32 elapsed = fn_71002197fc(g_unk_7101d47300, 0)->field_0x88;

    if (!g_unk_7101d47360) {
        void* manager = AllocateObject(0xae8, 0x3f);
        fn_7100ee1f34(manager);
        g_unk_7101d47360 = static_cast<UnkManager*>(manager);
    }
    const UnkSubAreaManagerView* view = reinterpret_cast<const UnkSubAreaManagerView*>(g_unk_7101d47360);
    const base::global::CStrId* id = view->field_0x3f0 ? view->field_0x3f0 : &g_empty_str_id;
    u64 key = id->data->Key();

    bool sub_area_changed = self->field_0x10 != key;
    if (sub_area_changed)
        self->field_0x44 = self->field_0x20;
    bool was_active = self->field_0x58;
    if (sub_area_changed || fabsf(self->field_0x34 - scale) > 0.1f)
        self->field_0x58 = true;
    if (!(self->field_0x40 > 0.0f))
        self->field_0x59 = true;

    base::math::Vector3 target = *static_cast<const base::math::Vector3*>(fn_71010e537c(fn_7100defcec(g_unk_7101d47310)));
    f32 dx = self->pos.x - target.x;
    f32 dy = self->pos.y - target.y;
    f32 dz = self->pos.z - target.z;
    f32 dist = sqrtf(dx * dx + dy * dy + dz * dz);
    self->pos = target;
    if (self->field_0x59 && dist > self->field_0x54)
        self->field_0x58 = true;
    bool idle = !self->field_0x58;

    if (!was_active && !idle) {
        self->field_0x2c = self->field_0x18;
        self->field_0x24 = self->field_0x38;
        self->field_0x28 = self->field_0x30;
        elapsed = 0.0f;
        self->field_0x59 = false;
        self->field_0x40 = self->field_0x1c;
    }
    self->field_0x34 = scale;
    self->field_0x10 = key;

    if (idle) {
        if (elapsed < b * a && self->field_0x2c < 0.0f)
            self->field_0x40 -= dt;
        else
            self->field_0x40 = self->field_0x1c;
    } else if (elapsed > c * b) {
        if (self->field_0x44 < 0.0f) {
            self->field_0x2c = self->field_0x18;
            self->field_0x24 = self->field_0x3c;
            self->field_0x28 = self->field_0x30;
            self->field_0x40 = self->field_0x1c;
            self->field_0x58 = false;
        } else {
            self->field_0x44 -= dt;
        }
    }

    f32 value;
    if (self->field_0x2c < 0.0f) {
        value = self->field_0x30;
    } else {
        f32 left = self->field_0x2c - dt;
        f32 duration = self->field_0x18;
        self->field_0x2c = left;
        f32 t = 0.0f;
        if (duration > 0.0f)
            t = (left > 0.0f ? left : 0.0f) / duration;
        value = self->field_0x28 * t + self->field_0x24 * (1.0f - t);
        self->field_0x30 = value;
    }
    fn_710021a0c4(g_unk_7101d47300, scale * value);
}
