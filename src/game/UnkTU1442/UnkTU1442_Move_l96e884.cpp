// Unit 1442: moves the walker along its AI's polygon by `move`, measured along the current edge or, while it turns,
// as an angle. Past the edge's end it goes on to the next edge (fn_710096db24) and makes the rest of the move from
// there. Returns the place the movement's fn_7100977bec puts it off the edge.
#include <math.h>

#include "base/UnkAim.h"
#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/CCharacterMovement.h"
#include "game/CEnemyMovement.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkPolygon108.h"
#include "game/UnkTU108.h"
#include "game/UnkTU54.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;

struct UnkUnit1442Step;
struct UnkEdgeSelf_l96db24;

const base::reflection::CClass* fn_7100c287d8();  // CCharClassIgnoreChangeSegmentOnInpathTrack::refl_GetClass
void fn_710096db24(UnkEdgeSelf_l96db24* self);
void fn_710096eee8(UnkUnit1442Step* self);

__attribute__((visibility("hidden"))) extern const CVector2D g_unk_710164b314;

// Copied word by word, as base::math::Vector3 is.
struct UnkWordVec2_l96e884 : CVector2D {
    UnkWordVec2_l96e884(const CVector2D& o) {
        reinterpret_cast<a_u32*>(this)[0] = reinterpret_cast<const a_u32*>(&o)[0];
        reinterpret_cast<a_u32*>(this)[1] = reinterpret_cast<const a_u32*>(&o)[1];
    }
};

static inline Vector3 ToVector3_l96e884(UnkWordVec2_l96e884 v) {
    return Vector3(v.x, v.y, 0.0f);
}

static inline f32 LengthSquared_l96e884(const CVector2D& v) {
    return fabsf(v.x * v.x + v.y * v.y);
}

static inline CVector2D Scale_l96e884(const CVector2D& v, f32 scale) {
    f32 x = v.x * scale;
    f32 y = v.y * scale;
    return {x, y};
}

struct UnkMovement_l96e884 {
    void** vtable;
    u8 pad_0x8[0x6f0];
    u32 field_0x6f8;

    Vector3 GetFacing() { return reinterpret_cast<Vector3 (*)(UnkMovement_l96e884*)>(vtable[0x370 / 8])(this); }
};
static_assert(__builtin_offsetof(UnkMovement_l96e884, field_0x6f8) == 0x6f8, "UnkMovement_l96e884 layout");

struct UnkTuning_l96e884 {
    u8 pad_0x0[0xf4];
    f32 field_0xf4;
};

struct UnkAI_l96e884 {
    u8 pad_0x0[0x68];
    UnkPolygon108 polygon;  // 0x68
    u8 pad_0x98[0x1610 - 0x98];
    UnkTuning_l96e884* field_0x1610;
};
static_assert(__builtin_offsetof(UnkAI_l96e884, field_0x1610) == 0x1610, "UnkAI_l96e884 layout");

struct UnkOwner_l96e884 {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x18];
    UnkAI_l96e884* ai;  // 0x240
};

struct UnkConfig_l96e884 {
    u8 pad_0x0[0x1b1];
    bool field_0x1b1;
};

struct UnkWalker_l96e884 {
    u8 pad_0x0[0x30];
    UnkOwner_l96e884* owner;
    UnkMovement_l96e884* movement;
    UnkConfig_l96e884* config;
    u8 pad_0x48[0x41];
    bool forward;  // 0x89
    u8 pad_0x8a[2];
    CVector2D field_0x8c;
    u32 next_turn;      // 0x94
    u32 previous_turn;  // 0x98
    u32 edge;           // 0x9c
    u8 pad_0xa0[8];
    bool turns;  // 0xa8
    u8 pad_0xa9[3];
    f32 angle;       // 0xac
    f32 angle_from;  // 0xb0
    f32 angle_to;    // 0xb4
    u8 pad_0xb8[0x3c];
    CVector2D direction;  // 0xf4
    CVector2D normal;     // 0xfc
    CVector2D field_0x104;
    CVector2D field_0x10c;
    CVector2D position;  // 0x114
    f32 field_0x11c;
    f32 field_0x120;
    bool reversed;    // 0x124
    f32 start_value;  // 0x128
    f32 end_value;    // 0x12c
    Vector3 field_0x130;
    bool field_0x13c;

