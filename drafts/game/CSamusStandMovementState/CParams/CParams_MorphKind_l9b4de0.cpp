// CSamusStandMovementState::CParams' unit: which way the player's animation lets Samus get ahead (1 straight,
// 2 after a probe in front of her), when the path there is clear.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "base/math/Vector3.h"
#include "game/CCharacterMovement.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkVec3_sm42.h"
#include "game/UnkVec3fOps.h"
#include "types.h"

using base::global::CStrId;
using base::math::Vector3;

struct UnkSamusMovement_l9eaf78;
bool fn_71009eaf78(UnkSamusMovement_l9eaf78* self, const u64* key, void* arg, u32 value, const base::math::Vector3* from,
                   base::math::Vector3* out);

struct UnkHangMovement_l9a2a84;
bool fn_71009eb240(UnkHangMovement_l9a2a84* movement, const Vector3& position, const Vector3& direction,
                   Vector3& out_a, Vector3& out_b, Vector3& out_c, void* extra_a, void* extra_b);

struct UnkSamusMovement_sm42;
UnkVec3_sm42 fn_71009e83fc(UnkSamusMovement_sm42* self);

struct UnkStandAnim_l9b4de0 {
    u8 pad_0x0[0x158];
    void* field_0x158;
};

struct UnkStandMovement_l9b4de0 {
    u8 pad_0x0[0x40];
    Vector3 velocity;  // 0x40
    u8 pad_0x4c[0x3b8 - 0x4c];
    UnkStandAnim_l9b4de0* field_0x3b8;
    UnkStandAnim_l9b4de0* field_0x3c0;
    u32 field_0x3c8;
    u8 pad_0x3cc[0x3d0 - 0x3cc];
    u32 field_0x3d0;
};

struct UnkStandOwner_l9b4de0 {
    u8 pad_0x0[0x44];
    f32 x;  // 0x44
    u8 pad_0x48[0x54 - 0x48];
    f32 y;  // 0x54
    u8 pad_0x58[0x64 - 0x58];
    f32 z;  // 0x64

    Vector3 Position() const { return Vector3(x, y, z); }
};

struct UnkStandState_ovb0103 {
    u8 pad_0x0[0x30];
    UnkStandOwner_l9b4de0* owner;        // 0x30
    UnkStandMovement_l9b4de0* movement;  // 0x38
};

struct UnkStandPlayer_l9b4de0 {
    u8 pad_0x0[0x200];
    UnkStandMovement_l9b4de0* movement;  // 0x200
};

struct UnkStandHolder_l9b4de0 {
    u8 pad_0x0[0x10];
    UnkStandPlayer_l9b4de0* player;  // 0x10
};

struct UnkStandManager_l9b4de0 {
    u8 pad_0x0[0x29a0];
    UnkStandHolder_l9b4de0* holder;  // 0x29a0
};

struct UnkStandHit_l9b4de0 {
    base::UnkRefPtrMember field_0x0{nullptr};
    base::UnkRefPtrMember field_0x8{nullptr};
    s32 field_0x10 = -1;
    Vector3 field_0x14{0.0f, 0.0f, 0.0f};
    Vector3 field_0x20{0.0f, 0.0f, 0.0f};
    Vector3 field_0x2c{0.0f, 0.0f, 0.0f};
    Vector3 field_0x38{0.0f, 0.0f, 0.0f};
};

inline void* AnimOf_l9b4de0(UnkStandMovement_l9b4de0* movement) {
    UnkStandAnim_l9b4de0* anim = movement->field_0x3c0;
    if (!anim)
        anim = movement->field_0x3b8;
    return anim ? anim->field_0x158 : nullptr;
}

// The id table's slots 0xaf8 and 0xb00 lie inside a gap of its placeholder layout.
inline const CStrId& StandId_l9b4de0(u32 index) {
    return *reinterpret_cast<const CStrId*>(GameManagerIdTable().pad_0xab0 + index * 8);
}

