// CPowerBombMovement's unit (tools/tu_map.py unit 1612): the power bomb touches an actor, and sends the
// actor's receiver its damage request with the owner moved to the hit point.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/global/CRntVector.h"
#include "game/CWeaponMovement.h"
#include "game/UnkTU1370.h"
#include "game/UnkXformNode.h"
#include "types.h"

struct UnkPbHitSource_laaeb6c {
    u8 pad_0x0[0x10];
    void* field_0x10;
};

struct UnkPbHitData_laaeb6c {
    UnkPbHitSource_laaeb6c* source;
    u8 pad_0x8[0xc];
    base::math::Vector3 point;  // 0x14
    u8 pad_0x20[0xc];
    base::math::Vector3 normal;  // 0x2c
    u8 pad_0x38[4];
    u8 flags;  // 0x3c
};

struct UnkPbRequest_laaeb6c {
    u8 pad_0x0[0x60];
    void* field_0x60;
    s32 field_0x68;
    base::math::Vector3 origin;  // 0x6c
    base::math::Vector3 dir;     // 0x78
    base::math::Vector3 back;    // 0x84
    u32 field_0x90;
    u32 field_0x94;
    u8 pad_0x98[0x100 - 0x98];
};

struct UnkPbOwner_laaeb6c {
    u8 pad_0x0[0x44];
    f32 x;  // 0x44
    u8 pad_0x48[0xc];
    f32 y;  // 0x54
    u8 pad_0x58[0xc];
    f32 z;  // 0x64
    u8 pad_0x68[0x3b0 - 0x68];
    bool field_0x3b0;

    base::math::Vector3 GetPosition() const { return base::math::Vector3(x, y, z); }
    void SetPosition(const base::math::Vector3& position) {
        x = position.x;
        y = position.y;
        z = position.z;
        field_0x3b0 = true;
    }
};

struct UnkPbReceiver_laaeb6c {
    void** vtable;
    u8 pad_0x8[0x48];
    f32 field_0x50;
    f32 field_0x54;

    s32 vf_0x188(UnkPbRequest_laaeb6c* request) {
        return reinterpret_cast<s32 (*)(UnkPbReceiver_laaeb6c*, UnkPbRequest_laaeb6c*)>(vtable[0x188 / 8])(
            this, request);
    }
    s32 vf_0x190(UnkPbOwner_laaeb6c* owner, UnkPbRequest_laaeb6c* request, UnkPbHitData_laaeb6c* hit) {
        return reinterpret_cast<s32 (*)(UnkPbReceiver_laaeb6c*, UnkPbOwner_laaeb6c*, UnkPbRequest_laaeb6c*,
                                        UnkPbHitData_laaeb6c*)>(vtable[0x190 / 8])(this, owner, request, hit);
    }
};

struct UnkPbTargetActor_laaeb6c {
    u8 pad_0x0[0x44];
    f32 x;  // 0x44
    u8 pad_0x48[0xc];
    f32 y;  // 0x54
    u8 pad_0x58[0x1b8 - 0x58];
    UnkPbReceiver_laaeb6c* field_0x1b8;
};

struct UnkPbCollideMovement_laaeb6c;

struct UnkPbCollideMovementVtbl_laaeb6c {
    void* slots[0x2a8 / 8];
    void (*vf_0x2a8)(UnkPbCollideMovement_laaeb6c* self, UnkPbTargetActor_laaeb6c* actor,
                     UnkPbHitData_laaeb6c* hit);
};

struct UnkPbCollideMovement_laaeb6c {
    UnkPbCollideMovementVtbl_laaeb6c* vtbl;
    u8 pad_0x8[0x28];
    UnkPbOwner_laaeb6c* owner;  // 0x30
    u8 pad_0x38[0x348 - 0x38];
    UnkPbRequest_laaeb6c request;  // 0x348
    u8 pad_0x448[0x4b8 - 0x448];
    base::global::CRntVector<base::math::Vector3> points;  // 0x4b8, where the bomb has already hit
};

static inline bool IsNear(f32 a, f32 b, f32 eps) {
    f32 low = a - eps;
    f32 high = a + eps;
    return (low <= b) & (high >= b);
}

static inline bool IsNear(const base::math::Vector3& a, const base::math::Vector3& b, f32 eps) {
    return IsNear(a.x, b.x, eps) && IsNear(a.y, b.y, eps) && IsNear(a.z, b.z, eps);
}

static inline bool HasPoint(const base::global::CRntVector<base::math::Vector3>& points,
                            const base::math::Vector3& pos) {
    for (const base::math::Vector3& p : points) {
        if (IsNear(pos, p, 0.001f))
            return true;
    }
    return false;
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_7100aaeb6c(UnkPbCollideMovement_laaeb6c* self, UnkPbTargetActor_laaeb6c* actor, const base::math::Vector3* pos,
                   void*, UnkPbHitData_laaeb6c* hit) {
    bool handled = fn_7100ac79d8(self, actor, hit);
    UnkPbReceiver_laaeb6c* receiver = actor->field_0x1b8;
    bool fresh = receiver && receiver->field_0x54 >= receiver->field_0x50 && !HasPoint(self->points, *pos);
    if (!fresh && handled)
        return;
    UnkPbRequest_laaeb6c request;
    fn_71008c1090(reinterpret_cast<UnkGooplotRequest_b63a3*>(&request),
                  reinterpret_cast<const UnkGooplotRequest_b63a3*>(&self->request));
    f32 ax = actor->x, ay = actor->y;
    UnkPbOwner_laaeb6c* from = self->owner;
    f32 ox = from->x, oy = from->y;
    f32 dx = ax - ox;
    f32 dy = ay - oy;
    f32 dz = 0.0f;
    f32 inv = 1.0f / (sqrtf(dx * dx + dy * dy + dz * dz) + 0.0001f);
    base::math::Vector3 dir(dx * inv, dy * inv, dz * inv);
    base::math::Vector3 origin = hit->point;
    base::math::Vector3 back = (hit->flags & 0x10) ? hit->normal : base::math::Vector3(-dir.x, -dir.y, -dir.z);
    request.field_0x68 = -1;
    request.origin = origin;
    request.dir = dir;
    request.back = back;
    request.field_0x90 = 0;
    request.field_0x94 = 0x38;
    request.field_0x60 = hit->source ? hit->source->field_0x10 : nullptr;
    if (receiver && receiver->vf_0x190(self->owner, &request, hit) != 2) {
        // The receiver sees the owner at the hit point.
        UnkPbOwner_laaeb6c* owner = self->owner;
        const base::math::Vector3 at = *pos;
        const base::math::Vector3 old = owner->GetPosition();
        owner->SetPosition(at);
        s32 result = receiver->vf_0x188(&request);
        owner->SetPosition(old);
        self->points.PushBackCopy(*pos);
        if (result == 1)
            self->vtbl->vf_0x2a8(self, actor, hit);
    }
    fn_71008c1558(reinterpret_cast<UnkBase_71003cc474*>(&request));
}
