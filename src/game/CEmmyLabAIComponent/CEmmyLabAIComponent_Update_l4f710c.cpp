// build-flags: debug-info
// CEmmyLabAIComponent's unit (tools/tu_map.py unit 787): the update. After the base update it switches the
// lab E.M.M.I. active while it moves off its marked place (and for a moment after it stops), marks where it
// is now, and keeps the two lab effects on it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "game/CEnemyMovement.h"
#include "game/CFXComponent.h"
#include "game/CGrabComponent.h"
#include "game/CModelUpdaterComponent.h"
#include "game/UnkEmmyLabAI_A2_b70.h"
#include "game/UnkObject_0x100.h"
#include "game/UnkTU376.h"
#include "game/UnkXformNode.h"
#include "types.h"

// A navigation path: the cells it starts and ends in (-1 for none).
struct UnkEmmyLabPath_l4f710c {
    u8 pad_0x0[2];
    s16 from;  // 0x2
    u8 pad_0x4[0x1e - 0x4];
    s16 to;  // 0x1e
    u8 pad_0x20[0x4c - 0x20];
    bool blocked;  // 0x4c
    u8 pad_0x4d[0x100 - 0x4d];

    UnkEmmyLabPath_l4f710c() { fn_71002b57bc(Object()); }
    ~UnkEmmyLabPath_l4f710c() { fn_71002b6094(Object()); }
    UnkEmmyLabPath_l4f710c& operator=(const UnkEmmyLabPath_l4f710c& other) {
        fn_71002b5c90(Object(), other.Object());
        return *this;
    }
    UnkObject_0x100* Object() { return reinterpret_cast<UnkObject_0x100*>(this); }
    const UnkObject_0x100* Object() const { return reinterpret_cast<const UnkObject_0x100*>(this); }
};
static_assert(sizeof(UnkEmmyLabPath_l4f710c) == 0x100, "layout");

struct UnkEmmyLabMovement_l4f710c {
    u8 pad_0x0[0x1870];
    UnkEmmyLabPath_l4f710c path;  // 0x1870
    bool has_path;                // 0x1970

    bool GetPath(UnkEmmyLabPath_l4f710c* out) {
        if (has_path)
            *out = path;
        return has_path;
    }
};

struct UnkEmmyLabOwner_l4f710c {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
    u8 pad_0x94[0x218 - 0x94];
    UnkEmmyLabMovement_l4f710c* movement;  // 0x218
    u8 pad_0x220[0x8];
    UnkEntity* entity;  // 0x228
    u8 pad_0x230[0x260 - 0x230];
    void* grab;  // 0x260
    u8 pad_0x268[0x280 - 0x268];
    UnkWorld* world;  // 0x280
};
static_assert(__builtin_offsetof(UnkEmmyLabOwner_l4f710c, world) == 0x280, "layout");

// The lab effect: slot 0x10 places it, slot 0x18 turns it.
struct UnkEmmyLabFx_l4f710c {
    void** vtable;

    void SetPosition(const base::math::Vector3* pos) {
        reinterpret_cast<void (*)(UnkEmmyLabFx_l4f710c*, const base::math::Vector3*)>(vtable[0x10 / 8])(this, pos);
    }
    void SetAngle(const base::math::Vector3* angle) {
        reinterpret_cast<void (*)(UnkEmmyLabFx_l4f710c*, const base::math::Vector3*)>(vtable[0x18 / 8])(this, angle);
    }
};

// Where the E.M.M.I. was marked, whether it is active, and how long it has been active without moving.
struct UnkEmmyLabMark_l4f710c {
    base::math::Vector3 pos;
    bool marked;        // 0xc
    bool active;        // 0xd
    bool out_of_range;  // 0xe
    f32 idle;           // 0x10
};

struct UnkEmmyLabAI_l4f710c {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkEmmyLabOwner_l4f710c* owner;  // 0x30
    u8 pad_0x38[0x27720 - 0x38];
    bool field_0x27720;
    u8 pad_0x27721[0x29ef0 - 0x27721];
    u32 field_0x29ef0;
    u8 pad_0x29ef4[0x2a700 - 0x29ef4];
    UnkEmmyLabMark_l4f710c mark;  // 0x2a700
    bool free;                    // 0x2a714

    bool vf_0x2f8() { return reinterpret_cast<bool (*)(UnkEmmyLabAI_l4f710c*)>(vtable[0x2f8 / 8])(this); }
};
static_assert(__builtin_offsetof(UnkEmmyLabAI_l4f710c, mark) == 0x2a700, "layout");
static_assert(__builtin_offsetof(UnkEmmyLabAI_l4f710c, free) == 0x2a714, "layout");

void fn_71005421d4(UnkEmmyLabAI_l4f710c* self, f32 dt);
void fn_71004f7570(UnkEmmyLabAI_A2_b70* self, bool on);

