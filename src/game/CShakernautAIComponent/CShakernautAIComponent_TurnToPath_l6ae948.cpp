// CShakernautAIComponent unit (tools/tu_map.py): once per turn, when the animation that plays may still turn the
// Shakernaut and its motion ends near the end of the path it stands at, turns the movement round and sends the
// navigation to the path's other end.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CStrId.h"
#include "base/math/IsNear.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAnimationComponent.h"
#include "game/CEnemyMovement.h"
#include "game/UnkActor.h"
#include "game/UnkMotionRule.h"
#include "game/UnkStoredReflValue.h"
#include "game/UnkStruct_71007142e8.h"
#include "game/UnkTU1134.h"
#include "game/UnkTU1141.h"
#include "game/UnkTU1728.h"
#include "game/UnkTU2702.h"
#include "game/UnkTimeline.h"
#include "game/UnkTimelineRun.h"
#include "game/behaviortree/CSetAnimDependsOnDirAction.h"
#include "game_s2/UnkParams.h"
#include "types.h"

using base::math::Vector3;
using base::reflection::CType;
using base::reflection::UnkReflValue;

struct UnkShakernautAI_sna;

extern void* g_unk_7101a25b60[];

// An end of the path (fn_71010fc864): a point.
struct UnkBigFistLimit_ovb0050 {
    f32 x, y, z;
    UnkBigFistLimit_ovb0050() : x(0.0f), y(0.0f), z(0.0f) {}
};

// The kind of limits asked for (an 8-byte slot).
struct UnkBigFistKind_ovb0050 {
    u32 value;
    u32 unk_0x4;
};

// One of the two ends, copied out component by component.
struct UnkPathPoint_l6ae948 {
    f32 x, y, z;
    UnkPathPoint_l6ae948(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
    UnkPathPoint_l6ae948(const UnkPathPoint_l6ae948& o) : x(o.x), y(o.y), z(o.z) {}
};

// A direction that may be unset: its value and flag.
struct UnkOptVec3Data_l6ae948 {
    Vector3 value;
    bool set;

    void Set(const Vector3& v) {
        value = v;
        set = true;
    }
};

// The optional wrapper: constructing it clears the value and the flag (up to the flag, 13 bytes).
struct UnkOptVec3_l6ae948 : UnkOptVec3Data_l6ae948 {
    UnkOptVec3_l6ae948() : UnkOptVec3Data_l6ae948() {}
};

// The block handed to the movement (fn_71010c7e6c) to turn it.
struct UnkMoveParamsHead_l6ae948 {
    void** vtable;
    f32 field_0x8;
    bool field_0xc;
    u8 pad_0xd[7];
    bool field_0x14;
    UnkOptVec3_l6ae948 dir;  // 0x18
    UnkOptVec3_l6ae948 field_0x28;
    u32 kind;  // 0x38
    u8 pad_0x3c;
    bool field_0x3d;
    u8 pad_0x3e;
    bool field_0x3f;
    u8 pad_0x40;
    bool field_0x41;
    u8 pad_0x42[2];

    UnkMoveParamsHead_l6ae948() : field_0xc(false), field_0x14(false), dir(), field_0x28() {}
};

// The whole block: another optional vector follows the head at +0x44, and the flags after it use its tail padding.
struct UnkMoveParams_l6ae948 : UnkMoveParamsHead_l6ae948, UnkOptVec3Data_l6ae948 {
    u8 pad_0x51;
    bool field_0x52;

    UnkMoveParams_l6ae948() {
        vtable = g_unk_7101a24db8 + 2;
        field_0x3d = false;
        field_0x3f = false;
        field_0x41 = false;
        field_0x52 = false;
        new (static_cast<UnkOptVec3Data_l6ae948*>(this)) UnkOptVec3_l6ae948();
        kind = 1;
    }
};
static_assert(__builtin_offsetof(UnkMoveParams_l6ae948, field_0x52) == 0x52, "layout");

// A request's option: a value and whether it was given.
template <class T>
struct UnkGotoOption_l6ae948 {
    T value;
    bool set;

    void Clear() { set = false; }
    void Set(const T& v) {
        value = v;
        set = true;
    }
};

struct UnkGotoDirection_l6ae948 {
    f32 x;
    f32 y;
    f32 z;

    void Clear() { x = y = z = 0.0f; }
};

struct UnkGotoCallback_l6ae948 {
    void* context;
    void* function;

    UnkGotoCallback_l6ae948() : context(nullptr), function(nullptr) {}
};

struct UnkGotoRequestBase_l6ae948 {
    void** vtable;
    UnkGotoOption_l6ae948<UnkGotoDirection_l6ae948> direction;  // 0x8
    UnkGotoOption_l6ae948<f32> field_0x18;
    UnkGotoCallback_l6ae948 callback;  // 0x20
    bool has_callback;                 // 0x30
    u32 kind;                          // 0x34

