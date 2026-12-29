// build-flags: debug-info
// CRedenkiSwarmControllerComponent's unit (tools/tu_map.py unit 977): one member's step in its cell of its group's
// list: by the cell's state it flies to the cell, turns, darts or waits, then turns its heading toward the result
// by at most a full turn per second.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>
#include "base/global/CRntVector.h"
#include "base/math/CVectorOps.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CDizzeanSwarmControllerComponent.h"
#include "game/StartColorFadeFromToOverTime.h"
#include "game/UnkTU1159.h"
#include "game/UnkTU2560.h"
#include "game/UnkTU54.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::math::CVector3D;
using base::reflection::CClass;

// The layout of a base::global::CRntVector, freed in place.
struct UnkRedenkiSubList_ovb0084 {
    void* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool growable;
    u32 flags;
    base::IAllocator* allocator;

    void Free() {
        if (data) {
            count = 0;
            allocator->Free(data);
            capacity = 0;
        }
    }
};

// An array of those lists; growing it is out of line.
struct UnkRedenkiSubLists_ovb0084 {
    UnkRedenkiSubList_ovb0084* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool growable;
    u32 flags;
    base::IAllocator* allocator;
};

struct UnkRedenkiKeyHolder_ovb0084 {
    u8 pad_0x0[0x30];
    u64 field_0x30;
};

struct UnkRedenkiBillboard_ovb0084 {
    void** vtable;
    u8 pad_0x8[0xc8];
    UnkRedenkiKeyHolder_ovb0084* field_0xd0;
};

struct UnkRedenkiChain2_ovb0084 {
    u8 pad_0x0[0x10];
    UnkRedenkiBillboard_ovb0084* field_0x10;
};

struct UnkRedenkiChain1_ovb0084 {
    u8 pad_0x0[0x10];
    UnkRedenkiChain2_ovb0084* field_0x10;
};

struct UnkTarget;
struct UnkOffsetObj_1159_l7452d0;
struct UnkStruct_71007455dc;
struct UnkRedenkiFxCtrl_ovb0084;
struct UnkRedenkiDart_ovb0084;
struct UnkRedenkiCell_ovb0084;
struct UnkRedenkiCellArray_ovb0084;

void fn_710065b1b0(UnkRedenkiSubLists_ovb0084* self, u32 n);
void fn_710065a37c(UnkRedenkiFxCtrl_ovb0084* self, UnkRedenkiDart_ovb0084* member);
UnkRedenkiCell_ovb0084* fn_710065a7dc(UnkRedenkiCellArray_ovb0084* self, u32 index);
extern char g_unk_710164a410[];

// A member's cell: where it flies to, its heading there (a full turn is 256), its speed and its state.
struct UnkRedenkiSwarmCell_l65922c {
    f32 x;
    f32 y;
    f32 z;
    u8 pad_0xc[0xd];
    u8 heading;  // 0x19
    u8 pad_0x1a[0x2];
    f32 speed;      // 0x1c
    u32 state;      // 0x20
    u32 prevState;  // 0x24
};

struct UnkRedenkiSlotRef_l65922c {
    u8 pad_0x0[0x20];
    u32 group;
};

struct UnkRedenkiMember_l65922c {
    u8 pad_0x0[0x10];
    UnkRedenkiSlotRef_l65922c* field_0x10;
    u8 pad_0x18[0x8];
    u32 slot;  // 0x20
    u8 pad_0x24[0x164 - 0x24];
    f32 acceleration;  // 0x164
    u8 pad_0x168[0x180 - 0x168];
    bool field_0x180;
};

struct UnkRedenkiSteerCtrl_l65922c {
    u8 pad_0x0[0xe8];
    UnkRedenkiChain1_ovb0084* field_0xe8;
    u8 pad_0xf0[0x468 - 0xf0];
    u32 field_0x468;
    u8 pad_0x46c[0x488 - 0x46c];
    UnkRedenkiSubLists_ovb0084 lists;  // 0x488
};

static const f32 kTwoPi = 6.2831855f;

