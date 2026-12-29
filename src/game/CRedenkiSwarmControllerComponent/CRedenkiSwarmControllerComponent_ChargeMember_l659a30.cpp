// build-flags: debug-info
// CRedenkiSwarmControllerComponent's unit (tools/tu_map.py unit 977): one step of a swarm member whose group is
// charging: it flies out along its way until it gets there or would leave the area, then bounces back and falls.
// The other members keep their place in the group (fn_71006589cc).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>
#include <new>

#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CDizzeanSwarmControllerComponent.h"
#include "game/StartColorFadeFromToOverTime.h"
#include "game/UnkNavMeshCell.h"
#include "game/UnkNavMeshManager.h"
#include "game/UnkTU1159.h"
#include "game/UnkTU1161.h"
#include "game/UnkTU2560.h"
#include "game/UnkVec3Result.h"
#include "game/UnkVec3fOps.h"
#include "types.h"

using base::global::CRntVector;
using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;
using base::reflection::CClass;

extern "C" int rand();

struct UnkRedenkiSlotArray_ovb0084;
struct UnkRedenkiSubLists_ovb0084;
struct UnkTarget;

extern char g_unk_710164a408[];
extern const base::math::Vector3 g_unk_710164a3fc __attribute__((visibility("hidden")));

void fn_710065b2f0(UnkRedenkiSubLists_ovb0084* self, u32 n);
void fn_710065b578(UnkRedenkiSlotArray_ovb0084* self, u32 n);
bool fn_71002b006c(UnkNavMeshCell* cell);

struct UnkGroup_l659a30 {
    u8 pad_0x0[0x20];
    u32 id;  // 0x20
};

struct UnkMember_l659a30 {
    u8 pad_0x0[0x10];
    UnkGroup_l659a30* group;  // 0x10
    u8 pad_0x18[0x20 - 0x18];
    u32 id;  // 0x20
    u8 pad_0x24[0x44 - 0x24];
    f32 radius;  // 0x44
    f32 angle;   // 0x48
    u8 pad_0x4c[0x64 - 0x4c];
    f32 field_0x64;
    u8 pad_0x68[0x160 - 0x68];
    f32 speed;  // 0x160
};

// How far a member has got: 0 on its way out, 1 falling back.
struct UnkSlot_l659a30 {
    u8 state;
    Vector3 direction;  // 0x4
    Vector3 velocity;   // 0x10
    f32 field_0x1c;

    UnkSlot_l659a30(const UnkSlot_l659a30& other)
        : state(other.state), direction(other.direction), velocity(other.velocity), field_0x1c(other.field_0x1c) {}
};
static_assert(sizeof(UnkSlot_l659a30) == 0x20, "UnkSlot_l659a30 layout");
using UnkSlots_l659a30 = CRntVector<UnkSlot_l659a30>;

struct UnkKeyHolder_l659a30 {
    u8 pad_0x0[0x30];
    u64 field_0x30;
};

struct UnkBillboard_l659a30 {
    void** vtable;
    u8 pad_0x8[0x60 - 0x8];
    f32 radius;  // 0x60
    u8 pad_0x64[0xd0 - 0x64];
    UnkKeyHolder_l659a30* field_0xd0;
};

struct UnkBillboardHolder_l659a30 {
    u8 pad_0x0[0x10];
    UnkBillboard_l659a30* billboard;  // 0x10
};

struct UnkBillboardOwner_l659a30 {
    u8 pad_0x0[0x10];
    UnkBillboardHolder_l659a30* holder;  // 0x10
};

struct UnkArea_l659a30 {
    void** vtable;

    bool Contains(const CVector2D* point) {
        return reinterpret_cast<bool (*)(UnkArea_l659a30*, const CVector2D*)>(vtable[0x50 / 8])(this, point);
    }
};

struct UnkTuning_l659a30 {
    u8 pad_0x0[0x58];
    bool field_0x58;
};

struct UnkController_l659a30 {
    void** vtable;
    u8 pad_0x8[0xe8 - 0x8];
    UnkBillboardOwner_l659a30* data;  // 0xe8
    u8 pad_0xf0[0x4d8 - 0xf0];
    CRntVector<bool> charging;           // 0x4d8, one per group
    CRntVector<UnkSlots_l659a30> slots;  // 0x500, one per group
    u8 pad_0x528[0x560 - 0x528];
    UnkTuning_l659a30* tuning;  // 0x560

    UnkArea_l659a30* Area() {
        return reinterpret_cast<UnkArea_l659a30* (*)(UnkController_l659a30*)>(vtable[0x1b8 / 8])(this);
    }
};
static_assert(__builtin_offsetof(UnkController_l659a30, tuning) == 0x560, "UnkController_l659a30 layout");

