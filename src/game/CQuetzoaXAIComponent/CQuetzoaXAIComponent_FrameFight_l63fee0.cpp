// CQuetzoaXAIComponent's unit: the box the camera keeps in view during the fight. Hands out the limits it keeps, or
// takes them while it has none, grows the box around the boss, its target and an actor it follows, and eases it
// towards that at a speed scaled by the frame time.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkActor.h"
#include "game/UnkTU0.h"
#include "types.h"

extern const f32 g_unk_7101a58f70;  // how fast the box follows, per second

struct UnkVector3_l63fee0 {
    f32 x;
    f32 y;
    f32 z;

    UnkVector3_l63fee0(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
    UnkVector3_l63fee0(const UnkVector3_l63fee0& other) : x(other.x), y(other.y), z(other.z) {}
    UnkVector3_l63fee0& operator=(const UnkVector3_l63fee0& other) {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};

inline UnkVector3_l63fee0 operator+(const UnkVector3_l63fee0& a, const UnkVector3_l63fee0& b) {
    return UnkVector3_l63fee0(a.x + b.x, a.y + b.y, a.z + b.z);
}

inline UnkVector3_l63fee0 operator-(const UnkVector3_l63fee0& a, const UnkVector3_l63fee0& b) {
    return UnkVector3_l63fee0(a.x - b.x, a.y - b.y, a.z - b.z);
}

inline UnkVector3_l63fee0 PositionOf_l63fee0(const UnkActor* actor) {
    return UnkVector3_l63fee0(actor->field_0x44, actor->field_0x54, actor->field_0x64);
}

inline bool IsNear_l63fee0(f32 value, f32 to, f32 tolerance) {
    return value + tolerance >= to && value - tolerance <= to;
}

inline f32 Min_l63fee0(f32 a, f32 b) {
    return a < b ? a : b;
}

inline f32 Max_l63fee0(f32 a, f32 b) {
    return a > b ? a : b;
}

inline UnkVector3_l63fee0 Min_l63fee0(const UnkVector3_l63fee0& a, const UnkVector3_l63fee0& b) {
    return UnkVector3_l63fee0(Min_l63fee0(a.x, b.x), Min_l63fee0(a.y, b.y), Min_l63fee0(a.z, b.z));
}

inline UnkVector3_l63fee0 Max_l63fee0(const UnkVector3_l63fee0& a, const UnkVector3_l63fee0& b) {
    return UnkVector3_l63fee0(Max_l63fee0(a.x, b.x), Max_l63fee0(a.y, b.y), Max_l63fee0(a.z, b.z));
}

// An axis-aligned box.
struct UnkBox_l63fee0 {
    UnkVector3_l63fee0 min;
    UnkVector3_l63fee0 max;

    void Extend(const UnkVector3_l63fee0& p) {
        min = Min_l63fee0(min, p);
        max = Max_l63fee0(max, p);
    }

    void Extend(const UnkVector3_l63fee0& a, const UnkVector3_l63fee0& b) {
        Extend(a);
        Extend(b);
    }

    bool IsZero() const {
        return IsNear_l63fee0(min.x, 0.0f, 0.001f) && IsNear_l63fee0(min.y, 0.0f, 0.001f) &&
               IsNear_l63fee0(min.z, 0.0f, 0.001f) && IsNear_l63fee0(max.x, 0.0f, 0.001f) &&
               IsNear_l63fee0(max.y, 0.0f, 0.001f) && IsNear_l63fee0(max.z, 0.0f, 0.001f);
    }
};

// Moves `value` toward `goal` by at most `step`.
inline f32 Approach_l63fee0(f32 value, f32 goal, f32 step) {
    if (value < goal) {
        const f32 next = value + step;
        return next > goal ? goal : next;
    }
    const f32 next = value - step;
    return next < goal ? goal : next;
}

inline UnkVector3_l63fee0 Approach_l63fee0(const UnkVector3_l63fee0& value, const UnkVector3_l63fee0& goal,
                                           f32 step) {
    return UnkVector3_l63fee0(Approach_l63fee0(value.x, goal.x, step), Approach_l63fee0(value.y, goal.y, step),
                              Approach_l63fee0(value.z, goal.z, step));
}

struct UnkFrameTimer_l63fee0 {
    u8 pad_0x0[0x30];
    f32 frame_time;  // 0x30
};

inline f32 FrameTime_l63fee0() {
    return reinterpret_cast<const UnkFrameTimer_l63fee0*>(g_unk_7101d47328)->frame_time;
}

struct UnkFollowed_l63fee0 {
    u8 pad_0x0[0x10];
    UnkActor* actor;  // 0x10
};

// The owner's +0x278 part: which attack is on.
struct UnkAttacks_l63fee0 {
    u8 pad_0x0[0x1a0];
    void* current;  // 0x1a0
};

struct UnkOwner_l63fee0 {
    u8 pad_0x0[0x278];
    UnkAttacks_l63fee0* attacks;  // 0x278
};

struct UnkFightView_l63fee0 {
    UnkBox_l63fee0 limits;
    UnkBox_l63fee0 box;  // 0x18
};

struct UnkQuetzoaXAI_l63fee0 {
    u8 pad_0x0[0x30];
    UnkActor* actor;  // 0x30
    u8 pad_0x38[0x14a20 - 0x38];
    UnkFollowed_l63fee0* followed;  // 0x14a20
    u8 pad_0x14a28[0x14b28 - 0x14a28];
    u8 attack_0x14b28[0xa8];
    UnkFightView_l63fee0 view;  // 0x14bd0
};
static_assert(__builtin_offsetof(UnkQuetzoaXAI_l63fee0, view) == 0x14bd0, "layout");

// Offsets from the actor to the corners the box takes in.
static UnkVector3_l63fee0 offset_200_l63fee0(200.0f, 200.0f, 0.0f);
static UnkVector3_l63fee0 offset_m200_l63fee0(-200.0f, -50.0f, 0.0f);
static UnkVector3_l63fee0 offset_500_l63fee0(500.0f, 400.0f, 0.0f);
static UnkVector3_l63fee0 offset_m500_l63fee0(-500.0f, 0.0f, 0.0f);

void fn_710063fee0(UnkQuetzoaXAI_l63fee0* self, UnkBox_l63fee0* limits) {
    UnkFightView_l63fee0* view = &self->view;
    if (view->limits.IsZero())
        view->limits = *limits;
    else
        *limits = view->limits;

    UnkBox_l63fee0* box = &view->box;
    const UnkVector3_l63fee0 position = PositionOf_l63fee0(self->actor);
    if (UnkActor* target = fn_7100d7c990(self->actor)) {
        box->min = position;
        box->max = position;
        box->Extend(position + offset_200_l63fee0);
        box->Extend(position + offset_m200_l63fee0);
        if (target->field_0x208) {
            box->Extend(PositionOf_l63fee0(target) + UnkVector3_l63fee0(250.0f, 250.0f, 0.0f));
            box->Extend(PositionOf_l63fee0(target) - UnkVector3_l63fee0(250.0f, 250.0f, 0.0f));
        } else {
            box->Extend(PositionOf_l63fee0(target) + UnkVector3_l63fee0(250.0f, 150.0f, 0.0f));
            box->Extend(PositionOf_l63fee0(target) - UnkVector3_l63fee0(250.0f, 150.0f, 0.0f));
        }
    }

    UnkBox_l63fee0 goal = *box;
    if (self->followed && self->followed->actor) {
        const UnkVector3_l63fee0 at = PositionOf_l63fee0(self->followed->actor);
        box->Extend(UnkVector3_l63fee0(at.x - 150.0f, at.y, at.z),
                    UnkVector3_l63fee0(at.x + 150.0f, at.y + 150.0f, at.z));
    }

    UnkAttacks_l63fee0* attacks = reinterpret_cast<UnkOwner_l63fee0*>(self->actor)->attacks;
    if (attacks && attacks->current && attacks->current == self->attack_0x14b28) {
        goal.Extend(PositionOf_l63fee0(self->actor) + offset_500_l63fee0);
        goal.Extend(PositionOf_l63fee0(self->actor) + offset_m500_l63fee0);
    }

    const f32 speed = g_unk_7101a58f70;
    box->max = Approach_l63fee0(box->max, goal.max, speed * FrameTime_l63fee0());
    box->min = Approach_l63fee0(box->min, goal.min, speed * FrameTime_l63fee0());
}
