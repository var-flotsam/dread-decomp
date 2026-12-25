// Unit 1442 of tools/tu_map.py: puts the owner on the edge it goes to next: takes the edge, steps the index along the
// path, and, when a turn was waiting, turns the owner and its movement to face along the edge.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVectorOps.h"
#include "base/math/IsNear.h"
#include "base/math/UnkSegment2D.h"
#include "base/math/Vector3.h"
#include "game/UnkPath442.h"
#include "game/UnkTU54.h"
#include "game/UnkXformNode.h"
#include "game/malloc.h"
#include "types.h"

using base::math::CVector2D;
using base::math::Vector3;

struct UnkEdgeAI_l96db24 {
    u8 pad_0x0[0x68];
    UnkPath442 path;  // 0x68
};

struct UnkEdgeOwner_l96db24 {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
    u8 pad_0x94[0x1ac];
    UnkEdgeAI_l96db24* ai;  // 0x240
    u8 pad_0x248[0x178];
    bool turned;  // 0x3c0
};
static_assert(__builtin_offsetof(UnkEdgeOwner_l96db24, turned) == 0x3c0, "layout");

struct UnkEdgeMovement_l96db24 {
    void** vtable;
    u8 pad_0x8[0x50];
    Vector3 velocity;  // 0x58
    u8 pad_0x64[0xc];
    Vector3 last_velocity;  // 0x70

    void SetDirection(const Vector3* direction) {
        reinterpret_cast<void (*)(UnkEdgeMovement_l96db24*, const Vector3*)>(vtable[0x208 / 8])(this, direction);
    }
    void KeepVelocity() {
        if (!(IsNear(velocity.x, 0.0f) && IsNear(velocity.y, 0.0f) && IsNear(velocity.z, 0.0f)))
            last_velocity = velocity;
    }
};

struct UnkEdgeConfig_l96db24 {
    u8 pad_0x0[0x1b1];
    bool field_0x1b1;
    bool field_0x1b2;
};

// A segment as the state keeps it, without UnkSegment2D's last word.
struct UnkKeptSegment_l96db24 {
    CVector2D start;
    CVector2D end;
    f32 length;

    UnkSegment2D* Segment() { return reinterpret_cast<UnkSegment2D*>(this); }

    // The unit direction along the segment, flat.
    Vector3 Direction() const {
        CVector2D direction = end - start;
        const f32 size = Length(direction);
        if (size != 0.0f) {
            const f32 inverse = 1.0f / size;
            direction.x *= inverse;
            direction.y *= inverse;
        }
        return Vector3(direction.x, direction.y, 0.0f);
    }
};

// The way along the polygon's edges: the owner's own, turned round when `reversed`.
static inline bool WalksForward(bool reversed, bool forward) {
    return reversed != forward;
}

inline u32 NextEdge_l96db24(const UnkPath442& path, u32 edge, bool forward) {
    if (forward)
        return path.SegmentCount() - 1 == edge ? 0 : edge + 1;
    return (edge == 0 ? path.SegmentCount() : edge) - 1;
}

struct UnkEdgeSelf_l96db24 {
    u8 pad_0x0[0x30];
    UnkEdgeOwner_l96db24* owner;        // 0x30
    UnkEdgeMovement_l96db24* movement;  // 0x38
    UnkEdgeConfig_l96db24* config;      // 0x40
    u8 pad_0x48[0x41];
    bool forward;  // 0x89
    u8 pad_0x8a[0xa];
    u32 next_turn;      // 0x94
    u32 previous_turn;  // 0x98
    u32 edge;           // 0x9c
    u8 pad_0xa0[0x8];
    bool turns;  // 0xa8
    u8 pad_0xa9[0xf];
    UnkKeptSegment_l96db24 segment;   // 0xb8
    UnkKeptSegment_l96db24 next;      // 0xcc
    UnkKeptSegment_l96db24 previous;  // 0xe0
    u8 pad_0xf4[0x8];
    CVector2D facing;  // 0xfc
    u8 pad_0x104[0x20];
    u8 reversed;  // 0x124
    f32 start_value;  // 0x128
    f32 end_value;    // 0x12c

    void TakeSegment() {
        UnkKeptSegment_l96db24& taken = reversed ? previous : next;
        fn_7100125b44(segment.Segment(), taken.Segment());
    }

    // Steps the edge's index along the path.
    void StepEdge(const UnkPath442& path, u8 backwards) {
        edge = NextEdge_l96db24(path, edge, WalksForward(backwards, forward));
    }

    // The value of the edge counts from its start, or up to its end when the owner went round `backwards`.
    void TakeValues(const UnkPath442& path, u8 backwards) {
        start_value = backwards == 0 ? fn_710035e544(&path, edge) : 0.0f;
        end_value = reversed ? fn_710035e544(&path, edge) : 0.0f;
    }
};
static_assert(__builtin_offsetof(UnkEdgeSelf_l96db24, segment) == 0xb8, "layout");
static_assert(__builtin_offsetof(UnkEdgeSelf_l96db24, end_value) == 0x12c, "layout");

void fn_710096dfb8(char* self, u32 flag);
void fn_710096e480(UnkEdgeSelf_l96db24* self, f32 angle);

inline Vector3 Opposite_l96db24(const Vector3& v) {
    return Vector3(-v.x, -v.y, -v.z);
}

inline Vector3 WrappedAngles_l96db24(f32 x, f32 y, f32 z) {
    const Vector3 angles(x, y, z);
    return WrapAngles3ToPi(&angles);
}

void fn_710096db24(UnkEdgeSelf_l96db24* self) {
    const UnkPath442& path = self->owner->ai->path;
    if (self->turns) {
        self->TakeSegment();
        const u8 backwards = self->reversed;
        if (backwards == 0)
            self->StepEdge(path, backwards);
        self->TakeValues(path, backwards);

        {
            UnkEdgeMovement_l96db24* movement = self->movement;
            const Vector3 direction =
                self->forward ? self->segment.Direction() : Opposite_l96db24(self->segment.Direction());
            movement->SetDirection(&direction);
        }
        self->movement->KeepVelocity();

        const UnkVec2Result normal = fn_7100125e78(self->segment.Segment());
        const f32 roll = atan2f(normal.y, normal.x) - 1.5707964f;
        const Vector3 angles = WrappedAngles_l96db24(0.0f, self->forward ? 1.5707964f : -1.5707964f, roll);
        UnkEdgeOwner_l96db24* owner = self->owner;
        owner->xform.SetAngle(angles);
        owner->turned = true;
        self->turns = false;
        fn_710096dfb8(reinterpret_cast<char*>(self), 1);
        return;
    }

    switch (self->reversed ? self->previous_turn : self->next_turn) {
        case 2:
        case 3: {
            self->TakeSegment();
            const u8 backwards = self->reversed;
            self->StepEdge(path, backwards);
            self->TakeValues(path, backwards);
            fn_710096dfb8(reinterpret_cast<char*>(self), 1);
            break;
        }
        case 1:
            fn_710096e480(self, atan2f(self->facing.y, self->facing.x));
            if (self->config->field_0x1b1 || self->config->field_0x1b2)
                fn_710096db24(self);
            break;
    }
}
