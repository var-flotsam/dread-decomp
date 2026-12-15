// CAbilityGhostAura's unit (tools/tu_map.py, unit 430): picks an animation action for one of the ability's modes
// from its flags and sends it to the owner's animation component. Names and layouts are placeholders.
#include "../../../src/game_s2/UnkSpitSend.h"
#include "game/CMovementComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkTU1730.h"
#include "types.h"

struct UnkGhostAura_l312ed4;
struct UnkGroundPlayer_b52;

struct UnkGhostAuraOwner_l30b448 {
    u8 pad_0x0[0x208];
    UnkGroundPlayer_b52* movement;  // 0x208
    u8 pad_0x210[0x10];
    UnkAnimationComponent* animation;  // 0x220
};

struct UnkGhostAuraEntity_l30b448 {
    u8 pad_0x0[0x30];
    UnkGhostAuraOwner_l30b448* owner;  // 0x30
};

struct UnkGhostAura_l30b448 {
    u8 pad_0x0[0xc0];
    UnkGhostAuraEntity_l30b448* entity;  // 0xc0
    u8 pad_0xc8[0x370];
    s32 state;  // 0x438
    u8 pad_0x43c[0xc];
    s32 mode;  // 0x448
    u8 pad_0x44c[0x20];
    f32 threshold;  // 0x46c
    u8 pad_0x470[0x25];
    bool field_0x495;
    u8 pad_0x496[2];
    bool field_0x498;
    bool field_0x499;
    u8 pad_0x49a[2];
    bool field_0x49c;
    bool field_0x49d;
    u8 pad_0x49e[2];
    bool field_0x4a0;
};
static_assert(__builtin_offsetof(UnkGhostAura_l30b448, field_0x4a0) == 0x4a0);

struct UnkPlayLength_l30b448 {
    u64 offset;
    f32 frames;
};

f32 fn_7100312ed4(UnkGhostAura_l312ed4* self, const u64* key, f32 threshold);
u64 fn_7100312c08(UnkGhostAura_l30b448* self, bool flag, f32* blend, const bool* field);

// The action while the state is 1.
static inline u64 ActionInState1(UnkGhostAura_l30b448* self, bool flag) {
    if (!flag)
        return 0xd6efbfc3a147a7fcull;
    if (self->field_0x499 || self->field_0x498)
        return 0x3f1324e59550c8cbull;
    return self->field_0x495 == 0 ? 0x3f1324e59550c8cbull : 0x9072e6e052108693ull;
}

// The action in any other state.
static inline u64 ActionOtherwise(UnkGhostAura_l30b448* self, bool flag) {
    if (!flag)
        return 0x1f08a38dc8378c2dull;
    if (self->field_0x499 || self->field_0x498)
        return 0xe73df1db26120f44ull;
    return self->field_0x495 == 0 ? 0xe73df1db26120f44ull : 0xa6530f738afab46cull;
}

static inline f32 BlendFor(UnkGhostAura_l30b448* self, u64 key) {
    return fn_7100312ed4(reinterpret_cast<UnkGhostAura_l312ed4*>(self), &key, self->threshold);
}

bool fn_710030b448(UnkGhostAura_l30b448* self, u32 kind, bool flag) {
    if (self->field_0x4a0)
        return false;
    UnkGhostAuraOwner_l30b448* owner = self->entity ? self->entity->owner : nullptr;
    if (owner && owner->movement && fn_71010d1598(owner->movement))
        return false;
    f32 blend = 0;
    u64 id;
    switch (kind) {
    case 0:
        if (self->state == 1) {
            id = ActionInState1(self, flag);
            blend = BlendFor(self, id);
        } else if (self->field_0x49d || self->field_0x49c) {
            id = -1;
        } else {
            id = ActionOtherwise(self, flag);
            blend = BlendFor(self, id);
        }
        break;
    case 1:
        id = self->state != 1 ? (self->field_0x499 ? 0xe73df1db26120f44ull : (flag ? 0xff448d92ac6368acull : 0x88c7a236f36c893full))
                              : (self->field_0x499 ? 0x3f1324e59550c8cbull : (flag ? 0xac4de8c66a03a335ull : 0x5f67e7ade30f3aebull));
        break;
    case 2:
        if (static_cast<u32>(self->mode - 3) > 1)
            return false;
        if (self->state == 1) {
            BlendFor(self, ActionInState1(self, flag));
        } else {
            if (self->field_0x49d || self->field_0x49c)
                return false;
            BlendFor(self, ActionOtherwise(self, flag));
        }
        return false;
    case 3:
    case 6:
        id = fn_7100312c08(self, flag, &blend, &self->field_0x499);
        break;
    default:
        return false;
    }
    if (!owner || id == static_cast<u64>(-1))
        return false;
    UnkAnimationComponent* animation = owner->animation;
    if (!animation)
        return false;
    if (fn_710117ae38(animation, id, false))
        return false;
    base::reflection::UnkReflTypeIdArg mode;
    mode.id = 1;
    UnkPlayLength_l30b448 length;
    length.offset = 0;
    length.frames = blend;
    base::reflection::UnkReflTypeIdArg mask;
    mask.id = base::global::timeline::AllLayers().bits;
    return CAnimationComponent_SendActionToTrack(animation, id, 0xf4061ff25a2163d6ull, &mode, &g_action_blend_time_default, &length, &mask);
}
