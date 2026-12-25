// Unit 1442: turns the owner to `angle`: steps the index to the next or previous edge of the AI's path, moves
// the position along the vector at +0xf4, sets the direction and that vector again, and resets the segment to the
// new position.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "game/UnkTU54.h"
#include "game/UnkXformNode.h"
#include "game/malloc.h"
#include "types.h"

using base::math::CVector2D;

// The AI, with its path: `count` points, closed or not.
struct UnkWalkAI_l96e480 {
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

struct UnkWalkActor_l96e480 {
    u8 pad_0x0[0x240];
    UnkWalkAI_l96e480* ai;  // 0x240
};

struct UnkWalkMovement_l96e480 {
    void** vtable;
    u8 pad_0x8[0x38];
    base::math::Vector3 field_0x40;

    base::math::Vector3 vf_0x370() { return reinterpret_cast<base::math::Vector3 (*)(UnkWalkMovement_l96e480*)>(vtable[0x370 / 8])(this); }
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
    UnkWalkActor_l96e480* owner;  // 0x30
    UnkWalkMovement_l96e480* movement;  // 0x38
    u8 pad_0x40[0x49];
    u8 forward;  // 0x89
    u8 pad_0x8a[0x12];
    u32 edge;  // 0x9c
    u8 pad_0xa0[8];
    bool turns;  // 0xa8
    f32 angle;  // 0xac
    f32 angle_from;  // 0xb0
    f32 angle_to;  // 0xb4
    UnkWalkSegment_l96e480 segment;  // 0xb8
    UnkWalkSegment_l96e480 next;  // 0xcc
    UnkWalkSegment_l96e480 previous;  // 0xe0
    CVector2D field_0xf4;
    CVector2D facing;  // 0xfc
    CVector2D field_0x104;
    CVector2D field_0x10c;
    CVector2D position;  // 0x114
    u8 pad_0x11c[8];
    u8 reversed;  // 0x124
    u8 pad_0x125[7];
    f32 end_value;  // 0x12c

    // Whether the index steps up along the path's edges.
    bool Advancing() const { return (reversed != 0) ^ (forward != 0); }

    void SetAngles(const f32& from, const f32& to) {
        angle_from = from;
        angle_to = to;
    }
    void Flip() {
        field_0xf4.x = -field_0xf4.x;
        field_0xf4.y = -field_0xf4.y;
    }
};
static_assert(__builtin_offsetof(UnkWalker_l96e480, end_value) == 0x12c, "UnkWalker layout");

static inline bool IsNearZero(f32 v) { return v < 0.001f && v > -0.001f; }

static inline void CopySegment(UnkWalkSegment_l96e480& from, UnkWalkSegment_l96e480& to) {
    fn_7100125b44(to.AsSegment(), from.AsSegment());
}

// Sets the vector at +0xf4: the facing turned a quarter turn, on the side of the vector slot 0x370 gives.
static inline void UpdateVector(UnkWalker_l96e480* self) {
    base::math::Vector3 given = self->movement->vf_0x370();
    self->field_0xf4.x = self->facing.y;
    self->field_0xf4.y = -self->facing.x;
    CVector2D flat;
    fn_710007b430(&flat, reinterpret_cast<const base::math::CVector3D*>(&given));
    f32 dot = self->field_0xf4.x * flat.x + self->field_0xf4.y * flat.y;
    if (dot < -0.001f)
        self->Flip();
    else if (IsNearZero(dot) && !self->forward)
        self->Flip();
}

struct UnkEdgeSelf_l96db24;

void fn_710096e480(UnkEdgeSelf_l96db24* edge_self, f32 angle) {
    UnkWalker_l96e480* self = reinterpret_cast<UnkWalker_l96e480*>(edge_self);
    self->angle = angle;
    // The angles the corner lies between, each within half a turn of the new one.
    const CVector2D& saved = self->reversed ? self->field_0x10c : self->field_0x104;
    f32 from = atan2f(saved.y, saved.x);
    f32 to = atan2f(self->facing.y, self->facing.x);
    fn_710007a170(reinterpret_cast<UnkAim*>(&from), self->angle);
    fn_710007a170(reinterpret_cast<UnkAim*>(&to), self->angle);
    bool advancing = self->Advancing();
    self->SetAngles(advancing ? from : to, advancing ? to : from);

    if (self->reversed) {
        UnkWalkAI_l96e480* ai = self->owner->ai;
        CopySegment(self->segment, self->next);
        const u32 edge = self->edge;
        if (self->Advancing())
            self->edge = ai->EdgeCount() - 1 == edge ? 0 : edge + 1;
        else
            self->edge = edge == 0 ? ai->EdgeCount() - 1 : edge - 1;
        self->field_0x104.x = self->facing.x;
        self->field_0x104.y = self->facing.y;
    } else {
        CopySegment(self->segment, self->previous);
        self->field_0x10c.x = self->facing.x;
        self->field_0x10c.y = self->facing.y;
    }

    self->turns = true;
    self->position.x = self->end_value * self->field_0xf4.x + self->position.x;
    self->position.y = self->end_value * self->field_0xf4.y + self->position.y;
    self->facing = CVector2D{cosf(self->angle), sinf(self->angle)};
    UpdateVector(self);

    self->movement->field_0x40 = base::math::Vector3(0.0f, 0.0f, 0.0f);
    UnkSegment2D segment(self->position, self->position);
    fn_7100125b44(self->segment.AsSegment(), &segment);
}