// The list at `index`, the array grown to it first when it may grow.
static inline UnkRedenkiSubList_ovb0084* ListAt(UnkRedenkiSubLists_ovb0084* lists, u32 index) {
    if (lists->growable && lists->count <= index) {
        if (lists->capacity <= index && lists->step != 0) {
            u32 grown = (index / lists->step + 1) * lists->step;
            if (lists->capacity < grown) {
                UnkRedenkiSubList_ovb0084* p = static_cast<UnkRedenkiSubList_ovb0084*>(lists->allocator->Allocate(
                    (u64)grown * sizeof(UnkRedenkiSubList_ovb0084), 8, lists->flags));
                if (lists->data) {
                    UnkRedenkiSubList_ovb0084* src = lists->data;
                    UnkRedenkiSubList_ovb0084* dst = p;
                    for (u32 i = 0; i < lists->count; ++i, ++dst, ++src) {
                        dst->data = src->data;
                        dst->count = src->count;
                        dst->capacity = src->capacity;
                        dst->step = src->step;
                        dst->growable = src->growable;
                        dst->flags = src->flags;
                        dst->allocator = src->allocator;
                        // The moved-from list is cleared as raw bytes (its array, count and capacity), as
                        // fn_710065b1b0 does (base::refl_ResizeSubVecs).
                        __builtin_memset(src, 0, 16);
                    }
                    lists->allocator->Free(lists->data);
                }
                lists->data = p;
                lists->capacity = grown;
            }
        }
        fn_710065b1b0(lists, index + 1);
    }
    return &lists->data[index];
}

static inline UnkTarget* AsTarget(UnkRedenkiMember_l65922c* member) {
    return reinterpret_cast<UnkTarget*>(member);
}

static inline f32 AtMost(f32 v, f32 limit) {
    return !(v >= limit) ? v : limit;
}

static inline f32 AtLeast(f32 v, f32 limit) {
    return !(v < limit) ? v : limit;
}

// The heading of `way` from the x axis, a full turn being 256.
static inline f32 Heading(const CVector3D& way) {
    f32 cosine = Dot(Normalized(way), Normalized(CVector3D{1.0f, 0.0f, 0.0f}));
    f32 heading = acosf(AtLeast(AtMost(cosine, 1.0f), -1.0f)) * 256.0f / kTwoPi;
    if (way.y < 0.0f)
        heading = 256.0f - heading;
    return heading;
}

// A heading difference brought into [-128, 128].
static inline f32 WrapDelta(f32 delta) {
    if (delta > 128.0f)
        delta -= 256.0f;
    else if (delta < -128.0f)
        delta += 256.0f;
    return delta;
}

static inline f32 ToRadians(u8 heading) {
    return heading * kTwoPi / 256.0f;
}

static inline base::math::Vector3 PosOf(UnkRedenkiMember_l65922c* member) {
    return fn_71007452d0(reinterpret_cast<const UnkOffsetObj_1159_l7452d0*>(member));
}

// Moves the member `part` of the way there, all of it at most; whether it arrived.
static inline bool MoveBy(UnkRedenkiMember_l65922c* member, base::math::Vector3& pos, const CVector3D& way, f32 part) {
    bool arrived = false;
    if (part >= 1.0f) {
        part = 1.0f;
        arrived = true;
    }
    base::math::Vector3 step(way.x * part, way.y * part, way.z * part);
    pos.x += step.x;
    pos.y += step.y;
    pos.z += step.z;
    fn_710074566c(reinterpret_cast<UnkUnit2560Element*>(member), &pos.x);
    return arrived;
}