    void Flip() {
        direction.x = -direction.x;
        direction.y = -direction.y;
    }
    void KeepDirection() {
        field_0x130 = ToVector3_l96e884(direction);
        field_0x13c = true;
    }

    f32 NormalAngle() const { return atan2f(normal.y, normal.x); }
    f32 NeighbourAngle() const {
        const CVector2D& next = reversed ? field_0x10c : field_0x104;
        return atan2f(next.y, next.x);
    }
    // Whether the index steps up along the path's edges.
    bool Advancing() const { return reversed ? !forward : forward; }
};
static_assert(__builtin_offsetof(UnkWalker_l96e884, direction) == 0xf4, "UnkWalker_l96e884 layout");
static_assert(__builtin_offsetof(UnkWalker_l96e884, position) == 0x114, "UnkWalker_l96e884 layout");
static_assert(__builtin_offsetof(UnkWalker_l96e884, field_0x13c) == 0x13c, "UnkWalker_l96e884 layout");

// Takes the direction along the edge that runs the way of `facing`; square to it, `forward` decides.
static inline void TakeDirection_l96e884(UnkWalker_l96e884* self, const Vector3& facing) {
    self->direction.x = self->normal.y;
    self->direction.y = -self->normal.x;
    CVector2D flat;
    fn_710007b430(&flat, reinterpret_cast<const CVector3D*>(&facing));
    f32 dot = self->direction.x * flat.x + self->direction.y * flat.y;
    if (dot < -0.001f)
        self->Flip();
    else if (dot < 0.001f && dot > -0.001f && !self->forward)
        self->Flip();
}

static inline void SetAngle_l96e884(UnkWalker_l96e884* self, f32 angle) {
    self->angle = angle;
    if (self->turns) {
        f32 x = cosf(self->angle);
        f32 y = sinf(self->angle);
        self->normal.x = x;
        self->normal.y = y;
        TakeDirection_l96e884(self, self->movement->GetFacing());
    }
}

// Turns the walker round when `last` runs against the way it goes.
static inline void Follow_l96e884(UnkWalker_l96e884* self, const Vector3& last) {
    UnkAI_l96e884* ai = self->owner->ai;
    u32 count = ai->polygon.count;
    if (count == 0 || count <= self->edge)
        return;
    bool ahead;
    if (self->turns) {
        CVector2D edge = self->normal;
        CVector2D flat;
        fn_710007b430(&flat, reinterpret_cast<const CVector3D*>(&last));
        ahead = edge.y * flat.x - edge.x * flat.y >= 0.0f;
    } else {
        CVector2D flat = {last.x, last.y};
        u32 side = fn_71001186d8(&ai->polygon, self->edge, &flat);
        if (side == 2)
            return;
        ahead = side == 0;
    }
    if (ahead != self->forward)
        fn_710096eee8(reinterpret_cast<UnkUnit1442Step*>(self));
}

// Whether the angle is past the end of its range, and by how much.
static inline bool IsPastRange_l96e884(const UnkWalker_l96e884* self, f32& over) {
    if (self->Advancing()) {
        if (!(self->angle < self->angle_from))
            return false;
        over = self->angle_from - self->angle;
    } else {
        if (!(self->angle > self->angle_to))
            return false;
        over = self->angle - self->angle_to;
    }
    return true;
}

// Whether the animation is on a push, crazy or ignore-change-segment-on-inpath track.
static inline bool IsOnTrack_l96e884(const UnkOwner_l96e884* owner) {
    UnkAnimationComponent* animation = owner->animation;
    if (!animation)
        return false;
    return fn_710117b348(animation, fn_7100d253f8()) || fn_710117b348(animation, fn_7100cf3508()) ||
           fn_710117b348(animation, fn_7100c287d8());
}