    explicit UnkGotoRequestBase_l6ae948(void** vtable_) {
        field_0x18.Clear();
        direction.value.Clear();
        direction.Clear();
        callback = UnkGotoCallback_l6ae948();
        has_callback = false;
        vtable = vtable_;
    }
};

// The request to go to a point (kind 1), handed to fn_71006f4b0c.
struct UnkGotoRequest_l6ae948 : UnkGotoRequestBase_l6ae948 {
    f32 field_0x38;
    bool has_field_0x38;  // 0x3c
    bool field_0x3d;
    bool has_field_0x3d;
    bool field_0x3f;
    bool has_field_0x3f;
    UnkGotoCallback_l6ae948 field_0x48;
    bool has_field_0x48;  // 0x58
    u8 pad_0x59[0xf];
    bool has_field_0x60;  // 0x68
    bool field_0x69;
    bool has_field_0x69;
    UnkGotoOption_l6ae948<UnkStoredReflValue> target;  // 0x70

    UnkGotoRequest_l6ae948()
        : UnkGotoRequestBase_l6ae948(g_unk_7101a25b38 + 2), has_field_0x38(false), has_field_0x3d(false),
          has_field_0x3f(false), has_field_0x48(false), has_field_0x60(false), has_field_0x69(false) {
        target.Clear();
        kind = 1;
    }
    ~UnkGotoRequest_l6ae948() {
        vtable = g_unk_7101a25b38 + 2;
        fn_71000a1c60(&target.value);
    }
};
static_assert(sizeof(UnkGotoRequest_l6ae948) == 0x90, "layout");

// CAIGotoPointNavigationState::SPointTarget: a point to go to.
struct UnkPointTarget_l6ae948 {
    void** vtable;
    UnkPathPoint_l6ae948 point;

    explicit UnkPointTarget_l6ae948(const UnkPathPoint_l6ae948& p) : vtable(g_unk_7101a25b60 + 2), point(p) {}
};

// A span of the timeline's CCharClassIgnoreTurnTrack track.
struct UnkTrackSpan_l6ae948 {
    u8 pad_0x0[0x10];
    f32 start;  // 0x10
    f32 end;    // 0x14
};

// The movement: the way it last went, the side it is on and where it is.
struct UnkShakernautMovement_l6ae948 {
    void** vtable;
    u8 pad_0x8[0x68];
    Vector3 last_dir;  // 0x70
    u8 pad_0x7c[0x971 - 0x7c];
    u8 field_0x971;
    u8 pad_0x972[2];
    f32 x;  // 0x974
    f32 y;  // 0x978
    u8 pad_0x97c[0xa0c - 0x97c];
    u8 field_0xa0c;

    bool IsReversed() const { return (field_0xa0c != 0) ^ (field_0x971 != 0); }
    Vector3 Direction() {
        return reinterpret_cast<Vector3 (*)(UnkShakernautMovement_l6ae948*)>(vtable[0x370 / 8])(this);
    }
    void SetLastDirection(const Vector3& v) {
        if (!(IsNear(v.x, 0.0f) && IsNear(v.y, 0.0f) && IsNear(v.z, 0.0f)))
            last_dir = v;
    }
};
static_assert(__builtin_offsetof(UnkShakernautMovement_l6ae948, field_0xa0c) == 0xa0c, "layout");

// The navigation's state, reached through the entry on top of its list.
struct UnkNavState_l6ae948 {
    u8 pad_0x0[0x10];
    s32 kind;  // 0x10
};

struct UnkNavEntry_l6ae948 {
    u8 pad_0x0[0x10];
    UnkNavState_l6ae948* state;  // 0x10
};

struct UnkNavList_l6ae948 {
    UnkNavEntry_l6ae948* top;
    void* field_0x8;
};

struct UnkNavigation_l6ae948 {
    u8 pad_0x0[0xb0];
    UnkNavList_l6ae948* list;  // 0xb0

