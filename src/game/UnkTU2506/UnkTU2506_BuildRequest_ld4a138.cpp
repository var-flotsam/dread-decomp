// Unit 2506: builds a request (fn_71006d4d4c) from a hit's settings, with the direction and the normal each
// taken from the other one where the flags say that only that one is there.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkNoArg.h"
#include "base/math/Vector3.h"
#include "game/CTakumakuAIComponent.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::math::Vector3;

// The settings of a hit, as fn_71006d4d4c copies them.
struct UnkHitSettings_ld4a138 {
    s32 kind;
    Vector3 origin;     // 0x4
    Vector3 direction;  // 0x10
    Vector3 normal;     // 0x1c
    u32 field_0x28;
    u32 flags;
};

struct UnkHitLink_ld4a138 {
    u8 pad_0x0[0x10];
    UnkWeakTarget* target;  // 0x10
};

struct UnkHit_ld4a138 {
    UnkHitLink_ld4a138* other;  // 0x0
    UnkHitLink_ld4a138* owner;  // 0x8
    s32 kind;                   // 0x10; from here on the settings' members
    Vector3 origin;             // 0x14
    Vector3 direction;          // 0x20
    Vector3 normal;             // 0x2c
    u32 field_0x38;
    u32 flags;                  // 0x3c
};

// What fn_71006d4d4c builds: weak references to the two objects, and the settings.
struct UnkRequest_ld4a138 {
    WeakHandle* owner;
    WeakHandle* other;
    u8 settings[0x30];
    u32 field_0x40;

    UnkRequest_ld4a138(UnkWeakTarget* owner_, const UnkHitSettings_ld4a138& settings_, UnkWeakTarget* other_) {
        fn_71006d4d4c(reinterpret_cast<UnkTakumakuRequest*>(this), owner_,
                      reinterpret_cast<const UnkTakumakuSettings*>(&settings_), other_);
    }
};

// The hit's direction and its flags; its normal, with the direction marked too, when it has only that one.
inline Vector3 Direction(const UnkHit_ld4a138* hit, u32* flags) {
    Vector3 direction = hit->direction;
    *flags = hit->flags;
    if (hit->flags & 0x10) {
        direction = hit->normal;
        *flags |= 0x20;
    }
    return Vector3(direction.x, direction.y, direction.z);
}

// NON_MATCHING(minor): register allocation only: the normal's y, field_0x28 and the flags take turns in w12, w13 and w14.
UnkRequest_ld4a138 fn_7100d4a138(UnkNoArg, const UnkHit_ld4a138* hit) {
    const Vector3 origin = hit->origin;
    Vector3 normal = hit->normal;
    const u32 field_0x38 = hit->field_0x38;
    u32 flags;
    const Vector3 direction = Direction(hit, &flags);
    if (hit->flags & 0x20) {
        flags |= 0x10;
        normal = hit->direction;
    }

    UnkHitSettings_ld4a138 settings;
    settings.flags = flags;
    if (hit->flags & 0x200)
        settings.flags |= 0x200;
    settings.kind = -1;
    settings.origin = origin;
    settings.direction = direction;
    settings.normal = normal;
    settings.field_0x28 = field_0x38;
    if (hit->flags & 1) {
        settings.kind = hit->kind;
        settings.flags |= 1;
    }
    return UnkRequest_ld4a138(hit->owner ? hit->owner->target : nullptr, settings,
                              hit->other ? hit->other->target : nullptr);
}
