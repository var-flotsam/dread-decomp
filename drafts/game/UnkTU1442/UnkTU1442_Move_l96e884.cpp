// Unit 1442: moves the walker along the edges of its path polygon. A move is measured along the current edge
// (or turned into an angle while the walker goes round a corner); when it passes the joint at the end, the
// walker goes on to the next edge and the rest of the move is made from there. The result is the body's place.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/UnkAim.h"
#include "base/math/CVector.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/CCharacterMovement.h"
#include "game/CEnemyMovement.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkTU108.h"
#include "game/UnkTU54.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;

struct UnkUnit1442Step;
struct UnkWalker_l96e884;

const base::reflection::CClass* fn_7100c287d8();  // CCharClassIgnoreChangeSegmentOnInpathTrack::refl_GetClass
void fn_710096db24(UnkWalker_l96e884* self);
void fn_710096eee8(UnkUnit1442Step* self);

__attribute__((visibility("hidden"))) extern const CVector2D g_unk_710164b314;

// A 2D value the original returns in memory.
struct UnkVec2_l96e884 {
    f32 x;
    f32 y;
    UnkVec2_l96e884(f32 x_, f32 y_) : x(x_), y(y_) {}
    UnkVec2_l96e884(const UnkVec2_l96e884& o) : x(o.x), y(o.y) {}
};

// A 2D value copied word by word, as base::math::Vector3 is.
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
    f32 corner_radius;  // 0xf4
};

struct UnkPolygon_l96e884 {
    void* vertices;
    u32 count;
};

struct UnkAI_l96e884 {
    u8 pad_0x0[0x68];
    UnkPolygon_l96e884 polygon;
    u8 pad_0x78[0x1598];
    UnkTuning_l96e884* tuning;  // 0x1610
};
static_assert(__builtin_offsetof(UnkAI_l96e884, tuning) == 0x1610, "UnkAI_l96e884 layout");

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

// What is at an end of the edge.
enum UnkJoint_l96e884 {
    Joint_Turn = 1,
    Joint_Inner = 2,
    Joint_Straight = 3,
    Joint_End = 4,
};

struct UnkWalker_l96e884 {
    u8 pad_0x0[0x30];
    UnkOwner_l96e884* owner;
    UnkMovement_l96e884* movement;
    UnkConfig_l96e884* config;
    u8 pad_0x48[0x41];
    bool reversed;  // 0x89
    u8 pad_0x8a[2];
    CVector2D position;  // 0x8c
    u32 start_joint;     // 0x94
    u32 end_joint;
    u32 edge;  // 0x9c
    u8 pad_0xa0[8];
    bool turning;  // 0xa8
    u8 pad_0xa9[3];
    f32 angle;      // 0xac
    f32 min_angle;  // 0xb0
    f32 max_angle;  // 0xb4
    u8 pad_0xb8[0x3c];
    CVector2D direction;     // 0xf4
    CVector2D normal;        // 0xfc
    CVector2D start_normal;  // 0x104: of the edges on either side
    CVector2D end_normal;    // 0x10c
    CVector2D corner;        // 0x114
    f32 start_margin;        // 0x11c
    f32 end_margin;          // 0x120
    bool backward;           // 0x124
    f32 behind;              // 0x128
    f32 ahead;               // 0x12c
    Vector3 last_direction;  // 0x130
    bool field_0x13c;

    void KeepDirection() {
        last_direction = ToVector3_l96e884(direction);
        field_0x13c = true;
    }

    // Whether the angle falls as the walker goes round a corner.
    bool IsAngleFalling() const { return backward ? !reversed : reversed; }
};
static_assert(__builtin_offsetof(UnkWalker_l96e884, direction) == 0xf4, "UnkWalker_l96e884 layout");
static_assert(__builtin_offsetof(UnkWalker_l96e884, corner) == 0x114, "UnkWalker_l96e884 layout");
static_assert(__builtin_offsetof(UnkWalker_l96e884, field_0x13c) == 0x13c, "UnkWalker_l96e884 layout");

// Turns the direction along the edge the way the movement faces.
static inline void UpdateDirection_l96e884(UnkWalker_l96e884* self) {
    CVector2D facing_2d;
    Vector3 facing = self->movement->GetFacing();
    f32 x = self->normal.x;
    self->direction.x = self->normal.y;
    self->direction.y = -x;
    fn_710007b430(&facing_2d, reinterpret_cast<const CVector3D*>(&facing));
    f32 dot = self->direction.x * facing_2d.x + self->direction.y * facing_2d.y;
    if (dot < -0.001f || (dot < 0.001f && dot > -0.001f && !self->reversed)) {
        self->direction = CVector2D{-self->direction.x, -self->direction.y};
    }
}

static inline void SetAngle_l96e884(UnkWalker_l96e884* self, f32 angle) {
    self->angle = angle;
    if (self->turning) {
        f32 x = cosf(self->angle);
        f32 y = sinf(self->angle);
        self->normal.x = x;
        self->normal.y = y;
        UpdateDirection_l96e884(self);
    }
}

// Takes the last direction to be the other way round the polygon when it is.
static inline void UpdateReversed_l96e884(UnkWalker_l96e884* self, const Vector3& last) {
    UnkAI_l96e884* ai = self->owner->ai;
    if (ai->polygon.count == 0 || ai->polygon.count <= self->edge)
        return;
    bool reversed;
    if (self->turning) {
        f32 x = self->normal.x;
        f32 y = self->normal.y;
        CVector2D last_2d;
        fn_710007b430(&last_2d, reinterpret_cast<const CVector3D*>(&last));
        reversed = y * last_2d.x - x * last_2d.y >= 0.0f;
    } else {
        CVector2D last_2d = {last.x, last.y};
        u32 side = fn_71001186d8(reinterpret_cast<const UnkPolygon108*>(&ai->polygon), self->edge, &last_2d);
        if (side == 2)
            return;
        reversed = side == 0;
    }
    if (reversed != self->reversed)
        fn_710096eee8(reinterpret_cast<UnkUnit1442Step*>(self));
}

