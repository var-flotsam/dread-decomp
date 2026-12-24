// Unit 1442: turns the walker to `angle` along its path, stepping to the next or previous edge of the polygon it
// follows, moves it by its speed, recomputes its direction and the normal that faces its owner, and resets its
// segment to its new position. Names and layouts are placeholders.
#include <math.h>

#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "game/UnkTU54.h"
#include "game/UnkXformNode.h"
#include "game/malloc.h"
#include "types.h"

using base::math::CVector2D;

// The polygon the walker follows: `count` points, closed or not.
struct UnkWalkPolygon_l96e480 {
    u8 pad_0x0[0x70];
    u32 count;  // 0x70
    u8 pad_0x74[0x20];
    u8 closed;  // 0x94

    u32 EdgeCount() const {
        u32 edges = count;
        if (closed == 0 && edges != 0)
            --edges;
        return edges;
    }
};

struct UnkWalkPath_l96e480 {
    u8 pad_0x0[0x240];
    UnkWalkPolygon_l96e480* polygon;  // 0x240
};

struct UnkWalkOwner_l96e480 {
    void** vtable;
    u8 pad_0x8[0x38];
    base::math::Vector3 velocity;  // 0x40

    base::math::Vector3 vf_0x370() { return reinterpret_cast<base::math::Vector3 (*)(UnkWalkOwner_l96e480*)>(vtable[0x370 / 8])(this); }
};

// The first 0x14 bytes of an UnkSegment2D (its points and cached length), as the walker keeps them.
struct UnkWalkSegment_l96e480 {
    CVector2D start;
    CVector2D end;
    f32 length;

    UnkSegment2D* AsSegment() { return reinterpret_cast<UnkSegment2D*>(this); }
};

struct UnkWalker_l96e480 {
    u8 pad_0x0[0x30];
    UnkWalkPath_l96e480* path;  // 0x30
    UnkWalkOwner_l96e480* owner;  // 0x38
    u8 pad_0x40[0x49];
    u8 reversed;  // 0x89
    u8 pad_0x8a[0x12];
    u32 edge;  // 0x9c
    u8 pad_0xa0[8];
    bool moved;  // 0xa8
    f32 angle;  // 0xac
    f32 angle_from;  // 0xb0
    f32 angle_to;  // 0xb4
    UnkWalkSegment_l96e480 segment;  // 0xb8
    UnkWalkSegment_l96e480 forward_segment;  // 0xcc
    UnkWalkSegment_l96e480 backward_segment;  // 0xe0
    CVector2D normal;  // 0xf4
    CVector2D direction;  // 0xfc
    CVector2D forward_direction;  // 0x104
    CVector2D backward_direction;  // 0x10c
    CVector2D position;  // 0x114
    u8 pad_0x11c[8];
    u8 forward;  // 0x124
    u8 pad_0x125[7];
    f32 speed;  // 0x12c

    // Whether the walker steps forward along the polygon's edges.
    bool Advancing() const { return (forward != 0) ^ (reversed != 0); }

    void SetAngles(const f32& from, const f32& to) {
        angle_from = from;
        angle_to = to;
    }
    void FlipNormal() {
        normal.x = -normal.x;
        normal.y = -normal.y;
    }
};
static_assert(__builtin_offsetof(UnkWalker_l96e480, speed) == 0x12c, "UnkWalker layout");

static inline bool IsNearZero(f32 v) { return v < 0.001f && v > -0.001f; }

static inline void CopySegment(UnkWalkSegment_l96e480& from, UnkWalkSegment_l96e480& to) {
    fn_7100125b44(to.AsSegment(), from.AsSegment());
}

// Sets the normal: the direction turned a quarter turn, on the side the owner is.
static inline void UpdateNormal(UnkWalker_l96e480* self) {
    base::math::Vector3 owner_pos = self->owner->vf_0x370();
    self->normal.x = self->direction.y;
    self->normal.y = -self->direction.x;
    CVector2D to_owner;
    fn_710007b430(&to_owner, reinterpret_cast<const base::math::CVector3D*>(&owner_pos));
    f32 dot = self->normal.x * to_owner.x + self->normal.y * to_owner.y;
    if (dot < -0.001f)
        self->FlipNormal();
    else if (IsNearZero(dot) && !self->reversed)
        self->FlipNormal();
}

struct UnkEdgeSelf_l96db24;

void fn_710096e480(UnkEdgeSelf_l96db24* edge_self, f32 angle) {
    UnkWalker_l96e480* self = reinterpret_cast<UnkWalker_l96e480*>(edge_self);
    self->angle = angle;
    // The angles the corner lies between, each within half a turn of the new one.
    const CVector2D& saved = self->forward ? self->backward_direction : self->forward_direction;
    f32 from = atan2f(saved.y, saved.x);
    f32 to = atan2f(self->direction.y, self->direction.x);
    fn_710007a170(reinterpret_cast<UnkAim*>(&from), self->angle);
    fn_710007a170(reinterpret_cast<UnkAim*>(&to), self->angle);
    bool advancing = self->Advancing();
    self->SetAngles(advancing ? from : to, advancing ? to : from);

    if (self->forward) {
        UnkWalkPolygon_l96e480* polygon = self->path->polygon;
        CopySegment(self->segment, self->forward_segment);
        const u32 edge = self->edge;
        if (self->Advancing())
            self->edge = polygon->EdgeCount() - 1 == edge ? 0 : edge + 1;
        else
            self->edge = edge == 0 ? polygon->EdgeCount() - 1 : edge - 1;
        self->forward_direction.x = self->direction.x;
        self->forward_direction.y = self->direction.y;
    } else {
        CopySegment(self->segment, self->backward_segment);
        self->backward_direction.x = self->direction.x;
        self->backward_direction.y = self->direction.y;
    }

    self->moved = true;
    self->position.x = self->speed * self->normal.x + self->position.x;
    self->position.y = self->speed * self->normal.y + self->position.y;
    self->direction = CVector2D{cosf(self->angle), sinf(self->angle)};
    UpdateNormal(self);

    self->owner->velocity = base::math::Vector3(0.0f, 0.0f, 0.0f);
    UnkSegment2D segment(self->position, self->position);
    fn_7100125b44(self->segment.AsSegment(), &segment);
}
