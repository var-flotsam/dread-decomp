// CChozoCommanderDropCameraCtrl (unit 1203): the camera's step. While the controller's progress (+0x2c)
// is below 0.85 it frames the box around the active dropped items (fn_7100e2d4ec), limited to a step
// of 50 per frame, and places itself on it; after, it blends from the placement it had to that of the
// last camera in the chain.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/CCameraBoundaryCtrl.h"
#include "game/CHydrogigaAIComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2562.h"
#include "game/UnkTU311.h"
#include "base/tunable/CTunable.h"
#include "game/CCameraComponent.h"
#include "types.h"

struct UnkSlotManager_le2d4ec;
struct UnkBox_le2d4ec;
struct UnkPureFollowCameraCtrl;
bool fn_7100e2d4ec(UnkSlotManager_le2d4ec* self, UnkBox_le2d4ec* box);
f32 fn_7100076800(f32 t);
f32 fn_71010ee560(UnkPureFollowCameraCtrl* self);
f32 sinf(f32);
f32 tanf(f32);
f32 sqrtf(f32);

struct UnkDropVec3_l797e5c {
    f32 x, y, z;
};

struct UnkDropBox_l797e5c {
    f32 min_x, min_y, min_z;
    f32 max_x, max_y, max_z;
};

struct UnkDropItemManager_l797e5c {
    u8 pad_0x0[0xa0f0];
    u8 field_0xa0f0;
};

struct UnkDropCameraTarget_l797e5c {
    u8 pad_0x0[0x44];
    f32 x;
    u8 pad_0x48[0xc];
    f32 y;
    u8 pad_0x58[0xc];
    f32 z;
};

struct UnkDropCameraView_l797e5c {
    u8 pad_0x0[0xe4];
    f32 fov;
};

struct UnkDropCameraOwner_l797e5c {
    u8 pad_0x0[0x10];
    UnkDropCameraView_l797e5c* field_0x10;
};

struct UnkDropCameraStep_l797e5c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48(f32 t, bool flag);
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual bool vf_0x60();
    u8 pad_0x8[0x60];
    UnkDropVec3_l797e5c pos;  // 0x68
    UnkDropVec3_l797e5c dir;  // 0x74
    u8 pad_0x80[0xc];
    UnkDropVec3_l797e5c field_0x8c;
};
static_assert(__builtin_offsetof(UnkDropCameraStep_l797e5c, field_0x8c) == 0x8c, "layout");

struct UnkDropCameraCtrl_l797e5c {
    u8 pad_0x0[0x2c];
    f32 progress;  // 0x2c
    u8 pad_0x30[0x38];
    UnkDropVec3_l797e5c pos;  // 0x68
    UnkDropVec3_l797e5c dir;  // 0x74
    u8 pad_0x80[0xc];
    UnkDropVec3_l797e5c field_0x8c;
    u8 pad_0x98[0x18];
    UnkDropCameraOwner_l797e5c* owner;  // 0xb0
    u8 pad_0xb8[0x18c];
    UnkDropVec3_l797e5c field_0x244;
    u8 pad_0x250[0x8];
    f32 distance;  // 0x258
    u8 pad_0x25c[0x48];
    UnkDropVec3_l797e5c center;  // 0x2a4
    UnkDropBox_l797e5c prev_box;  // 0x2b0
    bool has_prev_box;  // 0x2c8
    bool has_start;  // 0x2c9
    u8 pad_0x2ca[2];
    UnkDropVec3_l797e5c start_pos;  // 0x2cc
    UnkDropVec3_l797e5c start_dir;  // 0x2d8
    UnkDropVec3_l797e5c start_field_0x8c;  // 0x2e4
    u8 pad_0x2f0[8];
    f32 blend;  // 0x2f8
};
static_assert(__builtin_offsetof(UnkDropCameraCtrl_l797e5c, blend) == 0x2f8, "layout");
static_assert(__builtin_offsetof(UnkDropCameraCtrl_l797e5c, start_pos) == 0x2cc, "layout");
static_assert(__builtin_offsetof(UnkDropCameraCtrl_l797e5c, center) == 0x2a4, "layout");
static_assert(__builtin_offsetof(UnkDropCameraCtrl_l797e5c, field_0x244) == 0x244, "layout");

