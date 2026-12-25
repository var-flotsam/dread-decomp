// CCharClassFanComponent's unit (1336): catches the fast missiles that fly against the fan inside its area and
// appends them to the fan's missile list with their direction and angle.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkFanBombList_ovb0122.h"
#include "game/UnkXformNode.h"
#include "types.h"
#include <math.h>
#include <new>

using base::reflection::ReflectedObject;

// As src/game/CCharClassFanComponent/CFanComponent_Update_A4_b74.cpp declares it.
struct UnkFan_A4_b74;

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
    base::math::Vector3 velocity;  // 0x10c
    u8 pad_0x118[0x3a0];
    base::math::Vector3 direction;  // 0x4b8
    u8 pad_0x4c4[0x144];
    bool caught;  // 0x608
};
static_assert(__builtin_offsetof(UnkFanMissile_l87e378, direction) == 0x4b8, "layout");
static_assert(__builtin_offsetof(UnkFanMissile_l87e378, caught) == 0x608, "layout");

struct UnkFanMissileNode_l87e378 {
    UnkFanMissile_l87e378* missile;
    base::math::Vector3 direction;  // 0x8
    base::math::Vector3 angle;      // 0x14
    u64 field_0x20;
    f32 field_0x28;
    UnkFanMissileNode_l87e378* next;  // 0x30

    UnkFanMissileNode_l87e378(UnkFanMissile_l87e378* missile_, const base::math::Vector3& direction_,
                              const base::math::Vector3& angle_)
        : missile(missile_), direction(direction_), angle(angle_), field_0x20(0), field_0x28(3.0f), next(nullptr) {}
};

struct UnkFan_l87e378 {
    u8 pad_0x0[0x88];
    UnkFanShape_l87e378* shape;  // 0x88
    u8 pad_0x90[0xa40];
    base::math::Vector3 direction;  // 0xad0
    u8 pad_0xadc[0x34];
    u32 count;                        // 0xb10
    UnkFanMissileNode_l87e378* head;  // 0xb18
    UnkFanMissileNode_l87e378* tail;  // 0xb20
    base::IAllocator* allocator;      // 0xb28
    u32 alloc_flags;                  // 0xb30
};
static_assert(__builtin_offsetof(UnkFan_l87e378, direction) == 0xad0, "layout");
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
        const f32 speed_sq = missile->velocity.x * missile->velocity.x + missile->velocity.y * missile->velocity.y +
                             missile->velocity.z * missile->velocity.z;
        if (!(speed_sq > 10000.0f))
            continue;
        const f32 x = missile->direction.x;
        const f32 y = missile->direction.y;
        const f32 z = missile->direction.z;
        UnkFanMissileOwner_l87e378* owner = missile->owner;
        const f32 inverse = 1.0f / (sqrtf(x * x + y * y + z * z) + 0.0001f);
        const f32 nx = x * inverse;
        const f32 ny = y * inverse;
        const f32 nz = z * inverse;
        const f32 fan_x = self->direction.x;
        const f32 fan_y = self->direction.y;
        const f32 fan_z = self->direction.z;
        if (!(-fan_x * nx + -fan_y * ny + -fan_z * nz > -0.2f))
            continue;
        base::math::CVector2D point;
        {
            const base::math::Vector3 translation = owner->transform.GetTranslation();
            fn_710007b430(&point, reinterpret_cast<const base::math::CVector3D*>(&translation));
        }
        if (!owner || !area->vf_0x50(&point))
            continue;
        missile->caught = true;
        const base::math::Vector3 direction = missile->direction;
        const base::math::Vector3 angle = owner->transform.GetAngle();
        void* memory = self->allocator->Allocate(0x38, 8, self->alloc_flags);
        if (!memory)
            continue;
        UnkFanMissileNode_l87e378* node = new (memory) UnkFanMissileNode_l87e378(missile, direction, angle);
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
