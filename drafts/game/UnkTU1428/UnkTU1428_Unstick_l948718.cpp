// Unit 1428 (CMorphBallMovement): probes at a position; on a hit, pushes the position out along the
// contact normal by the ball radius, and if that is still blocked, back along the other direction.
// Names and layouts are placeholders.
#include "base/RefCounted.h"
#include "types.h"

struct UnkVec3_l948718 {
    f32 x, y, z;
};

// A counted handle to the object hit, which it holds at +0x10 (null once the object is gone).
struct UnkHitHandle_l948718 : base::RefCounted {
    void* target;
};

template <typename T>
struct UnkHeldRef_l948718 {
    T* ptr;
    ~UnkHeldRef_l948718() {
        if (T* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
};

struct UnkProbeResult_l948718 {
    UnkHeldRef_l948718<UnkHitHandle_l948718> hit;
    UnkHeldRef_l948718<base::RefCounted> other;
    u8 pad_0x10[4];
    UnkVec3_l948718 point;
    UnkVec3_l948718 back;
    UnkVec3_l948718 normal;
    u8 pad_0x38[0x10];

    bool Hits() const { return hit.ptr && hit.ptr->target; }
};
static_assert(sizeof(UnkProbeResult_l948718) == 0x48, "");

struct UnkShape_l948718;
struct UnkShapeVtbl_l948718 {
    void* pad_0x0[3];
    s32 (*GetKind)(UnkShape_l948718* self);
};
struct UnkShape_l948718 {
    UnkShapeVtbl_l948718* vtbl;
    u8 pad_0x8[0xa0];
    f32 radius;
};

struct UnkCollider_l948718 {
    u8 pad_0x0[0x158];
    UnkShape_l948718* shape;
};

struct UnkMovement_l948718;
struct UnkMovementVtbl_l948718 {
    void* pad_0x0[67];
    void (*OnProbeHit)(UnkMovement_l948718* self, UnkProbeResult_l948718* result);
    void* pad_0x220[17];
    UnkCollider_l948718* (*GetCollider)(UnkMovement_l948718* self);
};
struct UnkMovement_l948718;
UnkProbeResult_l948718 fn_71009488d8(UnkMovement_l948718* self, UnkVec3_l948718* pos);

struct UnkMovement_l948718 {
    UnkMovementVtbl_l948718* vtbl;

    bool IsBlocked(UnkVec3_l948718* pos) { return fn_71009488d8(this, pos).Hits(); }
};

void fn_7100948718(UnkMovement_l948718* self, UnkVec3_l948718* pos) {
    UnkProbeResult_l948718 result = fn_71009488d8(self, pos);
    if (!result.Hits())
        return;

    self->vtbl->OnProbeHit(self, &result);
    UnkShape_l948718* shape = self->vtbl->GetCollider(self)->shape;
    UnkShape_l948718* ball = shape->vtbl->GetKind(shape) == 2 ? shape : nullptr;

    f32 radius = ball->radius;
    f32 x = radius * result.normal.x + result.point.x;
    f32 y = radius * result.normal.y + result.point.y;
    f32 z = radius * result.normal.z + result.point.z;
    pos->x = x;
    pos->y = y;
    pos->z = z;

    if (self->IsBlocked(pos)) {
        radius = ball->radius;
        x = result.point.x - radius * result.back.x;
        y = result.point.y - radius * result.back.y;
        z = result.point.z - radius * result.back.z;
        pos->x = x;
        pos->y = y;
        pos->z = z;
    }
}