// Whether the angle is past the corner's limit, and by how much.
static inline bool IsPastCorner_l96e884(const UnkWalker_l96e884* self, f32& over) {
    if (self->IsAngleFalling()) {
        if (!(self->angle < self->min_angle))
            return false;
        over = self->min_angle - self->angle;
    } else {
        if (!(self->angle > self->max_angle))
            return false;
        over = self->angle - self->max_angle;
    }
    return true;
}

// Whether the joint leads on to another edge; `current` is the angle of this edge's normal then.
static inline bool PassJoint_l96e884(UnkWalker_l96e884* self, u32 joint, f32& current) {
    switch (joint) {
    case Joint_Turn:
        current = atan2f(self->normal.y, self->normal.x);
        self->angle = current;
        break;
    case Joint_Inner:
        current = atan2f(self->normal.y, self->normal.x);
        break;
    case Joint_Straight:
        current = atan2f(self->normal.y, self->normal.x);
        break;
    case Joint_End:
        if (!fn_71010cab0c(self->movement))
            self->movement->field_0x6f8 = 6;
        return false;
    default:
        return false;
    }
    return true;
}

// Whether the actor is on a track that keeps it on the edge it is on.
static inline bool KeepsEdge_l96e884(const UnkOwner_l96e884* owner) {
    UnkAnimationComponent* animation = owner->animation;
    if (!animation)
        return false;
    return fn_710117b348(animation, fn_7100d253f8()) || fn_710117b348(animation, fn_7100cf3508()) ||
           fn_710117b348(animation, fn_7100c287d8());
}

// Works the position out again;the result is the body's place, off the edge by its size.
static inline UnkVec2_l96e884 UpdatePosition_l96e884(UnkWalker_l96e884* self) {
    self->position.x = self->corner.x;
    self->position.y = self->corner.y;
    if (!self->turning) {
        CVector2D from_corner = Scale_l96e884(self->direction, self->ahead);
        self->position.x = from_corner.x + self->position.x;
        self->position.y = from_corner.y + self->position.y;
    }
    f32 offset = fn_7100977bec(reinterpret_cast<UnkFlagged*>(self->movement));
    const CVector2D& up = self->config->field_0x1b1 ? g_unk_710164b314 : self->normal;
    CVector2D away = Scale_l96e884(up, offset);
    return UnkVec2_l96e884(away.x + self->position.x, away.y + self->position.y);
}

UnkVec2_l96e884 fn_710096e884(UnkWalker_l96e884* self, const CVector2D& move) {
    f32 along = move.x * self->direction.x + move.y * self->direction.y;
    Vector3 last = self->last_direction;
    f32 distance = fabsf(along);
    if (distance > 1.1920929e-07f) {
        CVector2D last_2d;
        fn_710007b430(&last_2d, reinterpret_cast<const CVector3D*>(&last));
        self->backward = last_2d.x * move.x + last_2d.y * move.y < 1.1920929e-07f;
    }
    f32 delta = self->backward ? -distance : distance;
    if (along != 0.0f)
        UpdateReversed_l96e884(self, last);

    if (self->turning) {
        f32 radius = fn_7100977bec(reinterpret_cast<UnkFlagged*>(self->movement));
        f32 step = (self->IsAngleFalling() ? distance : -distance) / radius;
        SetAngle_l96e884(self, self->angle - step);
        f32 over;
        if (IsPastCorner_l96e884(self, over)) {
            over = radius * over;
            fn_710096db24(self);
            CVector2D rest = self->backward ? Scale_l96e884(self->direction, -over)
                                            : Scale_l96e884(self->direction, over);
            if (over >= 0.0f) {
                self->KeepDirection();
                if (LengthSquared_l96e884(move) >= LengthSquared_l96e884(rest))
                    return fn_710096e884(self, rest);
            }
        }
    } else {
        self->ahead = delta + self->ahead;
        self->behind = self->behind - delta;
        f32 left;
        u32 joint;
        f32 margin;
        if (self->backward) {
            left = self->ahead;
            joint = self->end_joint;
            margin = self->end_margin;
        } else {
            left = self->behind;
            joint = self->start_joint;
            margin = self->start_margin;
        }
        bool keeps_edge = KeepsEdge_l96e884(self->owner);
        // At a turn, an actor that keeps to its edge goes by the corner radius of its tuning, or by its own size.
        if (keeps_edge && joint == Joint_Turn) {
            margin = fn_7100977b20(self->movement);
            if (self->owner->ai->tuning->corner_radius > 0.0f)
                margin = self->owner->ai->tuning->corner_radius;
        }
        if (left + 0.1f < margin) {
            f32 over;
            if (self->backward) {
                over = self->ahead - margin;
                self->behind = self->behind + over;
                self->ahead = margin;
            } else {
                over = margin - self->behind;
                self->ahead = self->ahead - over;
                self->behind = margin;
            }
            CVector2D rest;
            f32 current;
            if (PassJoint_l96e884(self, joint, current)) {
                const CVector2D& next = self->backward ? self->end_normal : self->start_normal;
                UnkAim aim;
                aim.angle = atan2f(next.y, next.x);
                fn_710007a170(&aim, current);
                // When the edge is to be kept, only an edge that is nearly in line with it follows.
                if (!keeps_edge || fabsf(current - aim.angle) < 1.0f) {
                    fn_710096db24(self);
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
    }
    return UpdatePosition_l96e884(self);
}
