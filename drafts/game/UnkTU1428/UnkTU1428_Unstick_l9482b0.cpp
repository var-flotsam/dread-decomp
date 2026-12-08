// Unit 1428 (CMorphBallMovement): when enabled, probes at the ball's place; on a hit, moves the ball's
// transform out along the contact normal by its radius, or back along the other direction if still blocked.
// Names and layouts are placeholders.
#include "base/RefCounted.h"
#include "types.h"

// A counted handle to the object hit, which it holds at +0x10 (null once the object is gone).
struct UnkHitHandle_l9482b0 : base::RefCounted {
    void* target;
};

template <typename T>
struct UnkHeldRef_l9482b0 {
    T* ptr;
    ~UnkHeldRef_l9482b0() {
        if (T* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
};

struct UnkPoint_l9482b0 {
    f32 x, y, z;
};

struct UnkProbeResult_l9482b0 {
    UnkHeldRef_l9482b0<UnkHitHandle_l9482b0> hit;
    UnkHeldRef_l9482b0<base::RefCounted> other;
    u8 pad_0x10[4];
    UnkPoint_l9482b0 point;
    UnkPoint_l9482b0 back;
    UnkPoint_l9482b0 normal;
    u8 pad_0x38[0x10];

    bool Hits() const { return hit.ptr && hit.ptr->target; }
};
static_assert(sizeof(UnkProbeResult_l9482b0) == 0x48, "");

struct UnkShape_l9482b0;
struct UnkShapeVtbl_l9482b0 {
    void* pad_0x0[3];
    s32 (*GetKind)(UnkShape_l9482b0* self);
};
struct UnkShape_l9482b0 {
    UnkShapeVtbl_l9482b0* vtbl;
    u8 pad_0x8[0xa0];
    f32 radius;
};

struct UnkCollider_l9482b0 {
    u8 pad_0x0[0x158];
    UnkShape_l9482b0* shape;
};

// The ball's transform: a 3x4 matrix whose translation column is at +0x44, +0x54 and +0x64.
struct UnkTransform_l9482b0 {
    u8 pad_0x0[0x44];
    f32 x;
    u8 pad_0x48[0xc];
    f32 y;
    u8 pad_0x58[0xc];
    f32 z;
    u8 pad_0x68[0x348];
    bool dirty;
};
static_assert(__builtin_offsetof(UnkTransform_l9482b0, dirty) == 0x3b0, "");

struct UnkMovement_l9482b0;
struct UnkMovementVtbl_l9482b0 {
    void* pad_0x0[85];
    UnkCollider_l9482b0* (*GetCollider)(UnkMovement_l9482b0* self);
};

struct UnkMovement_l9482b0;
UnkProbeResult_l9482b0 fn_710094848c(UnkMovement_l9482b0* self);

struct UnkMovement_l9482b0 {
    UnkMovementVtbl_l9482b0* vtbl;
    u8 pad_0x8[0x28];
    UnkTransform_l9482b0* transform;
    u8 pad_0x38[0x2509];
    bool enabled;

    bool IsBlocked() { return fn_710094848c(this).Hits(); }
};
static_assert(__builtin_offsetof(UnkMovement_l9482b0, enabled) == 0x2541, "");

void fn_71009482b0(UnkMovement_l9482b0* self) {
    if (!self->enabled)
        return;

    UnkProbeResult_l9482b0 result = fn_710094848c(self);
    if (!result.Hits())
        return;

    UnkShape_l9482b0* shape = self->vtbl->GetCollider(self)->shape;
    UnkShape_l9482b0* ball = shape->vtbl->GetKind(shape) == 2 ? shape : nullptr;

    f32 radius = ball->radius;
    const UnkPoint_l9482b0 point = result.point;
    f32 x = radius * result.normal.x + point.x;
    f32 y = radius * result.normal.y + point.y;
    f32 z = radius * result.normal.z + point.z;
    UnkTransform_l9482b0* transform = self->transform;
    transform->dirty = true;
    transform->x = x;
    transform->y = y;
    transform->z = z;

    if (self->IsBlocked()) {
        radius = ball->radius;
        x = point.x - radius * result.back.x;
        y = point.y - radius * result.back.y;
        z = point.z - radius * result.back.z;
        transform = self->transform;
        transform->x = x;
        transform->y = y;
        transform->z = z;
        transform->dirty = true;
    }
}
