// build-flags: debug-info
// CInterpolationComponent unit: the per-frame update. Counts down the delays, then moves the
// interpolated position (+0x40) and angles (+0x4c) towards the owner's, by the owner's interpolation
// tracks when it has them and by the component's own modes otherwise.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkClassGetters.h"
#include "game/CComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkTU54.h"
#include "game/UnkXformNode.h"
#include "types.h"

void fn_710007a050(const base::math::Vector3* target, base::math::Vector3* angle);

static const f32 kTwoPi = 6.2831855f;

struct UnkInterpolationData {
    u8 pad_0x0[0x28];
    f32 field_0x28;  // blend the position by the component's blend value when set
    u8 pad_0x2c[0x58];
    base::math::Vector3 start_position;  // 0x84
    base::math::Vector3 base_angle;      // 0x90
};

struct UnkInterpolationOwner {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
    u8 pad_0x94[0x15c];
    UnkInterpolationData* data;  // 0x1f0
    u8 pad_0x1f8[0x28];
    UnkAnimationComponent* animation;  // 0x220
};
static_assert(__builtin_offsetof(UnkInterpolationOwner, data) == 0x1f0, "layout");
static_assert(__builtin_offsetof(UnkInterpolationOwner, animation) == 0x220, "layout");

// The position track: how it moves and how fast.
struct UnkInterpolatePositionTrack {
    u8 pad_0x0[0x18];
    u32 mode;   // 0x18
    f32 speed;  // 0x1c
};

// The rotation track: its time span (for the curve), how it moves, which way it turns and how fast.
struct UnkInterpolateRotationTrack {
    u8 pad_0x0[0x10];
    f32 start;      // 0x10
    f32 end;        // 0x14
    u32 mode;       // 0x18
    s32 direction;  // 0x1c
    f32 speed;      // 0x20
};

struct UnkInterpolation_l16dd7c {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkInterpolationOwner* owner;  // 0x30
    u8 pad_0x38[0x8];
    base::math::Vector3 position;  // 0x40
    base::math::Vector3 angle;     // 0x4c
    f32 field_0x58;     // delays that restore the default position mode
    f32 field_0x5c;
    u32 position_mode;          // 0x60
    u32 default_position_mode;  // 0x64
    f32 position_speed;         // 0x68
    u32 angle_mode;             // 0x6c
    u8 pad_0x70[0x4];
    f32 angle_speed;  // 0x74
    f32 curve_start;  // 0x78
    base::math::Vector3 curve_angle;  // 0x7c
    f32 height_delay;  // 0x88
    f32 height;        // 0x8c
    bool started;      // 0x90

    // vtable slot 0x168: how far the position has blended in.
    void RestoreMode() { position_mode = default_position_mode; }
    f32 vf_0x168() { return reinterpret_cast<f32 (*)(UnkInterpolation_l16dd7c*)>(vtable[0x168 / 8])(this); }
};
static_assert(__builtin_offsetof(UnkInterpolation_l16dd7c, started) == 0x90, "layout");

// The owner with the position its transform holds.
struct UnkPlacedOwner_l16dd7c {
    u8 pad_0x0[0x44];
    f32 x;  // 0x44
    u8 pad_0x48[0xc];
    f32 y;  // 0x54
    u8 pad_0x58[0xc];
    f32 z;  // 0x64

    base::math::Vector3 Position() const { return base::math::Vector3(x, y, z); }
};

inline base::math::Vector3 Scale_l16dd7c(f32 s, const base::math::Vector3& v) {
    return base::math::Vector3(s * v.x, s * v.y, s * v.z);
}

inline base::math::Vector3 Add_l16dd7c(const base::math::Vector3& a, const base::math::Vector3& b) {
    return base::math::Vector3(a.x + b.x, a.y + b.y, a.z + b.z);
}

inline bool TurnedAway_l16dd7c(f32 dot, const UnkInterpolationOwner* owner) { return dot < 0.0f && owner->animation; }

inline base::math::Vector3 Approach_l16dd7c(const base::math::Vector3& from, const base::math::Vector3& to, f32 t) {
    base::math::Vector3 rest = Scale_l16dd7c(1.0f - t, from);
    return Add_l16dd7c(Scale_l16dd7c(t, to), rest);
}

