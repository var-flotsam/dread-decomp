// Unit 1444 of tools/tu_map.py: samples the path that the stored action moves its actor along: at most ten steps of
// at least 0.3 s, each added to the list as where the actor stands at the step's end, and that time.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/global/CStrId.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/CAnimationComponent.h"
#include "game/UnkMotionRule.h"
#include "game/UnkObject_0x100.h"
#include "game/UnkStruct_71007142e8.h"
#include "game/UnkTU1141.h"
#include "game/UnkTU1728.h"
#include "game/UnkTU376.h"
#include "game/UnkTU54.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::math::Matrix44;
using base::math::Vector3;

struct UnkHitState_l9719e0;
struct UnkHit_l9719e0;
template <class T>
struct UnkElemVector_l9719e0;

void fn_7100975130(UnkElemVector_l9719e0<UnkHit_l9719e0>* self, const UnkHit_l9719e0* element);  // Appends a copy.
void fn_7100b8b0dc(UnkTimeline* self, void* target, UnkMotionTracks* tracks, const u32* flags, f32 from, f32 to);
extern char g_unk_7101a85488[];

// The stored object's working copy (fn_71002b57bc builds it, fn_71002b6094 destroys it).
struct UnkPayload_l974910 {
    u8 pad_0x0[0x38];
    base::global::StringPoolEntry* name;  // 0x38
    u8 pad_0x40[0xc0];

    UnkPayload_l974910() { fn_71002b57bc(Object()); }
    ~UnkPayload_l974910() { fn_71002b6094(Object()); }
    UnkObject_0x100* Object() { return reinterpret_cast<UnkObject_0x100*>(this); }
};
static_assert(sizeof(UnkPayload_l974910) == 0x100, "layout");

struct UnkActor_l974910 {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
    u8 pad_0x94[0x18c];
    UnkStruct_7101176ea8* animation;  // 0x220
};
static_assert(__builtin_offsetof(UnkActor_l974910, animation) == 0x220, "layout");

struct UnkState_l974910 {
    u8 pad_0x0[0x30];
    UnkActor_l974910* actor;  // 0x30
    u8 pad_0x38[0x98];
    UnkObject_0x100 stored;  // 0xd0
    u8 has_stored;           // 0x1d0

    // Takes the stored object, if there is one.
    bool GetStored(UnkPayload_l974910& to) const {
        if (has_stored)
            fn_71002b5c90(to.Object(), &stored);
        return has_stored != 0;
    }
};
static_assert(__builtin_offsetof(UnkState_l974910, has_stored) == 0x1d0, "layout");

struct UnkAction_l974910 {
    u8 pad_0x0[0x28];
    f32 length;  // 0x28: in seconds
    u8 pad_0x2c[0x54];
    UnkMotionTracks* tracks;  // 0x80
};

// The motion the action makes in `duration` from `from`, every part.
static inline void Sample(UnkAction_l974910* action, UnkStruct_71007142e8* motion, f32 from, f32 duration) {
    UnkMotionTracks* tracks = action->tracks;
    const UnkFlags_71007142e8 parts = UnkFlagsAll_71007142e8();
    fn_7100b8b0dc(reinterpret_cast<UnkTimeline*>(action), motion, tracks, &parts.bits, from, duration);
}

// Where the actor stands at a time.
struct UnkHit_l974910 {
    const void* vtable;
    Matrix44 place;  // 0x8
    f32 time;        // 0x48

    UnkHit_l974910(const Matrix44& place_, f32 time_) : vtable(g_unk_7101a85488 + 0x10) {
        base::math::CopyMatrix(&place, place_);
        time = time_;
    }
};
static_assert(sizeof(UnkHit_l974910) == 0x50, "layout");

inline void SetTranslation(Matrix44& m, f32 x, f32 y, f32 z) {
    m.m[3] = x;
    m.m[7] = y;
    m.m[11] = z;
}

// The transform's rotation and scale alone.
inline Matrix44 RotationOf(Transform& xform) {
    Matrix44 m;
    base::math::CopyMatrix(&m, xform.GetMatrix());
    SetTranslation(m, 0.0f, 0.0f, 0.0f);
    return m;
}

void fn_7100974910(UnkHitState_l9719e0* state, UnkElemVector_l9719e0<UnkHit_l9719e0>* out) {
    auto* self = reinterpret_cast<UnkState_l974910*>(state);
    UnkPayload_l974910 payload;
    const bool found = self->GetStored(payload);
    if (!self->actor)
        return;
    UnkStruct_7101176ea8* animation = self->actor->animation;
    if (!found | !animation)
        return;
    auto* action = static_cast<UnkAction_l974910*>(
        fn_7101176d34(animation, reinterpret_cast<void*>(payload.name->Key())));
    if (!action)
        return;

    const f32 length = action->length;
    const s32 wanted = static_cast<s32>(ceilf(length / 0.3f));
    const s32 steps = wanted < 10 ? wanted : 10;
    Vector3 position = self->actor->xform.GetTranslation();
    Matrix44 rotation = RotationOf(self->actor->xform);
    const f32 step = length / static_cast<f32>(steps);
    f32 end = step;
    for (f32 time = 0.0f; time < action->length; time += step) {
        end = fminf(end, action->length);
        UnkStruct_71007142e8 motion;
        fn_71007142e8(&motion);
        Sample(action, &motion, time, end - time);
        Vector3 offset = motion.xform.GetTranslation();
        offset = TransformPointByMatrixWithPerspectiveDivide(reinterpret_cast<const UnkMat4f*>(&rotation), &offset);
        const Matrix44 turn = RotationOf(motion.xform);
        base::math::CopyMatrix(&rotation, fn_71000127c8(rotation, turn));
        position.x += offset.x;
        position.y += offset.y;
        position.z += offset.z;
        Matrix44 place;
        base::math::CopyMatrix(&place, rotation);
        SetTranslation(place, position.x, position.y, position.z);
        const UnkHit_l974910 hit(place, end);
        fn_7100975130(out, reinterpret_cast<const UnkHit_l9719e0*>(&hit));
        end += step;
    }
}