struct UnkRedenkiController_l6589cc;
struct UnkRedenkiMember_l6589cc;
void fn_71006589cc(UnkRedenkiController_l6589cc* self, f32 dt, UnkRedenkiMember_l6589cc* member);

// The group's slots, grown to its id.
inline UnkSlots_l659a30& SlotsOf_l659a30(CRntVector<UnkSlots_l659a30>& slots, u32 id) {
    if (slots.grow_on_access && slots.count <= id) {
        if (slots.capacity <= id && slots.step != 0)
            slots.Reserve((id / slots.step + 1) * slots.step);
        fn_710065b2f0(reinterpret_cast<UnkRedenkiSubLists_ovb0084*>(&slots), id + 1);
    }
    return slots.data[id];
}

inline UnkSlot_l659a30& SlotAt_l659a30(UnkSlots_l659a30& slots, u32 id) {
    if (slots.grow_on_access && slots.count <= id) {
        if (slots.capacity <= id && slots.step != 0)
            slots.Reserve((id / slots.step + 1) * slots.step);
        fn_710065b578(reinterpret_cast<UnkRedenkiSlotArray_ovb0084*>(&slots), id + 1);
    }
    return slots.data[id];
}

inline bool IsBillboard_l659a30(UnkBillboard_l659a30* obj) {
    return fn_710009d50c(reinterpret_cast<const CClass* (*)(UnkBillboard_l659a30*)>(obj->vtable[0])(obj), fn_710072be34());
}

// The radius of the swarm's billboard.
inline f32 BillboardRadius_l659a30(UnkController_l659a30* self) {
    UnkBillboard_l659a30* obj = self->data->holder->billboard;
    UnkBillboard_l659a30* billboard = IsBillboard_l659a30(obj) ? obj : nullptr;
    return billboard->radius;
}

inline UnkNavMeshManager* NavMeshManager_l659a30() {
    UnkNavMeshManager* manager = g_unk_71726a4510;
    if (!manager) {
        manager = static_cast<UnkNavMeshManager*>(AllocateObject(0x62ec8, 0x3f));
        fn_7100ebf278(manager);
        g_unk_71726a4510 = manager;
    }
    return manager;
}

static inline f32 Random01_l659a30() {
    return (f32)((rand() & 0x7fff) * (1.0 / 32767.0));
}

static inline f32 RandomRange_l659a30(f32 lo, f32 hi) {
    f32 t = Random01_l659a30();
    return lo + (hi - lo) * t;
}

inline Vector3 Times_l659a30(const Vector3& v, f32 k) {
    Vector3 scaled = v;
    scaled.x *= k;
    scaled.y *= k;
    scaled.z *= k;
    return scaled;
}

// The way from the middle of a circle to the point at `angle` on it.
inline Vector3 OnCircle_l659a30(f32 radius, f32 angle) {
    return Vector3(radius * cosf(angle), radius * sinf(angle), 0.0f);
}

inline Vector3 Sum_l659a30(const Vector3& a, const UnkVec3Result& b) {
    return Vector3(a.x + b.x, a.y + b.y, a.z + b.z);
}

inline Vector3 Scaled_l659a30(const Vector3& v, f32 s) {
    return Vector3(v.x * s, v.y * s, v.z * s);
}

inline CVector2D Scaled_l659a30(f32 s, const CVector2D& v) {
    CVector2D scaled = {s * v.x, s * v.y};
    return scaled;
}

