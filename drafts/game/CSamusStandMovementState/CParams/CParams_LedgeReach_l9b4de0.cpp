// CSamusStandMovementState::CParams' unit: which way the player's animation lets Samus get ahead (1 straight,
// 2 after a probe in front of her), when the path there is clear. Names and layouts are placeholders.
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
};

struct UnkStandParams_l9b4de0 {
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

static inline void* AnimOf_l9b4de0(UnkStandMovement_l9b4de0* movement) {
    UnkStandAnim_l9b4de0* anim = movement->field_0x3c0;
    if (!anim)
        anim = movement->field_0x3b8;
    return anim ? anim->field_0x158 : nullptr;
}

// The id table's slots 0xaf8 and 0xb00 lie inside a gap of its placeholder layout.
static inline const CStrId& StandId_l9b4de0(u32 index) {
    return reinterpret_cast<const CStrId*>(GameManagerIdTable().pad_0xab0)[index];
}

// Whether the track in the id table's slot takes the movement to its end without hitting anything.
static inline bool TrackClear_l9b4de0(UnkStandParams_l9b4de0* self, UnkStandMovement_l9b4de0* movement, u32 index,
                                      void* anim, const Vector3& position, Vector3& end) {
    const u64 key = StandId_l9b4de0(index).data->Key();
    return fn_71009eaf78(reinterpret_cast<UnkSamusMovement_l9eaf78*>(movement), &key, anim,
                         self->movement->field_0x3d0, &position, &end);
}

s32 fn_71009b4de0(UnkStandParams_l9b4de0* self, bool* found) {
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
    const Vector3 position(self->owner->x, self->owner->y, self->owner->z);
    Vector3 end(0.0f, 0.0f, 0.0f);

    s32 result;
    if (TrackClear_l9b4de0(self, movement, 9, player_anim, position, end)) {
        result = 1;
    } else {
        if (!TrackClear_l9b4de0(self, self->movement, 10, player_anim, position, end))
            return 0;
        const Vector3 ahead(velocity.x * 40.0f, 63.5f, 0.0f);
        const Vector3 probe = Vector3(self->owner->x, self->owner->y, self->owner->z) + ahead;
        if (!fn_71009eb240(reinterpret_cast<UnkHangMovement_l9a2a84*>(self->movement), probe, velocity, out_a, out_b,
                           out_c, &near_hit, &far_hit))
            return 0;
        result = 2;
    }

    UnkStandMovement_l9b4de0* current = self->movement;
    void* anim = AnimOf_l9b4de0(current);
    const f32 end_x = end.x;
    const f32 start_x = self->owner->x;
    bool clear;
    {
        const UnkVec3_sm42 offset = fn_71009e83fc(reinterpret_cast<UnkSamusMovement_sm42*>(current));
        const Vector3 target(end.x - offset.x, end.y - offset.y, end.z - offset.z);
        clear = fn_7100976c94(reinterpret_cast<UnkGrappleTarget*>(current), &target, self->movement->field_0x3d0, anim,
                              true, 0.1f);
    }
    if (!clear) {
        const f32 half = (start_x - end_x) * 0.5f;
        current = self->movement;
        const UnkVec3_sm42 offset = fn_71009e83fc(reinterpret_cast<UnkSamusMovement_sm42*>(current));
        const Vector3 middle(half + (end.x - offset.x), end.y - offset.y + 0.0f, end.z - offset.z + 0.0f);
        if (!fn_7100976c94(reinterpret_cast<UnkGrappleTarget*>(current), &middle, self->movement->field_0x3c8, anim,
                           true, 0.1f))
            return 0;
    }
    *found = true;
    return result;
}