void fn_710065922c(UnkRedenkiSteerCtrl_l65922c* self, f32 dt, UnkRedenkiMember_l65922c* member) {
    UnkRedenkiSlotRef_l65922c* ref = member->field_0x10;
    u8 heading = fn_71007452a4(AsTarget(member));
    f32 angle = heading;
    UnkRedenkiSubList_ovb0084* list = ListAt(&self->lists, ref->group);
    UnkRedenkiSwarmCell_l65922c* cell = reinterpret_cast<UnkRedenkiSwarmCell_l65922c*>(
        fn_710065a7dc(reinterpret_cast<UnkRedenkiCellArray_ovb0084*>(list), member->slot));

    bool entered = false;
    if (cell->prevState != cell->state) {
        entered = true;
        cell->prevState = cell->state;
    }

    switch (cell->state) {
    case 0: {
        base::math::Vector3 pos = PosOf(member);
        CVector3D way = {cell->x - pos.x, cell->y - pos.y, cell->z - pos.z};
        cell->speed += member->acceleration * dt;
        cell->speed = AtLeast(cell->speed, 300.0f);
        bool arrived = MoveBy(member, pos, way, cell->speed * dt / Length(way));
        angle = Heading(way);
        if (arrived) {
            f32 now = ToRadians(fn_71007452a4(AsTarget(member)));
            f32 goal = ToRadians(cell->heading);
            f32 turn = fn_710007a1d0(now - goal);
            cell->state = fabsf(turn) > kTwoPi / 4.0f ? 4 : 3;
        }
        break;
    }
    case 1: {
        base::math::Vector3 pos = PosOf(member);
        CVector3D way = {cell->x - pos.x, cell->y - pos.y, cell->z - pos.z};
        cell->speed += member->acceleration * dt;
        bool arrived = MoveBy(member, pos, way, cell->speed * dt / Length(way));
        angle = cell->heading;
        if (arrived)
            cell->state = 3;
        break;
    }
    case 2: {
        if (entered)
            fn_710065a37c(reinterpret_cast<UnkRedenkiFxCtrl_ovb0084*>(self),
                          reinterpret_cast<UnkRedenkiDart_ovb0084*>(member));
        base::math::Vector3 pos = PosOf(member);
        CVector3D way = {cell->x - pos.x, cell->y - pos.y, cell->z - pos.z};
        cell->speed += member->acceleration * dt;
        bool arrived = MoveBy(member, pos, way, cell->speed * dt / Length(way));
        angle = Heading(way) + 128.0f;
        if (!member->field_0x180 || arrived)
            cell->state = 0;
        break;
    }
    case 3: {
        angle = cell->heading;
        f32 delta = WrapDelta((f32)fn_71007452a4(AsTarget(member)) - angle);
        if (fabsf(delta) < 256.0f / 36.0f) {
            if (member->field_0x180) {
                UnkRedenkiBillboard_ovb0084* obj = self->field_0xe8->field_0x10->field_0x10;
                UnkRedenkiBillboard_ovb0084* billboard =
                    obj && fn_710009d50c(
                               reinterpret_cast<const CClass* (*)(UnkRedenkiBillboard_ovb0084*)>(obj->vtable[0])(obj),
                               fn_710072be34())
                        ? obj
                        : nullptr;
                void* manager = g_unk_71726da048;
                if (!manager) {
                    manager = AllocateObject(0xe0, 0x3f);
                    fn_7100e1bca4(manager);
                    g_unk_71726da048 = manager;
                }
                u64 key = billboard->field_0xd0->field_0x30;
                void* effect = fn_7100e1cb50(manager, &key, g_unk_710164a410);
                fn_7100745440(reinterpret_cast<UnkUnit2560Element*>(AsTarget(member)), effect, 0);
            }
            cell->state = 5;
        }
        break;
    }
    case 4:
        if (entered)
            fn_710065a37c(reinterpret_cast<UnkRedenkiFxCtrl_ovb0084*>(self),
                          reinterpret_cast<UnkRedenkiDart_ovb0084*>(member));
        angle = cell->heading + 128.0f;
        if (!member->field_0x180)
            cell->state = 3;
        break;
    case 5:
        if (entered)
            self->field_0x468++;
        break;
    }

    f32 current = fn_71007452a4(AsTarget(member));
    f32 delta = WrapDelta(angle - current);
    f32 maxTurn = fabsf(dt * 256.0f);
    if (!(fabsf(delta) < maxTurn)) {
        f32 sign = (delta > 0.0f) - (delta < 0.0f);
        angle = maxTurn * sign + current;
        if (angle < 0.0f)
            angle += 256.0f;
        if (angle > 256.0f)
            angle -= 256.0f;
    }
    fn_71007456fc(reinterpret_cast<UnkUnit2560Element*>(AsTarget(member)), angle);
}
