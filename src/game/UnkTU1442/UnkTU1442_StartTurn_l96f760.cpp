// Unit 1442 of tools/tu_map.py: starts a turn onto the next edge of the ground polygon when the owner stands at
// a corner: finds the edge, its direction and its neighbours, and hands the turn to the movement; without a turn
// it follows the turn track's animation.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include <new>

#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/UnkSegment2D.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAnimationComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkPolygon2D_l96e728.h"
#include "game/UnkPolygonEdgeQuery.h"
#include "game/UnkTU1442.h"
#include "game/UnkTU2523.h"
#include "game/UnkXformNode.h"
#include "game/malloc.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;

// The edge of `polygon` after `i`, or before it, wrapping at the ends.
// CLEANUP(steering): three empty barriers on the `i != 0` path: an arm of its own there, so that the last `- 1`, the
// store and the test after it are copied into both arms; three, as their number decides a store pair further up.
static inline u32 Neighbour(const UnkPolygon2D_l96e728& polygon, u32 i, bool forward) {
    if (forward)
        return i == polygon.EdgeCount() - 1 ? 0 : i + 1;
    u32 r = i;
    if (i == 0) {
        r = polygon.EdgeCount();
    } else {
        // An empty barrier: it keeps this arm a block of its own (see above).
        __asm__("");
        // The second of the three.
        __asm__("");
        // The third.
        __asm__("");
    }
    return r - 1;
}

struct UnkEdgeSelf_l96ac48;
struct UnkEdgeSelf_l96db24;
void fn_710096ac48(UnkEdgeSelf_l96ac48* self, bool* turned, f32* yaw);

struct UnkWalker_l96fe90;
void fn_710096e480(UnkEdgeSelf_l96db24* self, f32 angle);
void fn_710096fe90(UnkWalker_l96fe90* self);

// The side of an edge a signed distance lies on: none within the tolerance.
enum UnkEdgeSide_l96f760 : s32 { kFront = 1, kBack = 2, kNone = 3 };

static inline UnkEdgeSide_l96f760 SideOf(f32 d) {
    if (fabsf(d) <= 0.001f)
        return kNone;
    return d > 0.0f ? kFront : kBack;
}

static inline CVector2D Opposite(const CVector2D& v) {
    return CVector2D{-v.x, -v.y};
}

static inline bool IsNearZero(f32 v) {
    return v - 0.001f <= 0.0f && v + 0.001f >= 0.0f;
}

// The way along the polygon's edges: the owner's own, turned round when `reversed`.
static inline bool WalksForward(bool reversed, bool forward) {
    return reversed != forward;
}

struct UnkTurnAI_l96f760 {
    void** vtable;
    u8 pad_0x8[0x60];
    UnkPolygon2D_l96e728 polygon;  // 0x68

    void vf_0x5d0() { reinterpret_cast<void (*)(UnkTurnAI_l96f760*)>(vtable[0x5d0 / 8])(this); }
};

struct UnkTurnOwner_l96f760 {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
    u8 pad_0x94[0x220 - 0x38 - sizeof(Transform)];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x18];
    UnkTurnAI_l96f760* ai;  // 0x240

    bool PlaysTrack(const base::reflection::CClass* (*track)()) const {
        UnkAnimationComponent* component = animation;
        return component && fn_710117b348(component, track());
    }
};
static_assert(__builtin_offsetof(UnkTurnOwner_l96f760, ai) == 0x240, "ai");

struct UnkTurnMovement_l96f760 {
    void** vtable;
    u8 pad_0x8[0x1c11 - 0x8];
    bool field_0x1c11;
    bool field_0x1c12;

    Vector3 GetFacing() {
        return reinterpret_cast<Vector3 (*)(UnkTurnMovement_l96f760*)>(vtable[0x370 / 8])(this);
    }
};

// Listens to an animation component through its weak handle.
struct UnkTurnListener_l96f760 {
    u8 pad_0x0[0x18];
    UnkWeakRef ref;  // 0x18

    // Stops listening to what the handle refers to, and drops the handle.
    void Detach() {
        if (WeakHandle* handle = ref.handle) {
            if (UnkWeakTarget* target = handle->target)
                fn_710117b3f0(target, this);
            ResetRef(&ref.handle);
        }
    }
    // Listens to `animation` instead.
    void Attach(UnkWeakTarget* animation) {
        Detach();
        if (animation) {
            fn_7100316018(animation, &ref);
            fn_710117b3e8(ref.handle ? ref.handle->target : nullptr, this);
        }
    }
};

// A segment as the object keeps it: UnkSegment2D without its last word.
struct UnkEdgeSlot_l96f760 {
    CVector2D start;
    CVector2D end;
    f32 length;

    UnkSegment2D* Get() { return reinterpret_cast<UnkSegment2D*>(this); }
    void operator=(const UnkSegment2D& seg) { fn_7100125b44(Get(), &seg); }
};

struct UnkTurnSelf_l96f760 {
    u8 pad_0x0[0x30];
    UnkTurnOwner_l96f760* owner;        // 0x30
    UnkTurnMovement_l96f760* movement;  // 0x38
    u8 pad_0x40[0x49];
    bool forward;  // 0x89
    u8 pad_0x8a[2];
    CVector2D corner;  // 0x8c
    u8 pad_0x94[8];
    u32 edge;  // 0x9c
    u8 pad_0xa0[8];
    bool turning;  // 0xa8
    u8 pad_0xa9[3];
    f32 yaw;  // 0xac
    u8 pad_0xb0[8];
    UnkEdgeSlot_l96f760 current;   // 0xb8
    UnkEdgeSlot_l96f760 next;      // 0xcc
    UnkEdgeSlot_l96f760 previous;  // 0xe0
    CVector2D direction;           // 0xf4
    CVector2D normal;              // 0xfc
    CVector2D next_normal;         // 0x104
    CVector2D previous_normal;     // 0x10c
    CVector2D turn_corner;         // 0x114
    u8 pad_0x11c[8];
    bool reversed;  // 0x124
    u8 pad_0x125[3];
    CVector2D field_0x128;
    CVector3D turn_direction;  // 0x130
    bool field_0x13c;
    u8 pad_0x13d[0xc48 - 0x13d];
    bool started;  // 0xc48
    u8 pad_0xc49[7];
    UnkTurnListener_l96f760 listener;  // 0xc50

