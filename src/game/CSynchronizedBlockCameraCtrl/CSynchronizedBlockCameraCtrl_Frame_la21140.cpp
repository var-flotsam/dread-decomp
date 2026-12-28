// CSynchronizedBlockCameraCtrl unit: grows the player's box (widened by the margins behind and ahead of it)
// to hold the block's bounds and derives the look-at offset and distance.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVectorOps.h"
#include "base/tunable/CTunable.h"
#include "game/CCameraBoundaryCtrl.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU311.h"
#include "game/UnkXformNode.h"
#include "reflected/CCameraComponent.h"
#include "types.h"

using base::math::CVector2D;

f32 fn_71010ee560(UnkPureFollowCameraCtrl* self);

static inline f32 DegToRad(f32 degrees) {
    return degrees * 3.141592653589793 / 180.0;
}

static inline f32 RadToDeg(f32 radians) {
    return radians * 180.0f / 3.141592653589793;
}

struct UnkPoint_la21140 {
    f32 x, y, z;
};

struct UnkBox_la21140 {
    UnkPoint_la21140 min;
    UnkPoint_la21140 max;

    UnkPoint_la21140 Middle() const {
        const UnkPoint_la21140 sum = {min.x + max.x, min.y + max.y, min.z + max.z};
        return {sum.x * 0.5f, sum.y * 0.5f, sum.z * 0.5f};
    }

    void Add(const UnkPoint_la21140& p) {
        min.x = min.x < p.x ? min.x : p.x;
        min.y = min.y < p.y ? min.y : p.y;
        min.z = min.z < p.z ? min.z : p.z;
        max.x = max.x > p.x ? max.x : p.x;
        max.y = max.y > p.y ? max.y : p.y;
        max.z = max.z > p.z ? max.z : p.z;
    }
};

struct UnkSyncPlayer_la21140 {
    u8 pad_0x0[0x38];
    u8 xform_0x38[0x40];
    base::math::Vector3 angle_0x78;
    base::math::Vector3 scale_0x84;
    u32 flags_0x90;
    u8 pad_0x94[0x2f4];
    f32 width;     // 0x388
    f32 height;    // 0x38c
    u8 pad_0x390[4];
    f32 center_y;  // 0x394

    Transform* Xform() { return reinterpret_cast<Transform*>(xform_0x38); }

    base::math::Vector3 GetAngle() {
        if (!(flags_0x90 & 2)) {
            angle_0x78 = fn_7100079b18(Xform(), angle_0x78.z);
            flags_0x90 |= 2;
        }
        return angle_0x78;
    }
};
static_assert(__builtin_offsetof(UnkSyncPlayer_la21140, center_y) == 0x394, "UnkSyncPlayer_la21140 layout");

struct UnkSyncBounded_la21140 {
    void** vtable;

    void GetBounds(UnkBox_la21140* box) {
        reinterpret_cast<void (*)(UnkSyncBounded_la21140*, UnkBox_la21140*)>(vtable[0x270 / 8])(this, box);
    }
};

struct UnkSyncEntity_la21140 {
    u8 pad_0x0[0x240];
    UnkSyncBounded_la21140* bounded;  // 0x240
};

struct UnkSyncBlock_la21140 {
    u8 pad_0x0[0x10];
    UnkSyncEntity_la21140* entity;  // 0x10
};

struct UnkSyncOwner_la21140 {
    u8 pad_0x0[0x10];
    CCameraComponent* settings;  // 0x10
};

struct UnkSyncBlockCamera_la21140 {
    u8 pad_0x0[0x74];
    base::math::Vector3 field_0x74;
    u8 pad_0x80[0x14];
    f32 field_0x94;
    u8 pad_0x98[0x18];
    UnkSyncOwner_la21140* owner;  // 0xb0
    u8 pad_0xb8[0x18c];
    base::math::Vector3 target;  // 0x244
    u8 pad_0x250[8];
    f32 distance;  // 0x258
    u8 pad_0x25c[0x44];
    UnkSyncBlock_la21140* block;  // 0x2a0
    base::math::Vector3 field_0x2a8;
    u8 pad_0x2b4[0x38];
    base::math::Vector3 margin_back;   // 0x2ec
    base::math::Vector3 margin_front;  // 0x2f8
    u8 pad_0x304[4];
    f32 min_distance;    // 0x308
    f32 y_offset;        // 0x30c
    f32 y_offset_scale;  // 0x310
    u8 pad_0x314[0x10];
    base::math::Vector3 offset;  // 0x324

