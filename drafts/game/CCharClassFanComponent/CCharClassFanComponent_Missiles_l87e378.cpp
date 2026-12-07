// CCharClassFanComponent's unit (tools/tu_map.py unit 1336): catching missiles in the fan's area. Every fast
// CMissileMovement not yet caught that flies against the fan's direction and whose owner lies in the area
// is marked caught and appended to the fan's missile list. Names and layouts are placeholders.
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkFanBombList_ovb0122.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::reflection::ReflectedObject;

// As src/game/CCharClassFanComponent/CFanComponent_Update_A4_b74.cpp declares it.
struct UnkFan_A4_b74;

// As src/lifted/lifted_0ab.cpp defines it.
char* fn_7100aba0a8();

struct UnkFanArea_l87e378 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual bool vf_0x50(const base::math::CVector2D* point);
};

struct UnkFanShape_l87e378 {
    u8 pad_0x0[0x158];
    UnkFanArea_l87e378* area;  // 0x158
};

struct UnkFanMissileOwner_l87e378 {
    u8 pad_0x0[0x38];
    Transform transform;  // 0x38
};

struct UnkFanMissile_l87e378 {
    u8 pad_0x0[0x30];
    UnkFanMissileOwner_l87e378* owner;  // 0x30
    u8 pad_0x38[0xd4];
    f32 speed_x;  // 0x10c
    f32 speed_y;  // 0x110
    f32 speed_z;  // 0x114
    u8 pad_0x118[0x3a0];
    f32 dir_x;  // 0x4b8
    f32 dir_y;  // 0x4bc
    f32 dir_z;  // 0x4c0
    u8 pad_0x4c4[0x144];
    bool caught;  // 0x608
};
static_assert(__builtin_offsetof(UnkFanMissile_l87e378, dir_x) == 0x4b8, "layout");
static_assert(__builtin_offsetof(UnkFanMissile_l87e378, caught) == 0x608, "layout");

struct UnkFanMissileNode_l87e378 {
    UnkFanMissile_l87e378* missile;
    f32 dir_x;    // 0x8
    f32 dir_y;    // 0xc
    f32 dir_z;    // 0x10
    f32 angle_x;  // 0x14
    f32 angle_y;  // 0x18
    f32 angle_z;  // 0x1c
    u64 field_0x20;
    f32 field_0x28;
    UnkFanMissileNode_l87e378* next;  // 0x30
};

struct UnkFan_l87e378 {
    u8 pad_0x0[0x88];
    UnkFanShape_l87e378* shape;  // 0x88
    u8 pad_0x90[0xa40];
    f32 dir_x;  // 0xad0
    f32 dir_y;  // 0xad4
    f32 dir_z;  // 0xad8
    u8 pad_0xadc[0x34];
    u32 count;                        // 0xb10
    UnkFanMissileNode_l87e378* head;  // 0xb18
    UnkFanMissileNode_l87e378* tail;  // 0xb20
    base::IAllocator* allocator;      // 0xb28
    u32 alloc_flags;                  // 0xb30
};
static_assert(__builtin_offsetof(UnkFan_l87e378, dir_x) == 0xad0, "layout");
static_assert(__builtin_offsetof(UnkFan_l87e378, alloc_flags) == 0xb30, "layout");

void fn_710087e378(UnkFan_A4_b74* fan) {
    UnkFan_l87e378* self = reinterpret_cast<UnkFan_l87e378*>(fan);
    if (!self->shape)
        return;
    UnkFanArea_l87e378* area = self->shape->area;
    if (!area)
        return;
    UnkFanBombList_ovb0122* list = reinterpret_cast<UnkFanBombList_ovb0122*>(fn_7100aba0a8());
    u32 count = list->count;
    if (!count)
        return;
    UnkFanBombEntry_ovb0122** it = list->data;
    UnkFanBombEntry_ovb0122** end = it + count;
    for (; it != end; ++it) {
        UnkFanBombEntry_ovb0122* entry = *it;
        if (!entry)
            continue;
        ReflectedObject* movement = entry->movement;
        if (!movement || !fn_710009d50c(movement->refl_GetDynamicClass(), fn_7100ab9ae0()))
            continue;
        UnkFanMissile_l87e378* missile = reinterpret_cast<UnkFanMissile_l87e378*>(movement);
        if (missile->caught)
            continue;
        f32 speed_sq = missile->speed_x * missile->speed_x + missile->speed_y * missile->speed_y +
                       missile->speed_z * missile->speed_z;
        if (speed_sq <= 10000.0f)
            continue;
        f32 x = missile->dir_x;
        f32 y = missile->dir_y;
        f32 z = missile->dir_z;
        f32 inv = 1.0f / (sqrtf(x * x + y * y + z * z) + 0.0001f);
        UnkFanMissileOwner_l87e378* owner = missile->owner;
        f32 nx = x * inv;
        f32 ny = y * inv;
        f32 nz = z * inv;
        f32 facing = -self->dir_x * nx + -self->dir_y * ny + -self->dir_z * nz;
        if (facing <= -0.2f)
            continue;
        {
            base::math::CVector2D point;
            base::math::Vector3 t = owner->transform.GetTranslation();
            base::math::CVector3D pos;
            pos.x = t.x;
            pos.y = t.y;
            pos.z = t.z;
            fn_710007b430(&point, &pos);
            if (!owner || !area->vf_0x50(&point))
                continue;
        }
        missile->caught = true;
        f32 dir_x = missile->dir_x;
        f32 dir_y = missile->dir_y;
        f32 dir_z = missile->dir_z;
        base::math::Vector3 angle = owner->transform.GetAngle();
        UnkFanMissileNode_l87e378* node = static_cast<UnkFanMissileNode_l87e378*>(
            self->allocator->Allocate(0x38, 8, self->alloc_flags));
        if (!node)
            continue;
        node->dir_x = dir_x;
        node->dir_y = dir_y;
        node->dir_z = dir_z;
        node->angle_x = angle.x;
        node->angle_y = angle.y;
        node->angle_z = angle.z;
        node->missile = missile;
        node->field_0x20 = 0;
        node->next = nullptr;
        node->field_0x28 = 3.0f;
        if (self->count == 0) {
            self->head = self->tail = node;
            self->count = 1;
        } else {
            self->tail->next = node;
            node->next = nullptr;
            self->tail = node;
            ++self->count;
        }
    }
}