    // The current edge's normal, or the owner's up axis when the edge has no length.
    void CurrentNormal(CVector2D* out) {
        if (IsNearZero(fn_7100125fbc(current.Get()))) {
            const base::math::Matrix44& m = owner->xform.GetMatrix();
            Vector3 up(m.m[1], m.m[5], m.m[9]);
            fn_710007b430(out, reinterpret_cast<const CVector3D*>(&up));
        } else {
            new (out) UnkVec2Result(fn_7100125e78(current.Get()));
        }
    }
    void TakeNormal() {
        CVector2D n;
        CurrentNormal(&n);
        normal.x = n.x;
        normal.y = n.y;
    }

    // Takes the direction along the current edge that runs the way the movement faces; square to it, `forward`
    // decides.
    void TakeDirection() {
        Vector3 facing = movement->GetFacing();
        CVector2D along = {normal.y, -normal.x};
        direction.x = along.x;
        direction.y = along.y;
        CVector2D dir;
        fn_710007b430(&dir, reinterpret_cast<const CVector3D*>(&facing));
        f32 dot = direction.x * dir.x + direction.y * dir.y;
        if (dot < -0.001f || (dot < 0.001f && dot > -0.001f && !forward)) {
            direction.x = -direction.x;
            direction.y = -direction.y;
        }
    }
};
static_assert(__builtin_offsetof(UnkTurnSelf_l96f760, reversed) == 0x124, "reversed");
static_assert(__builtin_offsetof(UnkTurnSelf_l96f760, listener) == 0xc50, "listener");

static inline void SetNormal(CVector2D& out, const UnkSegment2D* edge) {
    UnkVec2Result n = fn_7100125e78(edge);
    out.x = n.x;
    out.y = n.y;
}

void fn_710096f760(UnkTurnSelf_l96f760* self) {
    UnkTurnMovement_l96f760* movement = self->movement;
    if (!movement->field_0x1c11) {
        movement->field_0x1c12 = true;
        return;
    }

    if (self->owner->PlaysTrack(fn_7100d253f8))
        fn_710096ac48(reinterpret_cast<UnkEdgeSelf_l96ac48*>(self), &self->turning, &self->yaw);

    bool started = false;
    if (self->turning) {
        UnkTurnAI_l96f760* ai = self->owner->ai;
        UnkPolygon2D_l96e728* polygon = &ai->polygon;
        s32 edge = -1;
        f32 t = 0.0f;
        CVector2D point;
        {
            Vector3 pos = fn_7100d7c7a0(reinterpret_cast<const UnkEntityCollided*>(self->owner));
            fn_710007b430(&point, reinterpret_cast<const CVector3D*>(&pos));
        }
        fn_7100117f98(reinterpret_cast<const UnkPolygon2D*>(polygon), &point, &edge, &t, &self->corner, nullptr,
                      !self->forward, UnkPointFilter(), UnkEdgeVisitor());

        UnkEdgeSide_l96f760 side;
        if (self->reversed) {
            self->current = fn_710096e728(polygon, edge, self->forward);
            self->TakeNormal();
            self->TakeDirection();
            self->previous = polygon->Edge(edge);
            SetNormal(self->previous_normal, self->previous.Get());
            CVector2D back = Opposite(self->direction);
            side = SideOf(back.x * self->previous_normal.x + back.y * self->previous_normal.y);
            self->edge = Neighbour(*polygon, edge, WalksForward(!self->reversed, self->forward));
        } else {
            self->current = polygon->Edge(edge);
            self->TakeNormal();
            self->TakeDirection();
            self->next = fn_710096e728(polygon, edge, WalksForward(self->reversed, self->forward));
            SetNormal(self->next_normal, self->next.Get());
            side = SideOf(self->direction.x * self->next_normal.x + self->direction.y * self->next_normal.y);
            self->edge = edge;
            self->previous = fn_710096e728(polygon, edge, WalksForward(!self->reversed, self->forward));
            SetNormal(self->previous_normal, self->previous.Get());
        }

        if (side == kFront) {
            self->field_0x128.x = 0.0f;
            self->field_0x128.y = 0.0f;
            self->turn_corner.x = self->corner.x;
            self->turn_corner.y = self->corner.y;
            fn_710096e480(reinterpret_cast<UnkEdgeSelf_l96db24*>(self), self->yaw);
            self->turn_direction.x = self->direction.x;
            self->turn_direction.y = self->direction.y;
            self->turn_direction.z = 0.0f;
            self->field_0x13c = false;
            started = true;
        } else {
            self->turning = false;
        }
    } else if (self->owner->PlaysTrack(fn_7100d2b3a8)) {
        self->listener.Attach(reinterpret_cast<UnkWeakTarget*>(self->owner->animation));
    }
    if (!started)
        fn_710096fe90(reinterpret_cast<UnkWalker_l96fe90*>(self));

    fn_710096cdec(reinterpret_cast<char*>(self), false);
    if (UnkTurnAI_l96f760* ai = self->owner->ai)
        ai->vf_0x5d0();
    self->started = true;
}
