#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Vector3.h"
#include "game/UnkCollisionPolygonList.h"
#include "game/UnkContactSink.h"
#include "game/UnkTU2509.h"
#include "game/UnkVec3fOps.h"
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
    UnkContactHit(const UnkContactHit& o)
        : id(o.id), pos(o.pos), field_0x10(o.field_0x10), field_0x1c(o.field_0x1c), field_0x28(o.field_0x28),
          flags(o.flags) {}
};
static_assert(sizeof(UnkContactHit) == 0x30, "UnkContactHit layout");

// A block given to fn_7100d63870, fn_7100d63c74 and fn_7100d64088: an offset, flags, a collection's polygons and
// a sink.
struct UnkSinkHolder_7101aa8870 {  // vtable g_unk_7101aa8870
    const void* vtable;
    base::math::Vector3 offset;
    u16 flags;
    const void* polygons;
    UnkContactSink* sink;

    UnkSinkHolder_7101aa8870(const base::math::Vector3& o, u16 f, const void* p, UnkContactSink* s)
        : vtable(g_unk_7101aa8870 + 0x10), offset(o), flags(f), polygons(p), sink(s) {}

    // Gives the sink a hit at `at`, moved by the offset and up by half the polygon's height; 1 without a sink.
    UnkColliderResult Report(s32 id, const base::math::Vector3& at, const UnkCollisionPolygon& poly) {
        if (sink) {
            return sink->vf_0x10(
                UnkContactHit(id, at + offset + base::math::Vector3(0.0f, 0.0f, poly.height * 0.5f)));
        }
        UnkColliderResult result;
        result.bits = 1;
        return result;
    }
};
