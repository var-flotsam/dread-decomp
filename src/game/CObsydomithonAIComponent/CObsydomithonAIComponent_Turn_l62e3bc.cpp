// CObsydomithonAIComponent unit: per-frame turning. Records the height difference to the target, aims at the
// target (snapping to 0 or 180 near the horizontal when in reach), then turns the facing toward that angle at
// the tunable speed and sends it to the controller's property bag.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkAim.h"
#include "base/global/CStrId.h"
#include "game/CFrozenComponent.h"
#include "game/CObsydomithonAIComponent.h"
#include "game/PropertyBag.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkTU54.h"
#include "reflected/CCharClassObsydomithonBlockAimTrack.h"
#include "types.h"

using base::global::CStrId;

extern "C" f32 atan2f(f32 y, f32 x);

struct UnkObsyTunable_l62e3bc {
    u8 pad_0x0[0x24];
    f32 turn_speed;  // 0x24
};
extern UnkObsyTunable_l62e3bc g_tunable_char_class_obsydomithon_ai_component;

struct UnkObsyCtrl_l62e3bc {
    u8 pad_0x0[0x80];
    PropertyBag bag;
};

struct UnkObsyHeight_l62e3bc {
    u32 kind;
    f32 value;
};

struct UnkObsyFacing_l62e3bc {
    f32 facing;        // 0x0
    f32 target_angle;  // 0x4
    u8 pad_0x8[0xc];
    u32 count;                          // 0x14
    UnkObsyHeight_l62e3bc entries[5];   // 0x18
    f32 offset_x;                       // 0x40
    f32 offset_y;                       // 0x44
};

struct UnkObsydomithonAI_l62e3bc {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
    u8 pad_0x38[0x14724];
    UnkObsyFacing_l62e3bc facing;  // 0x1475c
};
static_assert(__builtin_offsetof(UnkObsydomithonAI_l62e3bc, facing) == 0x1475c, "layout");

struct UnkObsydomithonAI_b66a4;

static inline bool InReach_l62e3bc(UnkObsydomithonAI_l62e3bc* self) {
    return fn_710062ea78(reinterpret_cast<UnkObsydomithonAI_b66a4*>(self));
}

static inline void Push_l62e3bc(UnkObsyFacing_l62e3bc* f, f32 value) {
    f->entries[f->count].kind = 0;
    f->entries[f->count].value = value;
    f->count++;
}

// The facing turns down (or stays) unless the aim lies above it.
static inline bool TurnsDown_l62e3bc(f32 aim, f32 cur) {
    return !(aim > cur);
}

static inline bool AimAtTarget_l62e3bc(UnkObsydomithonAI_l62e3bc* self) {
    if (!fn_7100d7c990(self->owner))
        return false;
    UnkObsyFacing_l62e3bc* f = &self->facing;
    UnkActor* target = fn_7100d7c990(self->owner);
    f32 tx = target->field_0x44;
    f32 ty = target->field_0x54;
    f32 x = tx + f->offset_x;
    f32 y = ty + f->offset_y;
    UnkActor* owner = self->owner;
    f32 ox = owner->field_0x44;
    f32 oy = owner->field_0x54;
    f32 dx = x - ox;
    f32 dy = y - oy;
    f->target_angle = atan2f(dy, dx) * 57.29578f;
    if (f->target_angle >= 360.0f)
        f->target_angle += -360.0f;
    else if (f->target_angle < -0.001f)
        f->target_angle += 360.0f;
    if (f->target_angle >= -0.001f && f->target_angle <= 0.001f)
        f->target_angle = 0.001f;
    return true;
}

void fn_710062e3bc(UnkObsydomithonAI_l62e3bc* self, f32 dt) {
    UnkObsyFacing_l62e3bc* f = &self->facing;
    f->count = 0;

    UnkActor* target = fn_7100d7c990(self->owner);
    if (target && target->field_0x200) {
        if (InReach_l62e3bc(self) && !fn_7100d7c990(self->owner)->field_0x210) {
            f32 own_y = self->owner->field_0x54;
            Push_l62e3bc(f, own_y - fn_7100d7c990(self->owner)->field_0x54);
        } else {
            Push_l62e3bc(f, 0.0f);
        }
    }

    if (!fn_7100d7c990(self->owner) || !AimAtTarget_l62e3bc(self))
        return;

    if (InReach_l62e3bc(self) && !fn_7100d7c990(self->owner)->field_0x210) {
        f32 angle = f->target_angle;
        f32 margin = g_unk_71726f9404;
        if (angle < margin || angle > 360.0f - margin)
            f->target_angle = 0.0f;
        else if (angle >= 180.0f - margin && angle <= 180.0f + margin)
            f->target_angle = 180.0f;
    }

    UnkActor* owner = self->owner;
    if (void* cls = owner->field_0x220) {
        if (fn_710117b348(static_cast<UnkAnimationComponent*>(cls),
                          CCharClassObsydomithonBlockAimTrack::refl_GetClass()))
            return;
        owner = self->owner;
    }
    if (void* frost = owner->field_0x2c8) {
        if (fn_71007f9f20(frost))
            return;
    }

    const f32 deg_to_rad = 0.017453292f;
    f32 facing_rad = f->facing * deg_to_rad;
    f32 target_rad = f->target_angle * deg_to_rad;
    fn_710007a170(reinterpret_cast<UnkAim*>(&target_rad), facing_rad);
    f32 aim = target_rad * 57.29578f;
    f->target_angle = aim;

    f32 step = g_tunable_char_class_obsydomithon_ai_component.turn_speed * dt;
    f32 cur = f->facing;
    f32 low = cur - step;
    f32 high = cur + step;
    f32 down = aim > low ? aim : low;
    f32 up = aim < high ? aim : high;
    f32 facing = TurnsDown_l62e3bc(aim, cur) ? down : up;
    f->facing = facing;
    if (facing < -0.001f)
        f->facing = facing += 360.0f;
    else if (facing >= 360.0f)
        f->facing = facing += -360.0f;

    if (UnkObsyCtrl_l62e3bc* ctrl = static_cast<UnkObsyCtrl_l62e3bc*>(self->owner->field_0x220))
        fn_710033187c(&ctrl->bag, g_unk_71726f9428, facing);
}