    bool IsFollowing() const {
        return list->top && list->top->state && list->top->state->kind == 1 && list->field_0x8;
    }
};

struct UnkShakernautAI_l6ae948 {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
    u8 pad_0x38[0x148a3 - 0x38];
    u8 turned;  // 0x148a3
};

static inline Vector3 operator-(const Vector3& v) {
    return Vector3(-v.x, -v.y, -v.z);
}

static inline f32 DistanceSquared(const Vector3& a, const UnkPathPoint_l6ae948& b) {
    f32 dx = a.x - b.x;
    f32 dy = a.y - b.y;
    f32 planar = dx * dx + dy * dy;
    f32 dz = a.z - b.z;
    return planar + dz * dz;
}

static inline bool IsNear(f32 a, f32 b, f32 eps) {
    return a - eps <= b && a + eps >= b;
}

static inline UnkTrackSpan_l6ae948* const* FirstSpan(const UnkTimelineRun_ovb0044& run) {
    return reinterpret_cast<UnkTrackSpan_l6ae948* const*>(run.first);
}

static inline bool Reaches(f32 to, f32 time) {
    return !(to < time);
}

// Whether `time` is inside one of the spans.
static inline bool IsInsideSpan(const UnkTimelineRun_ovb0044& run, f32 time) {
    if (run.count == 0)
        return false;
    UnkTrackSpan_l6ae948* const* it = FirstSpan(run);
    UnkTrackSpan_l6ae948* const* end = it + run.count;
    UnkTrackSpan_l6ae948* span = *it;
    if (!span)
        return false;
    f32 from = span->start;
    f32 to = span->end;
    if (from < time && to > time)
        return true;
    if (Reaches(to, time))
        return false;
    do {
        span = *++it;
        from = span->start;
        to = span->end;
        if (from < time && to > time)
            return true;
    } while (it != end && !Reaches(to, time));
    return false;
}

// The end of the first span that starts at `time` or later, 0 without spans.
static inline f32 NextSpanEnd(const UnkTimelineRun_ovb0044& run, f32 time) {
    UnkTrackSpan_l6ae948* const* it = FirstSpan(run);
    UnkTrackSpan_l6ae948* span = *it;
    if (!span)
        return 0.0f;
    while (span->start < time && it != FirstSpan(run) + run.count)
        span = *++it;
    return span->end;
}

static inline void SetDirection(UnkGotoRequest_l6ae948* request, const Vector3& v) {
    request->direction.value.x = v.x;
    request->direction.value.y = v.y;
    request->direction.value.z = v.z;
    request->direction.set = true;
}

void fn_71006ae948(UnkShakernautAI_sna* ai) {
    const u64 kActionTrack = 0xf4061ff25a2163d6;
    UnkShakernautAI_l6ae948* self = reinterpret_cast<UnkShakernautAI_l6ae948*>(ai);
    UnkAnimationComponent* animation = static_cast<UnkAnimationComponent*>(self->owner->field_0x220);
    if (!animation)
        return;

    base::global::CStrId action(*fn_7101177ae8(animation, kActionTrack));
    u8 turned = self->turned;
    bool turning = action.data->Key() == 0x6596032ae6e891b5;
    bool pending = turned != 1;
    bool may_turn = turning & pending & fn_7101178e6c(reinterpret_cast<UnkTakumakuComponent*>(animation), 6);
    f32 time = fn_710070d89c(CAnimationComponent_FindTrackByNameHash(animation, kActionTrack));
    UnkTimeline* timeline = static_cast<UnkTimeline*>(
        fn_7101177d2c(static_cast<UnkAnimationComponent*>(self->owner->field_0x220), kActionTrack));
    u64 track = reinterpret_cast<u64>(fn_7100d14318());
    UnkTimelineRun_ovb0044 run = fn_710006b990(reinterpret_cast<UnkTimelineEntries_ovb0044*>(&timeline->events), track);
    bool ignored = IsInsideSpan(run, time);
    if (!(may_turn & !ignored))
        return;

    UnkBigFistLimit_ovb0050 min;
    UnkBigFistLimit_ovb0050 max;
    {
        UnkBigFistKind_ovb0050 kind;
        kind.value = 2;
        if (!fn_71010fc864(reinterpret_cast<UnkBigFistAI3_ovb0050*>(self), &kind, &min, &max))
            return;
    }
    auto* movement = static_cast<UnkShakernautMovement_l6ae948*>(self->owner->field_0x218);
    if (fn_71010cc3a4(movement) != 1)
        return;
    bool reversed = movement->IsReversed();
    const UnkBigFistLimit_ovb0050* near_limit = reversed ? &max : &min;
    const UnkBigFistLimit_ovb0050* far_limit = reversed ? &min : &max;
    f32 near_z = reversed ? max.z : min.z;
    f32 near_y = reversed ? max.y : min.y;
    f32 far_z = reversed ? min.z : max.z;
    f32 far_y = reversed ? min.y : max.y;
    UnkPathPoint_l6ae948 near_end(near_limit->x, near_y, near_z);
    UnkPathPoint_l6ae948 far_end(far_limit->x, far_y, far_z);

    f32 motion_end = NextSpanEnd(run, time);
    UnkStruct_71007142e8 motion;
    fn_71007142e8(&motion);
    UnkMotionTracks* tracks = timeline->tracks;
    {
        UnkFlags_71007142e8 parts(UnkFlagsAll_71007142e8());
        fn_7100b8b3bc(timeline, &motion, tracks, &parts.bits, time, motion_end);
    }
    f32 forward = motion.xform.m[2][3];
    f32 distance = DistanceSquared(Vector3(movement->x, movement->y, 0.0f), near_end);
    f32 reach = forward * forward;
    if (!(distance < reach) && !IsNear(distance, reach, 10000.0f))
        return;
    if (!static_cast<UnkNavigation_l6ae948*>(self->owner->field_0x298)->IsFollowing())
        return;

    movement = static_cast<UnkShakernautMovement_l6ae948*>(self->owner->field_0x218);
    UnkMoveParams_l6ae948 move;
    move.dir.Set(-movement->Direction());
    fn_71010c7e6c(reinterpret_cast<UnkEffectSink*>(movement), &move, 0);

    UnkGotoRequest_l6ae948 params;
    SetDirection(&params, -movement->Direction());
    {
        UnkPointTarget_l6ae948 target(far_end);
        params.target.set = true;
        params.target.value.Store(fn_7100701c54(), &target);
    }
    fn_71006f4b0c(self->owner->field_0x298, &params, 0);
    movement->SetLastDirection(-movement->Direction());
    self->turned = 1;
}
