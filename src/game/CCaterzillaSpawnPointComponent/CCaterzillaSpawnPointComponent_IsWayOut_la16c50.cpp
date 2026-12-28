// CCaterzillaSpawnPointComponent unit (tools/tu_map.py unit 1527): whether the segment's actor (the
// linked one when there is a next segment, else the owner) lies within 70 units of `pos` and faces a
// usable way out (column 2 of its transform, or column 1 for the "spawnpointcaterzilla..." actors);
// stores the distance when it does.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/Matrix44.h"
#include "base/CountedRef.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "game/CCaterzillaSpawnPointComponent.h"
#include "game/UnkTU341.h"
#include "game/UnkTU55.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;
using base::math::CVector2D;
using base::math::CVector3D;

struct UnkCaterzillaActor_ovb0054 {
    u8 pad_0x0[0x44];
    f32 x;  // 0x44
    u8 pad_0x48[0xc];
    f32 y;  // 0x54
    u8 pad_0x58[0xc];
    f32 z;  // 0x64
};

struct UnkCaterzillaTargetRef_ovb0054 {
    u8 pad_0x0[0x10];
    UnkCaterzillaActor_ovb0054* actor;  // 0x10
};

// A counted reference to the actor's weak handle (a base::CountedRef).
struct UnkTargetHandle_la16c50 {
    UnkCaterzillaTargetRef_ovb0054* ptr;
};

// The segment's link to the actor it follows, resolved from the reflected property on first use.
struct UnkSegmentLink_la16c50 {
    u8 pad_0x0[0x8];
    u8 property[0x28];  // 0x8, a reflected property naming the actor
    u32 state;          // 0x30
    u8 pad_0x34[0x4];
    UnkTargetHandle_la16c50 target;  // 0x38

    UnkCaterzillaTargetRef_ovb0054* Target() {
        if (state == 1) {
            {
                UnkRefPtr ref = fn_710023b580(property);
                fn_7100234f78(reinterpret_cast<base::CountedRef*>(&target),
                              reinterpret_cast<const base::CountedRef*>(&ref));
            }
            state = 2;
        }
        return target.ptr;
    }
};

struct UnkNameHolder_b0161 {
    CStrId id;
};

// The actor seen as its transform (at +0x38; its translation is the x, y, z above).
struct UnkCaterzillaBody_la16c50 {
    u8 pad_0x0[0x38];
    base::math::Matrix44 transform;  // 0x38
};

// The component's owner: an actor of a more derived kind than the linked ones.
struct UnkCaterzillaOwner_la16c50 : UnkCaterzillaActor_ovb0054 {};

struct UnkCaterzillaSegment_la16c50 {
    u8 pad_0x0[0x30];
    UnkCaterzillaOwner_la16c50* owner;  // 0x30
    u8 pad_0x38[0x3e0 - 0x38];
    UnkSegmentLink_la16c50 link;  // 0x3e0
    UnkCaterzillaSegment_la16c50* next;  // 0x420

    // The linked actor.
    UnkCaterzillaActor_ovb0054* LinkedActor() {
        UnkCaterzillaTargetRef_ovb0054* target = link.Target();
        return target ? target->actor : nullptr;
    }
};
static_assert(__builtin_offsetof(UnkCaterzillaSegment_la16c50, next) == 0x420, "segment layout");

static inline const base::math::Matrix44& TransformOf(UnkCaterzillaActor_ovb0054* actor) {
    return fn_710002614c(&reinterpret_cast<UnkCaterzillaBody_la16c50*>(actor)->transform);
}

static inline CVector3D Vector(f32 x, f32 y, f32 z) {
    CVector3D v;
    v.x = x;
    v.y = y;
    v.z = z;
    return v;
}

// A point or direction of the level, flattened to the 2D plane.
static inline CVector2D Flatten(f32 x, f32 y, f32 z) {
    CVector3D v = Vector(x, y, z);
    CVector2D out;
    fn_710007b430(&out, &v);
    return out;
}

static inline CVector2D PositionOf(const UnkCaterzillaActor_ovb0054* actor) {
    return Flatten(actor->x, actor->y, actor->z);
}

// The same, assigned to an existing vector.
static inline void AssignFlat(CVector2D* out, f32 x, f32 y, f32 z) {
    CVector3D v = Vector(x, y, z);
    fn_710007b444(out, reinterpret_cast<const UnkVec3*>(&v));
}

static inline f32 Distance(const CVector2D& a, const CVector2D& b) {
    f32 dx = a.x - b.x;
    f32 dy = a.y - b.y;
    return sqrtf(dx * dx + dy * dy);
}

// Whether the id names `name`, counting the read.
static inline bool IsNamed(const CStrId& id, const CRntString& name) {
    ++id.data->reads;
    return id.data->Key() == name.key;
}

static inline bool Near(f32 value, f32 target) {
    return value - 0.001f <= target && value + 0.001f >= target;
}

static inline f32 Dot(CVector2D a, CVector2D b) {
    return a.x * b.x + a.y * b.y;
}

// How far the way out points along `forward` and along `side`.
static inline void ProjectWayOut(UnkCaterzillaSegment_la16c50* self, const CVector2D& forward, const CVector2D& side,
                                 f32& along_forward, f32& along_side) {
    CVector2D dir;
    dir.x = 0.0f;
    dir.y = 0.0f;
    if (self->next) {
        const base::math::Matrix44& m = TransformOf(self->LinkedActor());
        dir = Flatten(m.m[2], m.m[6], m.m[10]);
        CStrId name = fn_7100232fcc(self->LinkedActor())->id;
        if (IsNamed(name, CRntString("spawnpointcaterzilla")) ||
            IsNamed(name, CRntString("spawnpointcaterzillametallic"))) {
            const base::math::Matrix44& n = TransformOf(self->LinkedActor());
            dir = Flatten(n.m[1], n.m[5], n.m[9]);
        }
    } else {
        const base::math::Matrix44& m = TransformOf(self->owner);
        AssignFlat(&dir, m.m[2], m.m[6], m.m[10]);
        CStrId name = fn_7100232fcc(self->owner)->id;
        if (IsNamed(name, CRntString("spawnpointcaterzilla")) ||
            IsNamed(name, CRntString("spawnpointcaterzillametallic"))) {
            const base::math::Matrix44& n = TransformOf(self->owner);
            AssignFlat(&dir, n.m[1], n.m[5], n.m[9]);
        }
    }
    along_forward = Dot(dir, forward);
    along_side = Dot(dir, side);
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
bool fn_7100a16c50(UnkCaterzillaSpawn_l3f78cc* spawn, UnkPlanar_l3f78cc pos, UnkPlanar_l3f78cc forward,
                   UnkPlanar_l3f78cc side, f32* out_distance) {
    auto* self = reinterpret_cast<UnkCaterzillaSegment_la16c50*>(spawn);
    f32 distance = Distance(pos, self->next ? PositionOf(self->LinkedActor()) : PositionOf(self->owner));
    if (!(distance < 70.0f))
        return false;

    f32 along_forward, along_side;
    ProjectWayOut(self, forward, side, along_forward, along_side);
    if (Near(along_side, -1.0f))
        return false;
    if (along_forward < 0.0f || Near(along_forward, 0.0f)) {
        *out_distance = distance;
        return true;
    }
    return false;
}