inline base::math::Vector3 Lerp_l16dd7c(const base::math::Vector3& from, const base::math::Vector3& to, f32 t) {
    return Add_l16dd7c(Scale_l16dd7c(1.0f - t, from), Scale_l16dd7c(t, to));
}

// Each angle wrapped into (-pi, pi].
inline base::math::Vector3 WrapAngles_l16dd7c(const base::math::Vector3& v) {
    return base::math::Vector3(fn_710007a1d0(v.x), fn_710007a1d0(v.y), fn_710007a1d0(v.z));
}

inline f32 Dot_l16dd7c(const base::math::Vector3& a, const base::math::Vector3& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

// Counts a delay down; true when it has just run out.
inline bool CountDown_l16dd7c(f32& delay, f32 dt) {
    if (delay > 0.0f) {
        delay -= dt;
        if (delay < 0.0f) {
            delay = 0.0f;
            return true;
        }
    }
    return false;
}

// Makes the yaw turn the way the track asks: 1 the negative way, 0 the positive way.
inline void TurnWay_l16dd7c(s32 direction, const base::math::Vector3& from, base::math::Vector3* angle) {
    switch (direction) {
    case 0:
        angle->y = fn_710007a1d0(angle->y);
        if (from.y > angle->y)
            angle->y += kTwoPi;
        break;
    case 1:
        angle->y = fn_710007a1d0(angle->y);
        if (from.y < angle->y)
            angle->y -= kTwoPi;
        break;
    }
}

// Moves the position by `mode`: 0 towards the owner at `speed` per second, 1 blended in from the
// start (or straight to the owner's), 2 straight to the owner.
inline void MovePosition_l16dd7c(UnkInterpolation_l16dd7c* self, u32 mode, f32 speed, f32 dt, f32 blend,
                                const base::math::Vector3& target, const base::math::Vector3& start) {
    switch (mode) {
    case 1:
        if (self->owner->data->field_0x28 == 0.0f)
            self->position = self->owner->xform.GetTranslation();
        else
            self->position = blend >= 1.0f ? target : Approach_l16dd7c(start, target, blend);
        break;
    case 2:
        self->position = target;
        break;
    case 0: {
        f32 t = speed * dt;
        self->position = t >= 1.0f ? target : Approach_l16dd7c(self->position, target, t);
        break;
    }
    }
}

// Moves the angles towards `angle`, `t` of the way.
inline void MoveAngle_l16dd7c(UnkInterpolation_l16dd7c* self, const base::math::Vector3& angle, f32 t) {
    self->angle = t >= 1.0f ? angle : Lerp_l16dd7c(self->angle, angle, t);
}

// The same at `speed` per second, or at the component's own speed where the track sets none.
inline void MoveAngleAt_l16dd7c(UnkInterpolation_l16dd7c* self, const base::math::Vector3& angle, f32 speed, f32 dt) {
    if (speed > 0.0f)
        MoveAngle_l16dd7c(self, angle, speed * dt);
    else
        MoveAngle_l16dd7c(self, angle, self->angle_speed * dt);
}

inline base::math::Vector3 Sub_l16dd7c(const base::math::Vector3& a, const base::math::Vector3& b) {
    return base::math::Vector3(a.x - b.x, a.y - b.y, a.z - b.z);
}

inline void Wrap_l16dd7c(base::math::Vector3& v) {
    v.x = fn_710007a1d0(v.x);
    v.y = fn_710007a1d0(v.y);
    v.z = fn_710007a1d0(v.z);
}

inline UnkInterpolatePositionTrack* QueryPosition_l16dd7c(UnkInterpolationOwner* owner, UnkTrackQuery& query) {
    if (UnkAnimationComponent* animation = owner->animation) {
        fn_710117b08c(animation, &query);
        return reinterpret_cast<UnkInterpolatePositionTrack*>(query.result);
    }
    return nullptr;
}

void fn_710116dd7c(UnkInterpolation_l16dd7c* self, f32 dt) {
    bool started = self->started;
    self->started = true;
    fn_71010c424c(reinterpret_cast<UnkParent*>(self));

    if (CountDown_l16dd7c(self->field_0x58, dt))
        self->position_mode = self->default_position_mode;
    if (CountDown_l16dd7c(self->field_0x5c, dt))
        self->position_mode = self->default_position_mode;
    CountDown_l16dd7c(self->height_delay, dt);

    UnkInterpolationOwner* owner = self->owner;
    base::math::Vector3 target = reinterpret_cast<const UnkPlacedOwner_l16dd7c*>(owner)->Position();
    base::math::Vector3 start = owner->data->start_position;
    if (self->height_delay > 0.0f) {
        target.z = self->height;
        start.z = self->height;
    }
    if (!started)
        start = target;

    f32 blend = self->vf_0x168();
    UnkTrackQuery position_query = {fn_7100d15248(), nullptr, -1.0f};
    UnkInterpolatePositionTrack* position_track = nullptr;
    if (UnkAnimationComponent* animation = self->owner->animation) {
        fn_710117b08c(animation, &position_query);
        position_track = reinterpret_cast<UnkInterpolatePositionTrack*>(position_query.result);
    }
    if (position_track)
        MovePosition_l16dd7c(self, position_track->mode, position_track->speed, dt, blend, target, start);
    else
        MovePosition_l16dd7c(self, self->position_mode, self->position_speed, dt, blend, target, start);

    base::math::Vector3 angle = owner->xform.GetAngle();
    base::math::Vector3 base = self->owner->data->base_angle;
    base::math::Vector3 turn = WrapAngles_l16dd7c(base::math::Vector3(angle.x - base.x, angle.y - base.y, angle.z - base.z));
    angle = base::math::Vector3(turn.x + base.x, turn.y + base.y, turn.z + base.z);
    angle.x = fn_710007a1d0(angle.x);
    angle.y = fn_710007a1d0(angle.y);
    angle.z = fn_710007a1d0(angle.z);

    UnkTrackQuery query = {fn_7100d158e8(), nullptr, -1.0f};
    UnkInterpolateRotationTrack* track = nullptr;
    if (UnkAnimationComponent* animation = self->owner->animation) {
        fn_710117b08c(animation, &query);
        track = reinterpret_cast<UnkInterpolateRotationTrack*>(query.result);
    }
    if (track) {
        switch (track->mode) {
        case 0: {
            f32 dot = Dot_l16dd7c(self->angle, angle);
            fn_710007a050(&self->angle, &angle);
            track = reinterpret_cast<UnkInterpolateRotationTrack*>(query.result);
            bool animated = self->owner->animation != nullptr;
            if (animated && dot < 0.0f) {
                s32 direction = track->direction;
                f32 speed = track->speed;
                TurnWay_l16dd7c(direction, self->angle, &angle);
                MoveAngleAt_l16dd7c(self, angle, speed, dt);
            } else {
                MoveAngleAt_l16dd7c(self, angle, track->speed, dt);
            }
            break;
        }
        case 1:
            fn_710007a050(&base, &angle);
            self->angle = Lerp_l16dd7c(base, angle, blend);
            break;
        case 2:
            fn_710007a050(&base, &angle);
            self->angle = angle;
            break;
        case 3: {
            if (self->curve_start != track->start) {
                self->curve_start = track->start;
                self->curve_angle = self->angle;
            }
            f32 duration = track->end - self->curve_start;
            f32 dot = Dot_l16dd7c(self->curve_angle, angle);
            fn_710007a050(&self->curve_angle, &angle);
            if (dot < 0.0f)
                TurnWay_l16dd7c(reinterpret_cast<UnkInterpolateRotationTrack*>(query.result)->direction, self->curve_angle, &angle);
            f32 t = (query.value - self->curve_start) / duration;
            if (t < 0.5f)
                t = t * (t + t);
            else
                t = 4.0f * t + t * (-2.0f * t) - 1.0f;
            self->angle = t >= 1.0f ? angle : Lerp_l16dd7c(self->curve_angle, angle, t);
            break;
        }
        }
    } else {
        self->curve_start = -1.0f;
        switch (self->angle_mode) {
        case 1:
            fn_710007a050(&base, &angle);
            self->angle = Lerp_l16dd7c(base, angle, blend);
            break;
        case 2:
            fn_710007a050(&base, &angle);
            self->angle = angle;
            break;
        case 0: {
            fn_710007a050(&self->angle, &angle);
            MoveAngle_l16dd7c(self, angle, self->angle_speed * dt);
            break;
        }
        }
    }

    self->angle.x = fn_710007a1d0(self->angle.x);
    self->angle.y = fn_710007a1d0(self->angle.y);
    self->angle.z = fn_710007a1d0(self->angle.z);
}
