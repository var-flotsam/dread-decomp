#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Vector3.h"
#include "game/logic/collision/UnkColliderResult.h"
#include "types.h"

// What UnkContactSink takes at slot 0x10: an id, a position, two more vectors, a word and flags.
struct UnkContactHit {
    s32 id;
    base::math::Vector3 pos;
    base::math::Vector3 field_0x10;
    base::math::Vector3 field_0x1c;
    u32 field_0x28;
    u32 flags;

    UnkContactHit(s32 id_, const base::math::Vector3& pos_)
        : id(id_), pos(pos_), field_0x10(0.0f, 0.0f, 0.0f), field_0x1c(0.0f, 0.0f, 0.0f), field_0x28(0), flags(0x39) {}
    UnkContactHit(s32 id_, const base::math::Vector3& pos_, const base::math::Vector3& a,
                  const base::math::Vector3& b, u32 value, u32 flags_)
        : id(id_), pos(pos_), field_0x10(a), field_0x1c(b), field_0x28(value), flags(flags_) {}
    UnkContactHit(const UnkContactHit& o)
        : id(o.id), pos(o.pos), field_0x10(o.field_0x10), field_0x1c(o.field_0x1c), field_0x28(o.field_0x28),
          flags(o.flags) {}
};
static_assert(sizeof(UnkContactHit) == 0x30, "UnkContactHit layout");

struct UnkContactSink {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual UnkColliderResult vf_0x10(const UnkContactHit& hit);
};