void fn_7100659a30(UnkController_l659a30* self, f32 dt, UnkMember_l659a30* member) {
    UnkGroup_l659a30* group = member->group;
    if (!self->charging.GrowAt(group->id)) {
        fn_71006589cc(reinterpret_cast<UnkRedenkiController_l6589cc*>(self), dt,
                      reinterpret_cast<UnkRedenkiMember_l6589cc*>(member));
        return;
    }
    UnkSlot_l659a30& slot = SlotAt_l659a30(SlotsOf_l659a30(self->slots, group->id), member->id);
    switch (slot.state) {
    case 0: {
        Vector3 goal = Sum_l659a30(OnCircle_l659a30(member->radius, member->angle),
                                   fn_7100745e24(reinterpret_cast<UnkParent_71007455dc*>(group)));
        UnkVec3Result pos = GetPositionFromParentAndOffset(reinterpret_cast<UnkStruct_71007455dc*>(member));
        Vector3 way(goal.x - pos.x, goal.y - pos.y, goal.z - pos.z);
        f32 distance = sqrtf(way.x * way.x + way.y * way.y + way.z * way.z);
        Vector3 dir(way.x / distance, way.y / distance, way.z / distance);
        // The way the member faces; nothing uses it.
        Vector3 forward = RotateVec3AboutZ(
            g_unk_710164a3fc, (f32)fn_71007452a4(reinterpret_cast<UnkTarget*>(member)) * 6.2831855f / 255.0f);

        f32 step = member->speed * dt;
        bool done = false;
        if (step >= distance) {
            step = distance;
            done = true;
        }
        Vector3 move = Scaled_l659a30(dir, step);
        Vector3 next(move.x + pos.x, move.y + pos.y, move.z + pos.z);
        if (!done) {
            CVector2D ahead;
            CVector2D from;
            fn_710007b430(&from, reinterpret_cast<const CVector3D*>(&next));
            CVector2D heading;
            fn_710007b430(&heading, reinterpret_cast<const CVector3D*>(&dir));
            f32 radius = BillboardRadius_l659a30(self);
            ahead = Scaled_l659a30(radius, heading) + from;
            UnkArea_l659a30* area = self->Area();
            done = area && !area->Contains(&ahead);
        }
        if (done) {
            // Back the way it came, with some spread.
            slot.state = 1;
            Vector3 spread(RandomRange_l659a30(-0.5f, 0.5f), RandomRange_l659a30(-0.5f, 0.5f), 0.0f);
            Vector3 back(slot.direction.x + spread.x, slot.direction.y + spread.y, slot.direction.z + spread.z);
            Vector3 velocity = Times_l659a30(back, member->speed);
            f32 scale = RandomRange_l659a30(0.45f, 0.55f);
            slot.velocity = Scaled_l659a30(Vector3(-velocity.x, -velocity.y, -velocity.z), scale);
            member->speed = 0.0f;

            UnkBillboard_l659a30* obj = self->data->holder->billboard;
            UnkBillboard_l659a30* billboard = obj && IsBillboard_l659a30(obj) ? obj : nullptr;
            void* manager = g_unk_71726da048;
            if (!manager) {
                manager = AllocateObject(0xe0, 0x3f);
                fn_7100e1bca4(manager);
                g_unk_71726da048 = manager;
            }
            u64 key = billboard->field_0xd0->field_0x30;
            fn_7100745440(reinterpret_cast<UnkUnit2560Element*>(member), fn_7100e1cb50(manager, &key, g_unk_710164a408),
                          0);
            member->field_0x64 = 0.8f;
        }
        fn_710074566c(reinterpret_cast<UnkUnit2560Element*>(member), &next.x);
        break;
    }
    case 1: {
        UnkVec3Result pos = GetPositionFromParentAndOffset(reinterpret_cast<UnkStruct_71007455dc*>(member));
        Vector3& velocity = slot.velocity;
        Vector3 step(velocity.x * dt, velocity.y * dt, velocity.z * dt);
        pos.x = step.x + pos.x;
        pos.y = step.y + pos.y;
        pos.z = step.z + pos.z;
        CVector2D heading;
        fn_710007b430(&heading, reinterpret_cast<const CVector3D*>(&velocity));
        base::math::Normalize(heading);
        CVector2D ahead;
        CVector2D at;
        fn_710007b430(&at, reinterpret_cast<const CVector3D*>(&pos));
        f32 radius = BillboardRadius_l659a30(self);
        ahead = CVector2D{radius * heading.x + at.x, radius * heading.y + at.y};
        f32 gravity = -1000.0f;
        u16 cell = CNavMesh_FindCellIndexAtPoint(NavMeshManager_l659a30()->navmesh, &ahead, 0);
        if (cell != 0xffff) {
            UnkArea_l659a30* area = self->Area();
            if (area && area->Contains(&ahead))
                fn_710074566c(reinterpret_cast<UnkUnit2560Element*>(member), &pos.x);
            if (self->tuning->field_0x58)
                gravity = fn_71002b006c(fn_710027a33c(NavMeshManager_l659a30()->navmesh, cell)) ? -1000.0f : -3000.0f;
        }
        Vector3 pull(0.0f, gravity, 0.0f);
        Vector3 change(pull.x * dt, pull.y * dt, pull.z * dt);
        Vector3 fall(change.x + velocity.x, change.y + velocity.y, change.z + velocity.z);
        velocity.x = fall.x * 0.85f;
        velocity.y = fall.y * 0.85f;
        velocity.z = fall.z * 0.85f;
        break;
    }
    }
}
