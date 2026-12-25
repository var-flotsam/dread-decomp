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

    UnkHitSettings_ld4a138(s32 kind_, Vector3 origin_, Vector3 direction_, Vector3 normal_, u32 field_0x28_,
                           u32 flags_)
        : kind(kind_),
          origin(origin_),
          direction(direction_),
          normal(normal_),
          field_0x28(field_0x28_),
          flags(flags_) {}
};

struct UnkHitLink_ld4a138 {
    u8 pad_0x0[0x10];
    UnkWeakTarget* target;  // 0x10
};

struct UnkHit_ld4a138 {
    UnkHitLink_ld4a138* other;        // 0x0
    UnkHitLink_ld4a138* owner;        // 0x8
    UnkHitSettings_ld4a138 settings;  // 0x10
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
inline Vector3 Direction(const UnkHitSettings_ld4a138* in, u32* flags) {
    Vector3 direction = in->direction;
    *flags = in->flags;
    if (in->flags & 0x10) {
        direction = in->normal;
        *flags |= 0x20;
    }
    return Vector3(direction.x, direction.y, direction.z);
}

UnkRequest_ld4a138 fn_7100d4a138(UnkNoArg, const UnkHit_ld4a138* hit) {
    const UnkHitSettings_ld4a138& in = hit->settings;
    const Vector3 origin = in.origin;
    const f32 direction_x = in.direction.x;
    Vector3 normal = in.normal;
    const u32 field_0x28 = in.field_0x28;
    u32 flags;
    const Vector3 direction = Direction(&in, &flags);
    if (in.flags & 0x20) {
        normal = Vector3(direction_x, in.direction.y, in.direction.z);
        flags |= 0x10;
    }
    UnkHitSettings_ld4a138 settings(-1, origin, direction, normal, field_0x28, (in.flags & 0x200) | flags);
    if (in.flags & 1) {
        settings.flags |= 1;
        settings.kind = in.kind;
    }
    return UnkRequest_ld4a138(hit->owner ? hit->owner->target : nullptr, settings,
                              hit->other ? hit->other->target : nullptr);
}
