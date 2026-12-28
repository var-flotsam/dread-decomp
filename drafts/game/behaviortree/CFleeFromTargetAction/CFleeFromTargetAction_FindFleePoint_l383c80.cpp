// behaviortree::CFleeFromTargetAction's unit: picks the point to flee to and which way to move and face there
// from the end of the owner's walkable limits it is at.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/spatial/UnkPolygon2D.h"
#include "game/CAnimationComponent.h"
#include "game/CEnemyMovement.h"
#include "game/UnkMotionRule.h"
#include "game/UnkPolygonEdgeQuery.h"
#include "game/UnkStruct_71007142e8.h"
#include "game/UnkTU1141.h"
#include "game/UnkTU1728.h"
#include "game/UnkTU2702.h"
#include "game/UnkTimeline.h"
#include "game/behaviortree/CFleeFromTargetAction.h"
#include "game/behaviortree/CSetAnimDependsOnDirAction.h"
#include "game_s2/UnkParams.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;
using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;
using base::reflection::ReflectedObject;

struct UnkPatrolAI_l388fac;
bool fn_71010fcd04(UnkPatrolAI_l388fac* ai, s32* state, const u32* flags, Vector3* point, f32 radius);

// A point of the limits fn_71010fc864 reports (zero unless set).
struct UnkBigFistLimit_ovb0050 {
    f32 x, y, z;
    UnkBigFistLimit_ovb0050() : x(0.0f), y(0.0f), z(0.0f) {}
};

// The kind of limits asked for (an 8-byte slot).
struct UnkBigFistKind_ovb0050 {
    u32 value;
    u32 unk_0x4;
};

struct UnkFleeMovement_l383c80 {
    u8 pad_0x0[0x70];
    Vector3 direction;  // 0x70
};

struct UnkFleeOwner_l383c80 {
    u8 pad_0x0[0x44];
    f32 x;  // 0x44
    u8 pad_0x48[0xc];
    f32 y;  // 0x54
    u8 pad_0x58[0xc];
    f32 z;  // 0x64
    u8 pad_0x68[0x218 - 0x68];
    UnkFleeMovement_l383c80* movement;  // 0x218
    UnkStruct_7101176ea8* animations;   // 0x220
    u8 pad_0x228[0x240 - 0x228];
    ReflectedObject* ai;  // 0x240
    u8 pad_0x248[0x37c - 0x248];
    f32 radius;  // 0x37c

    Vector3 Position() const { return Vector3(x, y, z); }
};
static_assert(__builtin_offsetof(UnkFleeOwner_l383c80, radius) == 0x37c, "layout");

// An AI component's walkable outline.
struct UnkFleeAI_l383c80 {
    u8 pad_0x0[0x68];
    UnkPolygon2D outline;  // 0x68
};

struct UnkFleeAction_l383c80 {
    u8 pad_0x0[0x18];
    UnkFleeOwner_l383c80* owner;  // 0x18
    u8 pad_0x20[0x10];
    UnkPatrolAI_l388fac* ai;  // 0x30
    void* navigation;         // 0x38
    u8 pad_0x40[0x8];
    s32 state;        // 0x48
    s32 other_state;  // 0x4c, 0x7fffffff for none
    u8 pad_0x50[0x30];
    CStrId animation;  // 0x80
    u8 pad_0x88[2];
    bool turning;  // 0x8a
    bool pushed;   // 0x8b
};
static_assert(__builtin_offsetof(UnkFleeAction_l383c80, pushed) == 0x8b, "layout");

// A direction that may be unset: three floats and a flag, cleared as 13 bytes.
struct UnkOptDir_l383c80 {
    Vector3 value;
    bool set;

    void Clear() { __builtin_memset(this, 0, 13); }
};

// The kind-5 block with its direction at +0x8.
struct UnkDirParams_l383c80 {
    void** vtable;
    UnkOptDir_l383c80 dir;
    u32 field_0x18;
    u8 field_0x1c;
    u8 pad_0x1d[3];
    u8 field_0x20[16];
    u8 field_0x30;
    u8 pad_0x31[3];
    u32 field_0x34;
    u8 pad_0x38;
    u8 field_0x39;
    u8 field_0x3a;
    u8 field_0x3b;
    u8 pad_0x3c;
    u8 field_0x3d;
};

// The block handed to the owner's movement, with its direction at +0x18.
struct UnkMoveParams_l383c80 {
    void** vtable;
    u8 pad_0x8[4];
    u8 field_0xc;
    u8 pad_0xd[7];
    u8 field_0x14;
    u8 pad_0x15[3];
    UnkOptDir_l383c80 dir;
    u8 field_0x28[13];
    u8 pad_0x35[3];
    u32 field_0x38;
    u8 pad_0x3c;
    u8 field_0x3d;
    u8 field_0x3e;
    u8 field_0x3f;
    u8 pad_0x40;
    u8 field_0x41;
    u8 pad_0x42[2];
    u8 field_0x44[13];
    u8 field_0x51;
    u8 field_0x52;
};