static inline UnkDropItemManager_l797e5c* ItemManager() {
    void* instance = g_unk_71726eb3e8;
    if (!instance) {
        instance = AllocateObject(0xa0f8, 0x3f);
        fn_7100e211cc(instance);
        g_unk_71726eb3e8 = instance;
    }
    return static_cast<UnkDropItemManager_l797e5c*>(instance);
}

static inline UnkDropCameraStep_l797e5c* LastStep(UnkDropCameraCtrl_l797e5c* self) {
    return reinterpret_cast<UnkDropCameraStep_l797e5c*>(
        fn_71010e383c(reinterpret_cast<CCameraComponent*>(self->owner ? self->owner->field_0x10 : nullptr)));
}

void fn_7100797e5c(UnkDropCameraCtrl_l797e5c* self) {
    fn_7100764388(reinterpret_cast<UnkPureFollowCameraCtrl*>(self));
    if (!self->owner || !self->owner->field_0x10)
        return;
    UnkPlayer* player = fn_7100dec788(g_unk_7101d47310);
    if (!player)
        return;
    UnkDropCameraTarget_l797e5c* target = reinterpret_cast<UnkDropCameraTarget_l797e5c*>(player);

    if (self->progress < 0.85f) {
        fn_7100df6c78(g_unk_7101d47310, 0.2f, 0.0f);
        ItemManager()->field_0xa0f0 = 0;
        if (self->progress > 0.17f)
            ItemManager()->field_0xa0f0 = 1;
        if (self->progress > 0.425f)
            ItemManager()->field_0xa0f0 = 0;
        UnkDropBox_l797e5c box = {};
        if (!fn_7100e2d4ec(reinterpret_cast<UnkSlotManager_le2d4ec*>(ItemManager()),
                           reinterpret_cast<UnkBox_le2d4ec*>(&box)))
            return;
        if (self->has_prev_box) {
            const UnkDropBox_l797e5c& prev = self->prev_box;
            f32 min_x = prev.min_x < box.min_x ? prev.min_x : box.min_x;
            f32 min_y = prev.min_y < box.min_y ? prev.min_y : box.min_y;
            f32 dx = min_x - prev.min_x;
            f32 dy = min_y - prev.min_y;
            f32 dz = box.min_z - prev.min_z;
            f32 ex = box.max_x - prev.max_x;
            f32 ey = box.max_y - prev.max_y;
            f32 ez = box.max_z - prev.max_z;
            f32 near_len = sqrtf(dx * dx + dy * dy + dz * dz);
            f32 far_len = sqrtf(ex * ex + ey * ey + ez * ez);
            UnkDropBox_l797e5c step = box;
            if (near_len > 50.0f) {
                f32 s = 1.0f / (sqrtf(dx * dx + dy * dy + dz * dz) + 0.0001f);
                step.min_x = prev.min_x + dx * s * 50.0f;
                step.min_y = prev.min_y + dy * s * 50.0f;
                step.min_z = prev.min_z + dz * s * 50.0f;
            } else {
                step.min_x = min_x;
                step.min_y = min_y;
            }
            if (far_len > 50.0f) {
                f32 s = 1.0f / (sqrtf(ex * ex + ey * ey + ez * ez) + 0.0001f);
                step.max_x = prev.max_x + ex * s * 50.0f;
                step.max_y = prev.max_y + ey * s * 50.0f;
                step.max_z = prev.max_z + ez * s * 50.0f;
            }
            box = step;
        }
        f32 half_fov = (f32)((f64)self->owner->field_0x10->fov * 3.14159265358979323846 / 180.0) * 0.5f;
        f32 half_w = (box.max_x - box.min_x) * 0.5f / tanf(half_fov);
        f32 half_h = (box.max_y - box.min_y) * 0.5f;
        f32 aspect = fn_7100132fa0();
        f32 fov_y = fn_7100217ee0((f32)((f64)(half_fov * 180.0f) / 3.14159265358979323846), aspect);
        f32 half_d = half_h / tanf((f32)((f64)fov_y * 3.14159265358979323846 / 180.0));
        self->distance = half_w > half_d ? half_w : half_d;
        self->dir.z = 1.0f;
        self->dir.x = 0.0f;
        self->dir.y = 0.0f;
        self->center.x = (box.min_x + box.max_x) * 0.5f - target->x;
        self->center.z = (box.min_z + box.max_z) * 0.5f - target->z;
        self->center.y = (box.min_y + box.max_y) * 0.5f - target->y;
        self->field_0x244.x = target->x;
        self->field_0x244.y = target->y;
        self->field_0x244.z = target->z;
        self->field_0x8c.z = fn_71010ee560(reinterpret_cast<UnkPureFollowCameraCtrl*>(self));
        self->has_prev_box = true;
        self->prev_box = box;
        return;
    }

    if (!self->has_start) {
        fn_7100df6c78(g_unk_7101d47310, 1.0f, 0.0f);
        self->has_start = true;
        self->start_pos = self->pos;
        self->start_dir = self->dir;
        self->start_field_0x8c = self->field_0x8c;
    }
    f32 t = self->progress + -0.85f;
    t = t > 0.0f ? (!(t >= 1.0f) ? t : 1.0f) : 0.0f;
    t = fn_7100076800(t);
    self->blend = t;
    UnkDropCameraStep_l797e5c* step = LastStep(self);
    if (!step)
        return;
    UnkDropCameraStep_l797e5c* prev;
    do {
        prev = step;
        step->vf_0x48(0.0f, true);
        if (step->vf_0x60())
            step = LastStep(self);
    } while (prev != step);
    prev->vf_0x48(0.0f, true);
    UnkDropCameraStep_l797e5c* last = prev;
    if (t < 1.0f) {
        f32 a = t * 1.5707964f;
        f32 k = 1.0f - sinf(a);
        f32 px = self->start_pos.x * k;
        f32 py = k * self->start_pos.y;
        f32 pz = k * self->start_pos.z;
        f32 s = sinf(a);
        self->pos.z = pz + s * last->pos.z;
        self->pos.x = px + s * last->pos.x;
        self->pos.y = py + s * last->pos.y;
        k = 1.0f - sinf(a);
        f32 dx = self->start_dir.x * k;
        f32 dy = k * self->start_dir.y;
        f32 dz = k * self->start_dir.z;
        s = sinf(a);
        self->dir.x = dx + s * last->dir.x;
        self->dir.y = dy + s * last->dir.y;
        self->dir.z = dz + s * last->dir.z;
    } else {
        self->pos = last->pos;
        self->dir = last->dir;
    }
    if (t >= 1.0f) {
        self->field_0x8c.x = last->field_0x8c.x;
        self->field_0x8c.y = last->field_0x8c.y;
        self->field_0x8c.z = last->field_0x8c.z;
    } else if (t < 0.0f) {
        self->field_0x8c = self->start_field_0x8c;
    } else {
        f32 a = t * 1.5707964f;
        self->field_0x8c.x = self->start_field_0x8c.x * (1.0f - sinf(a)) + last->field_0x8c.x * sinf(a);
        self->field_0x8c.y = self->start_field_0x8c.y * (1.0f - sinf(a)) + last->field_0x8c.y * sinf(a);
        self->field_0x8c.z = self->start_field_0x8c.z * (1.0f - sinf(a)) + last->field_0x8c.z * sinf(a);
    }
}