static inline UnkVec2Result UpdatePosition_l96e884(UnkWalker_l96e884* self) {
    self->field_0x8c.x = self->position.x;
    self->field_0x8c.y = self->position.y;
    if (!self->turns) {
        CVector2D way = Scale_l96e884(self->direction, self->end_value);
        self->field_0x8c.x = way.x + self->field_0x8c.x;
        self->field_0x8c.y = way.y + self->field_0x8c.y;
    }
    f32 offset = fn_7100977bec(reinterpret_cast<UnkFlagged*>(self->movement));
    const CVector2D& up = self->config->field_0x1b1 ? g_unk_710164b314 : self->normal;
    CVector2D away = Scale_l96e884(up, offset);
    return UnkVec2Result(away.x + self->field_0x8c.x, away.y + self->field_0x8c.y);
}

UnkVec2Result fn_710096e884(UnkWalker_l96e884* self, const CVector2D& move) {
    f32 along = move.x * self->direction.x + move.y * self->direction.y;
    Vector3 last = self->field_0x130;
    f32 distance = fabsf(along);
    if (distance > 1.1920929e-07f) {
        CVector2D last_2d;
        fn_710007b430(&last_2d, reinterpret_cast<const CVector3D*>(&last));
        self->reversed = last_2d.x * move.x + last_2d.y * move.y < 1.1920929e-07f;
    }
    f32 delta = self->reversed ? -distance : distance;
    if (along != 0.0f)
        Follow_l96e884(self, last);

    if (self->turns) {
        f32 radius = fn_7100977bec(reinterpret_cast<UnkFlagged*>(self->movement));
        f32 step = (self->Advancing() ? distance : -distance) / radius;
        SetAngle_l96e884(self, self->angle - step);
        f32 over;
        if (IsPastRange_l96e884(self, over)) {
            over = radius * over;
            fn_710096db24(reinterpret_cast<UnkEdgeSelf_l96db24*>(self));
            CVector2D rest = self->reversed ? Scale_l96e884(self->direction, -over)
                                            : Scale_l96e884(self->direction, over);
            if (over >= 0.0f) {
                self->KeepDirection();
                if (LengthSquared_l96e884(move) >= LengthSquared_l96e884(rest))
                    return fn_710096e884(self, rest);
            }
        }
    } else {
        self->end_value = delta + self->end_value;
        self->start_value = self->start_value - delta;
        f32 left = self->reversed ? self->end_value : self->start_value;
        f32 margin = self->reversed ? self->field_0x120 : self->field_0x11c;
        u32 turn = self->reversed ? self->previous_turn : self->next_turn;
        bool on_track = IsOnTrack_l96e884(self->owner);
        if (on_track && turn == 1) {
            margin = fn_7100977b20(self->movement);
            if (self->owner->ai->field_0x1610->field_0xf4 > 0.0f)
                margin = self->owner->ai->field_0x1610->field_0xf4;
        }
        if (left + 0.1f < margin) {
            f32 over;
            if (self->reversed) {
                over = self->end_value - margin;
                self->start_value = self->start_value + over;
                self->end_value = margin;
            } else {
                over = margin - self->start_value;
                self->end_value = self->end_value - over;
                self->start_value = margin;
            }
            CVector2D rest;
            // On such a track the walker goes past a turn of kind 1 or 2 only when the angles are within 1 radian.
            bool passes = false;
            switch (turn) {
            case 1: {
                f32 current = self->NormalAngle();
                self->angle = current;
                UnkAim aim;
                aim.angle = self->NeighbourAngle();
                fn_710007a170(&aim, current);
                passes = !on_track || fabsf(current - aim.angle) < 1.0f;
                break;
            }
            case 2: {
                f32 current = self->NormalAngle();
                UnkAim aim;
                aim.angle = self->NeighbourAngle();
                fn_710007a170(&aim, current);
                passes = !on_track || fabsf(current - aim.angle) < 1.0f;
                break;
            }
            case 3:
                passes = true;
                break;
            case 4:
                if (!fn_71010cab0c(self->movement))
                    self->movement->field_0x6f8 = 6;
                break;
            }
            if (passes) {
                fn_710096db24(reinterpret_cast<UnkEdgeSelf_l96db24*>(self));
                if (fabsf(over) >= 0.0f) {
                    self->KeepDirection();
                    if (LengthSquared_l96e884(move) >= over * over) {
                        rest = Scale_l96e884(self->direction, over);
                        return fn_710096e884(self, rest);
                    }
                }
            }
        }
    }
    return UpdatePosition_l96e884(self);
}

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