extern "C" int __cxa_guard_acquire(u64* guard);
extern "C" void __cxa_guard_release(u64* guard);
extern UnkFlags_71007142e8 g_unk_71726a4330;  // every motion part, built on first use
extern u64 g_unk_71726a4338;                  // its guard

// UnkFlagsAll_71007142e8() with its guard named, so that it can be told from the empty set's.
inline const UnkFlags_71007142e8& AllParts_l383c80() {
    if (__builtin_expect(!(__atomic_load_n(reinterpret_cast<u8*>(&g_unk_71726a4338), __ATOMIC_ACQUIRE) & 1), 0)) {
        if (__cxa_guard_acquire(&g_unk_71726a4338)) {
            g_unk_71726a4330.bits = ~UnkFlagsNone_71007142e8().bits & 7;
            __cxa_guard_release(&g_unk_71726a4338);
        }
    }
    return g_unk_71726a4330;
}

static inline void Project(CVector2D* out, const Vector3& v) {
    fn_710007b430(out, reinterpret_cast<const CVector3D*>(&v));
}

static inline bool UnkInRange(f32 value, f32 center, f32 margin) {
    return center - margin <= value && center + margin >= value;
}

// Whether each component of `value` lies within `margin` of `center`'s.
static inline bool UnkIsAt(const Vector3& center, const Vector3& value, f32 margin) {
    if (!UnkInRange(value.x, center.x, margin))
        return false;
    if (!UnkInRange(value.y, center.y, margin))
        return false;
    return UnkInRange(value.z, center.z, margin);
}

static inline const Vector3& AsVector(const UnkBigFistLimit_ovb0050& limit) {
    return reinterpret_cast<const Vector3&>(limit);
}

static inline u32 EdgeCount(const UnkPolygon2D* p) { return p->count - (!p->closed & (p->count != 0)); }

// The segment's unit direction, or zero for a segment without length.
static inline Vector3 Direction(const UnkSegment2D& segment) {
    CVector2D d = {segment.end.x - segment.start.x, segment.end.y - segment.start.y};
    f32 length = sqrtf(d.x * d.x + d.y * d.y);
    if (length != 0.0f) {
        f32 inv = 1.0f / length;
        d.x *= inv;
        d.y *= inv;
    }
    return Vector3(d.x, d.y, 0.0f);
}

static inline void SetStart(UnkSegment2D& segment, const Vector3& point) {
    CVector2D p;
    Project(&p, point);
    segment.start.x = p.x;
    segment.start.y = p.y;
    segment.field_0x10 = -1.0f;
}

static inline void SetEnd(UnkSegment2D& segment, const Vector3& point) {
    CVector2D p;
    Project(&p, point);
    segment.end.x = p.x;
    segment.end.y = p.y;
    segment.field_0x10 = -1.0f;
}

static inline bool FindPoint(UnkFleeAction_l383c80* self, s32* state, Vector3* point) {
    u32 flags = 2;
    return fn_71010fcd04(self->ai, state, &flags, point, 0.0f);
}

static inline bool HasAnimation(UnkFleeAction_l383c80* self) {
    CRntString name(g_empty_text);
    self->animation.Text();
    self->animation.Text();
    return self->animation.data->string.key != name.key;
}

// How far the timeline's motion moves over its whole length.
static inline f32 MotionDistance(UnkTimeline* timeline, UnkStruct_71007142e8& motion) {
    fn_71007142e8(&motion);
    UnkMotionTracks* tracks = timeline->tracks;
    UnkFlags_71007142e8 flags = AllParts_l383c80();
    fn_7100b8b3bc(timeline, &motion, tracks, &flags.bits, 0.0f, timeline->frame_count);
    return motion.xform.m[2][3];
}

static inline ReflectedObject* CastAI(ReflectedObject* object) {
    return fn_710009d50c(object->refl_GetDynamicClass(), fn_71010f6b50()) ? object : nullptr;
}