// Whether the track takes the movement to its end without hitting anything, and where that end is.
inline bool TrackEnd_l9b4de0(UnkStandMovement_l9b4de0* movement, const CStrId& track, void* anim,
                             const UnkStandState_ovb0103* self, const Vector3& position, Vector3& end) {
    const u64 key = track.data->Key();
    return fn_71009eaf78(reinterpret_cast<UnkSamusMovement_l9eaf78*>(movement), &key, anim,
                         self->movement->field_0x3d0, &position, &end);
}

// Whether the path to the target, less the movement's own offset, is clear.
inline bool PathClear_l9b4de0(UnkStandMovement_l9b4de0* movement, const Vector3& target, u32 value,
                              void* anim) {
    return fn_7100976c94(reinterpret_cast<UnkGrappleTarget*>(movement), &target, value, anim, true, 0.1f);
}

inline Vector3 Sum_l9b4de0(const Vector3& a, const Vector3& b) { return Vector3(a.x + b.x, a.y + b.y, a.z + b.z); }
inline Vector3 Less_l9b4de0(const Vector3& a, const UnkVec3_sm42& b) { return Vector3(a.x - b.x, a.y - b.y, a.z - b.z); }

u32 fn_71009b4de0(UnkStandState_ovb0103* self, bool* out) {
    UnkStandMovement_l9b4de0* movement = self->movement;
    const Vector3 velocity = movement->velocity;
    UnkStandManager_l9b4de0* manager = reinterpret_cast<UnkStandManager_l9b4de0*>(g_unk_7101d47310);
    UnkStandPlayer_l9b4de0* player = manager->holder ? manager->holder->player : nullptr;
    if (!player)
        return 0;

    UnkStandHit_l9b4de0 near_hit;
    UnkStandHit_l9b4de0 far_hit;
    Vector3 out_a(0.0f, 0.0f, 0.0f);
    Vector3 out_b(0.0f, 0.0f, 0.0f);
    Vector3 out_c(0.0f, 0.0f, 0.0f);
    void* player_anim = AnimOf_l9b4de0(player->movement);
    const Vector3 position = self->owner->Position();
    Vector3 end(0.0f, 0.0f, 0.0f);

    u32 kind;
    if (TrackEnd_l9b4de0(movement, StandId_l9b4de0(9), player_anim, self, position, end)) {
        kind = 1;
    } else {
        if (!TrackEnd_l9b4de0(self->movement, StandId_l9b4de0(10), player_anim, self, position, end))
            return 0;
        const f32 step = velocity.x * 40.0f;
        const Vector3 ahead(step, 63.5f, 0.0f);
        const Vector3 probe = Sum_l9b4de0(self->owner->Position(), ahead);
        if (!fn_71009eb240(reinterpret_cast<UnkHangMovement_l9a2a84*>(self->movement), probe, velocity, out_a, out_b,
                           out_c, &near_hit, &far_hit))
            return 0;
        kind = 2;
    }

    UnkStandMovement_l9b4de0* current = self->movement;
    void* anim = AnimOf_l9b4de0(self->movement);
    const f32 half_width = (self->owner->x - end.x) * 0.5f;
    bool clear;
    {
        const Vector3 target = Less_l9b4de0(end, fn_71009e83fc(reinterpret_cast<UnkSamusMovement_sm42*>(current)));
        clear = PathClear_l9b4de0(current, target, self->movement->field_0x3d0, anim);
    }
    if (!clear) {
        current = self->movement;
        const Vector3 half(half_width, 0.0f, 0.0f);
        const Vector3 target = Less_l9b4de0(end, fn_71009e83fc(reinterpret_cast<UnkSamusMovement_sm42*>(current)));
        const Vector3 middle = Sum_l9b4de0(target, half);
        if (!PathClear_l9b4de0(current, middle, self->movement->field_0x3c8, anim))
            return 0;
    }
    *out = true;
    return kind;
}
