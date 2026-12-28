// CGoliathXBurstProjectionBombMovement's unit: the bomb's hit on an actor. Unless the base movement handled it
// and the point is not a new one for a receiver, sends the damage request built from the template and remembers
// the point.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Vector3.h"
#include "game/CGoliathXBurstProjectionBombMovement.h"
#include "game/CWeaponMovement.h"
#include "game/UnkActor.h"
#include "game/UnkPushedVector.h"
#include "game/UnkTU1370.h"
#include "game/UnkValues3.h"
#include "game/UnkXformNode.h"
#include "types.h"

struct UnkBombHitSource_ovb0078 {
    u8 pad_0x0[0x10];
    void* field_0x10;
};

struct UnkBombHitData_ovb0078 {
    UnkBombHitSource_ovb0078* source;
    u8 pad_0x8[0xc];
    base::math::Vector3 point;   // 0x14
    u8 pad_0x20[0xc];
    base::math::Vector3 normal;  // 0x2c
    u8 pad_0x38[4];
    u8 flags;         // 0x3c
};

struct UnkBombRequest_ovb0078 {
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

struct UnkGoliathXBombReceiver_l58bc80 {
    void** vtable;
    u8 pad_0x8[0x48];
    f32 field_0x50;
    f32 field_0x54;

    s32 vf_0x190(UnkActor* owner, UnkBombRequest_ovb0078* request, UnkBombHitData_ovb0078* hit) {
        return reinterpret_cast<s32 (*)(UnkGoliathXBombReceiver_l58bc80*, UnkActor*, UnkBombRequest_ovb0078*,
                                        UnkBombHitData_ovb0078*)>(vtable[0x190 / 8])(this, owner, request, hit);
    }
    s32 vf_0x188(UnkBombRequest_ovb0078* request) {
        return reinterpret_cast<s32 (*)(UnkGoliathXBombReceiver_l58bc80*, UnkBombRequest_ovb0078*)>(
            vtable[0x188 / 8])(this, request);
    }
};

struct UnkGoliathXBombTarget_l58bc80 {
    u8 pad_0x0[0x44];
    f32 x;  // 0x44
    u8 pad_0x48[0xc];
    f32 y;  // 0x54
    u8 pad_0x58[0xc];
    f32 z;  // 0x64
    u8 pad_0x68[0x1b8 - 0x68];
    UnkGoliathXBombReceiver_l58bc80* field_0x1b8;
};

struct UnkGoliathXBombMovement_l58bc80;
struct UnkGoliathXBombMovementVtbl_l58bc80 {
    void* slots[0x2a8 / 8];
    void (*vf_0x2a8)(UnkGoliathXBombMovement_l58bc80* self, UnkGoliathXBombTarget_l58bc80* actor,
                     UnkBombHitData_ovb0078* hit);
};

struct UnkGoliathXBombMovement_l58bc80 {
    UnkGoliathXBombMovementVtbl_l58bc80* vtbl;
    u8 pad_0x8[0x28];
    UnkActor* owner;  // 0x30
    u8 pad_0x38[0x348 - 0x38];
    UnkBombRequest_ovb0078 request;  // 0x348
    u8 pad_0x448[0x4b8 - 0x448];
    UnkPushedVector points;  // 0x4b8, the points already hit
};

// Whether one of the points is within 0.001 of `p` on each axis.
static inline bool Contains(const UnkPushedVector& points, const base::math::Vector3& p) {
    const base::math::Vector3* it = reinterpret_cast<const base::math::Vector3*>(points.data);
    const base::math::Vector3* end = it + points.count;
    const f32 x = p.x, y = p.y, z = p.z;
    for (; it != end; ++it) {
        if (x - 0.001f <= it->x && x + 0.001f >= it->x && y - 0.001f <= it->y && y + 0.001f >= it->y &&
            z - 0.001f <= it->z && z + 0.001f >= it->z)
            return true;
    }
    return false;
}

void fn_710058bc80(UnkGoliathXBombMovement_l58bc80* self, UnkGoliathXBombTarget_l58bc80* actor,
                   base::math::Vector3* pos, void*, UnkBombHitData_ovb0078* hit) {
    bool handled = fn_7100ac79d8(self, actor, hit);
    UnkGoliathXBombReceiver_l58bc80* receiver = actor->field_0x1b8;
    bool new_hit = receiver && receiver->field_0x54 >= receiver->field_0x50 && !Contains(self->points, *pos);
    if (!new_hit && handled)
        return;
    UnkBombRequest_ovb0078 request;
    fn_71008c1090(reinterpret_cast<UnkGooplotRequest_b63a3*>(&request),
                  reinterpret_cast<const UnkGooplotRequest_b63a3*>(&self->request));
    f32 ax = actor->x, ay = actor->y, az = actor->z;
    UnkActor* owner = self->owner;
    f32 ox = owner->field_0x44, oy = owner->field_0x54, oz = owner->field_0x64;
    f32 dx = ax - ox;
    f32 dy = ay - oy;
    f32 dz = az - oz;
    f32 inv = 1.0f / (__builtin_sqrtf(dx * dx + dy * dy + dz * dz) + 0.0001f);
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
        if (receiver->vf_0x188(&request) != 1)
            fn_710058c768(&self->points, reinterpret_cast<const UnkValues3*>(pos));
        self->vtbl->vf_0x2a8(self, actor, hit);
    }
    fn_71008c1558(reinterpret_cast<UnkBase_71003cc474*>(&request));
}