static inline base::math::Vector3 operator+(const base::math::Vector3& a, const base::math::Vector3& b) {
    return base::math::Vector3(a.x + b.x, a.y + b.y, a.z + b.z);
}
static inline base::math::Vector3 operator*(const base::math::Vector3& v, f32 s) {
    return base::math::Vector3(v.x * s, v.y * s, v.z * s);
}
static inline f32 Square(const f32& x) { return x * x; }

// The squared distance of the E.M.M.I. from its mark.
static inline f32 MarkDistanceSquared(UnkEmmyLabAI_l4f710c* self) {
    base::math::Vector3 pos = self->owner->xform.GetTranslation();
    return Square(pos.x - self->mark.pos.x) + Square(pos.y - self->mark.pos.y) + Square(pos.z - self->mark.pos.z);
}

// What the movement is doing.
struct UnkEmmyLabMoveState_l4f710c {
    bool busy = false;
};

// The movement is busy while it follows a path between two cells that is not blocked, or when it says so itself.
static inline UnkEmmyLabMoveState_l4f710c GetMoveState(UnkEmmyLabAI_l4f710c* self) {
    UnkEmmyLabMoveState_l4f710c state;
    UnkEmmyLabMovement_l4f710c* movement = self->owner->movement;
    if (fn_71010cc3a4(movement) == 4) {
        UnkEmmyLabPath_l4f710c path;
        if (movement->GetPath(&path) && path.from != -1 && path.to != -1)
            state.busy = !path.blocked;
    }
    if (!state.busy)
        state.busy = fn_71010cab0c(self->owner->movement);
    return state;
}

// Whether the idle time starts over: the E.M.M.I. moves, or was not active.
static inline bool ResetsIdle(bool moves, const UnkEmmyLabMark_l4f710c& mark) {
    return moves || !mark.active;
}

// Turns an effect to the owner's angle, tilted back.
static inline void TurnFx(UnkEmmyLabAI_l4f710c* self, UnkEmmyLabFx_l4f710c* fx) {
    base::math::Vector3 angle = self->owner->xform.GetAngle();
    base::math::Vector3 tilted(angle.x + 0.0f, angle.y + -1.57f, angle.z + 0.0f);
    fx->SetAngle(&tilted);
}

static inline void SetActive(UnkEmmyLabAI_l4f710c* self, bool on) {
    fn_71004f7570(reinterpret_cast<UnkEmmyLabAI_A2_b70*>(self), on);
}

// How far the E.M.M.I. may be from its mark before that alone makes it active. Not const: its value then reaches
// the test only after the two conditions are joined, as in the original.
static f32 mark_reach_l4f710c = 0.1f;

void fn_71004f710c(UnkEmmyLabAI_l4f710c* self, f32 dt) {
    fn_71005421d4(self, dt);
    bool held = self->vf_0x2f8();
    self->free = !held;
    if (!held) {
        // Once marked it is active while its movement is busy or when it has left its mark. Not while it is grabbed, in
        // state 1 or (before it is active) while its movement says that it is busy.
        bool active = false;
        if (self->mark.marked) {
            f32 dist2 = MarkDistanceSquared(self);
            if (!fn_710113d83c(self->owner->grab) && (self->field_0x27720 || self->field_0x29ef0 != 1) &&
                (self->mark.active || !fn_71010cab0c(self->owner->movement))) {
                const bool busy = GetMoveState(self).busy;
                const f32 reach2 = Square(mark_reach_l4f710c);
                active = busy || dist2 > reach2;
            }
        }
        // It stays active for a tenth of a second after it stops.
        if (ResetsIdle(active, self->mark)) {
            self->mark.idle = 0.0f;
        } else {
            self->mark.idle += dt;
            if (self->mark.idle < 0.1f)
                active = true;
        }
        SetActive(self, active);
    } else {
        SetActive(self, false);
    }

    UnkEmmyLabOwner_l4f710c* owner = self->owner;
    self->mark.pos = owner->xform.GetTranslation();
    if (!owner->world)
        return;

    base::math::Matrix44 m = {};
    m.m[15] = 1.0f;
    m.m[10] = 1.0f;
    m.m[5] = 1.0f;
    m.m[0] = 1.0f;
    u64 key = 0x5207ae3cd258578cull;
    fn_71011735e8(owner->entity, &key, &m, 0);

    if (auto* fx = reinterpret_cast<UnkEmmyLabFx_l4f710c*>(fn_7101152b90(self->owner->world, 0x26537573178d0ddeull))) {
        {
            base::math::Vector3 place = base::math::Vector3(m.m[3], m.m[7], m.m[11]) +
                                        base::math::Vector3(m.m[0], m.m[4], m.m[8]) * 120.0f;
            fx->SetPosition(&place);
        }
        TurnFx(self, fx);
    }
    if (auto* fx = reinterpret_cast<UnkEmmyLabFx_l4f710c*>(fn_7101152b90(self->owner->world, 0xc0b0764986c8e573ull))) {
        {
            base::math::Vector3 place(m.m[3], m.m[7], m.m[11]);
            fx->SetPosition(&place);
        }
        TurnFx(self, fx);
    }
}