// Works the flee point out from the edge of the AI's outline nearest the owner and the walkable limits it is at,
// moving it by the animation's motion if the action is pushed, and turns the owner there.
static inline void Flee(UnkFleeAction_l383c80* self, Vector3* pos, bool* out, bool* in) {
    if (!HasAnimation(self))
        return;
    if (!self->owner || !self->owner->animations)
        return;
    UnkTimeline* timeline = static_cast<UnkTimeline*>(
        fn_7101176d34(self->owner->animations, reinterpret_cast<void*>(self->animation.data->string.key)));
    if (!timeline)
        return;
    UnkStruct_71007142e8 motion;
    f32 distance = MotionDistance(timeline, motion);

    UnkFleeAI_l383c80* ai = reinterpret_cast<UnkFleeAI_l383c80*>(CastAI(self->owner->ai));
    if (EdgeCount(&ai->outline) == 0)
        return;

    // The outline's edge nearest the owner.
    s32 edge = -1;
    f32 t = -1.0f;
    CVector2D closest = {0.0f, 0.0f};
    f32 nearest = -1.0f;
    {
        CVector2D point;
        Project(&point, self->owner->Position());
        fn_7100117ba0(&ai->outline, &point, &edge, &t, &closest, &nearest, false, nullptr, nullptr);
    }
    u32 index = edge;
    const UnkPolygonVertex* vertices = ai->outline.vertices;
    UnkSegment2D segment(vertices[index].pos, (ai->outline.count - 1 == index ? vertices : &vertices[index + 1])->pos);

    // At the far limit it moves back along the edge, at the near one forward.
    UnkBigFistLimit_ovb0050 min;
    UnkBigFistLimit_ovb0050 max;
    {
        ReflectedObject* component = self->owner->ai;
        UnkBigFistKind_ovb0050 kind;
        kind.value = 2;
        fn_71010fc864(reinterpret_cast<UnkBigFistAI3_ovb0050*>(component), &kind, &min, &max);
    }
    Vector3 push(0.0f, 0.0f, 0.0f);
    Vector3 facing(0.0f, 0.0f, 0.0f);
    f32 radius = self->owner->radius;
    if (UnkIsAt(AsVector(max), *pos, radius)) {
        const Vector3 back = Direction(segment);
        const Vector3 ahead = Direction(segment);
        push = Vector3(-back.x, -back.y, 0.0f);
        facing = Vector3(ahead.x, ahead.y, 0.0f);
    } else if (UnkIsAt(AsVector(min), *pos, radius)) {
        const Vector3 back = Direction(segment);
        const Vector3 ahead = Direction(segment);
        push = back;
        facing = Vector3(-ahead.x, -ahead.y, 0.0f);
    }

    Vector3 old = *pos;
    if (self->pushed) {
        const Vector3 step(distance * push.x, distance * push.y, distance * push.z);
        *pos = Vector3(step.x + pos->x, step.y + pos->y, step.z + pos->z);
    }

    // The stretch from the old point to the new one, running the way the edge does.
    UnkSegment2D stretch;
    stretch.start.x = 0.0f;
    stretch.start.y = 0.0f;
    stretch.end.x = 0.0f;
    stretch.end.y = 0.0f;
    stretch.field_0x10 = -1.0f;
    radius = self->owner->radius;
    if (UnkIsAt(AsVector(max), *pos, radius)) {
        SetStart(stretch, *pos);
        SetEnd(stretch, old);
    } else if (UnkIsAt(AsVector(min), *pos, radius)) {
        SetStart(stretch, old);
        SetEnd(stretch, *pos);
    }

    if (self->turning) {
        UnkFleeMovement_l383c80* movement = self->owner->movement;
        CVector2D here;
        Project(&here, self->owner->Position());
        if (movement && fn_71010cc3a4(movement) == 1 && UnkIsAt(self->owner->Position(), old, 1.0f)) {
            UnkDirParams_l383c80 params;
            params.field_0x30 = 0;
            __builtin_memset(params.field_0x20, 0, 16);
            params.vtable = g_unk_7101a25b10 + 2;
            params.dir.Clear();
            params.field_0x34 = 5;
            params.field_0x39 = 0;
            params.field_0x3d = 0;
            params.field_0x18 = 0;
            params.field_0x1c = 1;
            params.field_0x3a = 1;
            params.field_0x3b = 1;
            params.dir.value = facing;
            params.dir.set = true;
            fn_71006f4b0c(self->navigation, &params, 1);

            UnkMoveParams_l383c80 move;
            move.field_0xc = 0;
            move.field_0x14 = 0;
            move.dir.Clear();
            __builtin_memset(move.field_0x28, 0, 13);
            move.vtable = g_unk_7101a24db8 + 2;
            move.field_0x3d = 0;
            move.field_0x3f = 0;
            move.field_0x41 = 0;
            move.field_0x52 = 0;
            __builtin_memset(move.field_0x44, 0, 13);
            move.field_0x38 = 1;
            move.dir.value = facing;
            move.dir.set = true;
            fn_71010c7e6c(reinterpret_cast<UnkEffectSink*>(movement), &move, 0);

            if (!(UnkInRange(0.0f, facing.x, 0.001f) && UnkInRange(0.0f, facing.y, 0.001f) &&
                  UnkInRange(0.0f, facing.z, 0.001f)))
                movement->direction = facing;
            *out = true;
        }
        if (fn_7100125c64(&stretch, &here, false, 1.0f)) {
            *pos = old;
            *in = false;
        }
    }
}

// NON_MATCHING(minor): two float registers are swapped in the y and z range compares.
bool fn_7100383c80(UnkFleeFromTarget_l3849ec* action, CVector3D* position, bool* out, bool* in) {
    UnkFleeAction_l383c80* self = reinterpret_cast<UnkFleeAction_l383c80*>(action);
    Vector3* pos = reinterpret_cast<Vector3*>(position);
    if (!self->ai)
        return false;
    if (!FindPoint(self, &self->state, pos)) {
        if (self->other_state == 0x7fffffff || self->other_state == self->state ||
            !FindPoint(self, &self->other_state, pos))
            return false;
    }
    Flee(self, pos, out, in);
    return true;
}