    // The block's bounded part, if it has one.
    UnkSyncBounded_la21140* Bounded() {
        if (!block || !block->entity)
            return nullptr;
        return block->entity->bounded;
    }
};
static_assert(__builtin_offsetof(UnkSyncBlockCamera_la21140, offset) == 0x324, "UnkSyncBlockCamera_la21140 layout");

void fn_7100a21140(UnkSyncBlockCamera_la21140* self) {
    fn_7100764388(reinterpret_cast<UnkPureFollowCameraCtrl*>(self));
    if (!self->owner || !self->owner->settings)
        return;
    auto* player = reinterpret_cast<UnkSyncPlayer_la21140*>(fn_7100dec788(g_unk_7101d47310));
    if (!player)
        return;

    const f32 z = reinterpret_cast<const UnkPoint_la21140*>(fn_7100d7c9f4(reinterpret_cast<UnkPlayer*>(player)))->z;
    const auto* pos =
        reinterpret_cast<const UnkPoint_la21140*>(fn_7100d7c9f4(reinterpret_cast<UnkPlayer*>(player)));
    const f32 x = pos->x;
    const f32 y = pos->y + player->center_y;
    const f32 half_width = player->width * 0.5f;
    const f32 half_height = player->height * 0.5f;
    const base::math::Vector3 back = player->GetAngle().y < 0.0f ? self->margin_back : self->margin_front;
    const base::math::Vector3 front = player->GetAngle().y < 0.0f ? self->margin_front : self->margin_back;

    UnkBox_la21140 frame;
    const CVector2D center = {x, y};
    const CVector2D half = {half_width, half_height};
    const CVector2D low = center - half - CVector2D{back.x, back.y};
    const CVector2D high = center + half + CVector2D{front.x, front.y};
    frame.min = {low.x, low.y, z};
    frame.max = {high.x, high.y, z};
    if (UnkSyncBounded_la21140* bounded = self->Bounded()) {
        UnkBox_la21140 bounds = {};
        bounded->GetBounds(&bounds);
        frame.Add(bounds.max);
        frame.Add(bounds.min);
    }

    const UnkPoint_la21140 middle = frame.Middle();
    const f32 extent_x = (frame.max.x - frame.min.x) * 0.5f;
    const f32 half_fov = DegToRad(self->owner->settings->default_fov) * 0.5f;
    const f32 distance_x = extent_x / tanf(half_fov);
    const f32 extent_y = (frame.max.y - frame.min.y) * 0.5f;
    const f32 scale = fn_7100132fa0();
    const f32 half_fov_y = fn_7100217ee0(RadToDeg(half_fov), scale);
    const f32 distance_y = extent_y / tanf(DegToRad(half_fov_y));
    const f32 distance = distance_x > distance_y ? distance_x : distance_y;

    const f32 min_distance = self->min_distance;
    self->field_0x74 = self->field_0x2a8;
    self->distance = min_distance > distance && min_distance >= 0.0f ? min_distance : distance;

    const base::math::Vector3 translation = player->Xform()->GetTranslation();
    self->offset = base::math::Vector3(middle.x - translation.x, middle.y - translation.y, middle.z - translation.z);
    const f32 y_offset = self->y_offset;
    base::math::Vector3 target = player->Xform()->GetTranslation();
    self->offset.y = y_offset + self->offset.y;
    target.y = y_offset + target.y;
    self->target = target;
    self->y_offset *= self->y_offset_scale;
    self->field_0x94 = fn_71010ee560(reinterpret_cast<UnkPureFollowCameraCtrl*>(self));
}
