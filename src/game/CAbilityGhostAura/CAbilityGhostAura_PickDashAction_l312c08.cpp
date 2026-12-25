// CAbilityGhostAura's unit: picks the animation action a dash starts with from its side, its length and the
// ability's flags; tells the short straight dashes, and the time the medium ones start at.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CAbilityGhostAura.h"
#include "types.h"

struct UnkGhostAura_b0040;
struct UnkGhostAura_l312ed4;
f32 fn_7100312ed4(UnkGhostAura_l312ed4* self, const u64* key, f32 threshold);

struct UnkDashPickActor_l312c08;

struct UnkDashPickLink_l312c08 {
    u8 pad_0x0[0x30];
    UnkDashPickActor_l312c08* actor;
};

struct UnkDashPick_l312c08 {
    u8 pad_0x0[0xc0];
    UnkDashPickLink_l312c08* link;  // 0xc0
    u8 pad_0xc8[0x438 - 0xc8];
    s32 side;  // 0x438
    u8 pad_0x43c[0x30];
    f32 length;  // 0x46c
    u8 pad_0x470[0x24];
    bool field_0x494;
    u8 pad_0x495[3];
    bool field_0x498;
    u8 pad_0x499[3];
    bool field_0x49c;
    bool field_0x49d;
};
static_assert(__builtin_offsetof(UnkDashPick_l312c08, field_0x49d) == 0x49d, "layout");

struct UnkDashPickTunables_l312c08 {
    u8 pad_0x0[0x64];
    f32 field_0x64;
    f32 field_0x68;
    f32 field_0x6c;
    f32 field_0x70;
    f32 field_0x74;
    f32 field_0x78;
    u8 pad_0x7c[0x10];
    f32 field_0x8c;
    f32 field_0x90;
};

static inline const UnkDashPickTunables_l312c08& Tunables() {
    return reinterpret_cast<const UnkDashPickTunables_l312c08&>(g_tunable_ability_ghost_aura);
}

static inline UnkDashPickActor_l312c08* Actor(const UnkDashPick_l312c08* self) {
    return self->link ? self->link->actor : nullptr;
}

// Up to this length the dash of each side is a medium one; nothing without an owner.
static inline f32 MediumLength1(const UnkDashPick_l312c08* self) {
    if (!self->link)
        return 0.0f;
    const UnkDashPickActor_l312c08* actor = self->link->actor;
    const f32 length = Tunables().field_0x70;
    return actor ? length : 0.0f;
}
static inline f32 MediumLength2(const UnkDashPick_l312c08* self) {
    if (!self->link)
        return 0.0f;
    const UnkDashPickActor_l312c08* actor = self->link->actor;
    const f32 length = Tunables().field_0x6c;
    return actor ? length : 0.0f;
}
static inline f32 MediumStraightLength1(const UnkDashPick_l312c08* self, f32 length) {
    if (!Actor(self))
        return 0.0f;
    return length < 800.0f ? Tunables().field_0x78 : Tunables().field_0x68;
}
static inline f32 MediumStraightLength2(const UnkDashPick_l312c08* self, f32 length) {
    if (!Actor(self))
        return 0.0f;
    return length < 800.0f ? Tunables().field_0x74 : Tunables().field_0x64;
}

// A short dash goes straight from its first frame; a medium one starts part of the way into its action.
static inline u64 ShortDash(u64* key, u64 action, bool* straight) {
    *key = action;
    *straight = true;
    return action;
}
static inline u64 MediumDash(UnkDashPick_l312c08* self, u64* key, u64 action, f32* start) {
    *key = action;
    *start = fn_7100312ed4(reinterpret_cast<UnkGhostAura_l312ed4*>(self), key, self->length);
    return action;
}

u64 fn_7100312c08(UnkGhostAura_b0040* aura, bool flag, f32* start, bool* straight) {
    UnkDashPick_l312c08* self = reinterpret_cast<UnkDashPick_l312c08*>(aura);
    const bool is_straight = flag && self->field_0x494;
    u64 key = -1;
    u64 action = -1;
    switch (self->side) {
    case 1: {
        const f32 length = self->length;
        if (is_straight) {
            if (length < Tunables().field_0x8c)
                return ShortDash(&key, 0x3f1324e59550c8cb, straight);
            if (length <= MediumStraightLength1(self, length))
                return MediumDash(self, &key, !self->field_0x498 ? 0x9072e6e052108693 : 0x3f1324e59550c8cb, start);
            action = 0x30d6af40e0eb8a80;
        } else {
            if (length <= MediumLength1(self))
                return MediumDash(self, &key, 0xd6efbfc3a147a7fc, start);
            action = 0x9423e4b8a02370c5;
        }
        break;
    }
    case 2:
        if (is_straight) {
            const f32 length = self->length;
            if (length < Tunables().field_0x90)
                return ShortDash(&key, 0xe73df1db26120f44, straight);
            if (length <= MediumStraightLength2(self, length))
                return MediumDash(self, &key, !self->field_0x498 ? 0xa6530f738afab46c : 0xe73df1db26120f44, start);
            action = 0x028d530009d6f683;
        } else if (self->field_0x49c) {
            action = 0x0df1be2adc362c03;
        } else if (self->field_0x49d) {
            action = 0x95e31117eff81dc6;
        } else {
            if (self->length <= MediumLength2(self))
                return MediumDash(self, &key, 0x1f08a38dc8378c2d, start);
            action = 0xd5ac6fd81ff0e375;
        }
        break;
    default:
        return action;
    }
    key = action;
    return action;
}
