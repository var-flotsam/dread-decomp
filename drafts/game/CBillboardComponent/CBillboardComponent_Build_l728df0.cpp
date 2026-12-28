// CBillboardComponent's unit (tools/tu_map.py unit 1152): builds the billboard. When its character class
// names a first image and has counts, it allocates the groups, gives each one a circle collider in the owner's
// collision component (with the component's three callbacks), joined in one collider group, lists the
// owner with the scene's billboard owners and asks the billboard manager for the billboards of both images.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <stdio.h>

#include <new>

#include "base/UnkCountedArray.h"
#include "base/color/CColor4F.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CDizzeanSwarmControllerComponent.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkColliderNode.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2560.h"
#include "game/UnkTU39.h"
#include "game/logic/collision/CCircleShape2D.h"
#include "types.h"

using base::global::CStrId;
using base::reflection::ReflectedObject;

struct UnkBillboardGroup_A5_b71;
struct UnkCollisionComponent_Groups_ovb0107;
struct UnkDropTarget_ovb0208;
struct UnkDropRequest2_ovb0208;
struct UnkTracker_71008618cc;
void fn_7100745a7c(UnkBillboardGroup_A5_b71* self);
UnkColliderNode* fn_7100862400(UnkCollisionComponent_Groups_ovb0107* self, const CStrId* name);
void fn_7100d5a304(UnkTracker_71008618cc* self, ReflectedObject* group);
int fn_7100e1c014(void* self, UnkDropTarget_ovb0208* target, UnkDropRequest2_ovb0208* request);
void fn_710072a100();
void fn_710072a104();
void fn_710072a108();

struct UnkBillboardShape_l728df0 {
    void** vtable;

    s32 Kind() { return reinterpret_cast<s32 (*)(UnkBillboardShape_l728df0*)>(vtable[0x18 / 8])(this); }
};

// A fixed list of links: its count, then the linked objects, packed to 4 bytes.
#pragma pack(push, 4)
struct UnkLinks_l728df0 {
    u32 count;
    void* items[8];

    void Add(void* item) {
        items[count] = item;
        ++count;
    }
};

// A collider, or the group its links lead to.
struct UnkCollider_l728df0 {
    void** vtable;
    u8 pad_0x8[0x20];
    bool field_0x28;
    u8 pad_0x29[0x64 - 0x29];
    u32 flags;  // 0x64
    u8 pad_0x68[3];
    bool field_0x6b;
    u8 pad_0x6c[0x124 - 0x6c];
    union {
        UnkLinks_l728df0 members;  // 0x124, in a group
        struct {
            u8 pad_0x124[0x158 - 0x124];
            UnkBillboardShape_l728df0* shape;  // 0x158, in a collider
            u32 pad_0x160;
            UnkLinks_l728df0 groups;  // 0x164, in a collider
        };
    };

    u32 Flags() { return reinterpret_cast<u32 (*)(UnkCollider_l728df0*)>(vtable[0x58 / 8])(this); }
};

#pragma pack(pop)

// One of the collision component's callbacks: the component and the function.
struct UnkBillboardCallback_l728df0 {
    ReflectedObject* object;
    void (*callback)();
};
struct UnkBillboardCollision_l728df0 {
    void** vtable;

    UnkCollisionObject* Create(const CStrId* name, const CStrId* group, const CStrId* tag, const CStrId* kind,
                                u32 mask, const UnkBillboardCallback_l728df0* a, const UnkBillboardCallback_l728df0* b,
                                const UnkBillboardCallback_l728df0* c, s32 index) {
        using Fn = UnkCollisionObject* (*)(UnkBillboardCollision_l728df0*, const CStrId*, const CStrId*, const CStrId*,
                                            const CStrId*, u32, u32, u32, const void*, s32, const void*, s32,
                                            const void*, s32, bool, bool, bool);
        return reinterpret_cast<Fn>(vtable[0x168 / 8])(this, name, group, tag, kind, mask, 1, 0, a, index, b, index, c,
                                                       index, true, false, false);
    }
};

// A collider group's members.
struct UnkMembers_l728df0 {
    u8 pad_0x0[0x124];
    base::UnkCountedArray<UnkColliderNode*, 8> list;  // 0x124
};

// A fixed-capacity list of owners (the count, then the items), packed to 4 bytes.
#pragma pack(push, 4)
struct UnkOwnerList_l728df0 {
    u32 count;
    void* items[32];

    void Add(void* owner) {
        if (count == 32)
            return;
        items[count] = owner;
        ++count;
    }
};
#pragma pack(pop)

struct UnkBillboardOwners_l728df0 {
    u8 pad_0x0[0x848];
    UnkOwnerList_l728df0 list;
};

struct UnkScene_l728df0 {
    u8 pad_0x0[0x2b0];
    UnkBillboardOwners_l728df0* billboard_owners;  // 0x2b0
};

struct UnkBillboardActor_l728df0 {
    u8 pad_0x0[0x2a0];
    ReflectedObject* collision;  // 0x2a0
};

// One group of the billboard's members (UnkBillboardGroup_A5_b71, 0x148 bytes).
struct UnkBillboardGroup_l728df0 {
    u8 pad_0x0[0xb0];
    UnkCollisionObject* collider;  // 0xb0
    u8 pad_0xb8[0x90];

    UnkBillboardGroup_l728df0() { fn_7100745a7c(reinterpret_cast<UnkBillboardGroup_A5_b71*>(this)); }
};
static_assert(sizeof(UnkBillboardGroup_l728df0) == 0x148, "layout");

struct UnkBillboardCharClass_l728df0 {
    u8 pad_0x0[0x5c];
    f32 collider_radius;  // 0x5c
    u8 pad_0x60[8];
    base::global::FilePathStrIdBase path_a;  // 0x68
    base::global::FilePathStrIdBase path_b;  // 0x70
    s32 field_0x78;
    s32 field_0x7c;
    f32 color_a[3];  // 0x80
    u32 field_0x8c;
    f32 color_b[3];  // 0x90
    f32 alpha_a;     // 0x9c
    f32 alpha_b;     // 0xa0
    u8 pad_0xa4[0x28];
    bool field_0xcc;
};
static_assert(__builtin_offsetof(UnkBillboardCharClass_l728df0, field_0xcc) == 0xcc, "layout");

struct UnkBillboard_l728df0 {
    u8 pad_0x0[0x30];
    UnkBillboardActor_l728df0* owner;  // 0x30
    u8 pad_0x38[8];
    UnkBillboardCharClass_l728df0* char_class;  // 0x40
    u32 id[2];                                  // 0x48
    UnkBillboardGroup_l728df0* groups;          // 0x50
    u8 pad_0x58[0xb8];
    s32 group_count;  // 0x110
    s32 max_members;  // 0x114
    s32 min_members;  // 0x118
};
static_assert(__builtin_offsetof(UnkBillboard_l728df0, min_members) == 0x118, "layout");

// What the manager makes a billboard from (UnkDropRequest2_ovb0208).
struct UnkBillboardRequest_l728df0 {
    u32 count;
    u32 field_0x4;
    u32 field_0x8;
    base::color::CColor4F color_a;  // 0xc
    u32 field_0x1c;
    base::color::CColor4F color_b;  // 0x20
    u32 field_0x30;
    u32 field_0x34;
    base::global::FilePathStrIdBase path;  // 0x38
    bool field_0x40;
    bool field_0x41;
    bool field_0x42;
    bool field_0x43;
    bool field_0x44;
    u8 pad_0x45[3];
    void* field_0x48;

    UnkBillboardRequest_l728df0()
        : count(0), field_0x4(0), field_0x8(0), color_a(1.0f, 1.0f, 1.0f, 1.0f), field_0x1c(0),
          color_b(1.0f, 1.0f, 1.0f, 1.0f), field_0x30(0), field_0x34(0), path{g_empty_file_path_id.data} {
        if (&g_file_path_pool->empty != path.data)
            ++path.data->ref_count;
    }

    // The two-step release the original does (it reloads the id after the decrement).
    void ReleasePath() {
        if (base::global::StringPool* pool = g_file_path_pool) {
            if (path.data && path.data != &pool->empty) {
                --path.data->ref_count;
                if (path.data->ref_count == 0) {
                    StringPool_Release(pool, path.data);
                    pool = g_file_path_pool;
                }
            }
            path.data = &pool->empty;
        }
    }
};
static_assert(sizeof(UnkBillboardRequest_l728df0) == 0x50, "request size");

static inline void* BillboardManager_l728df0() {
    void* manager = g_unk_71726da048;
    if (!manager) {
        manager = AllocateObject(0xe0, 0x3f);
        fn_7100e1bca4(manager);
        g_unk_71726da048 = manager;
    }
    return manager;
}

// The object when it is a billboard's collision component, or null.
static inline ReflectedObject* AsCollision_l728df0(ReflectedObject* object) {
    if (!object)
        return nullptr;
    return fn_710009d50c(object->refl_GetDynamicClass(), fn_7100723914()) ? object : nullptr;
}

// The collider's shape when it is a circle, or null.
static inline UnkBillboardShape_l728df0* Circle_l728df0(UnkCollisionObject* collider) {
    UnkBillboardShape_l728df0* shape = reinterpret_cast<UnkCollider_l728df0*>(collider)->shape;
    return shape && shape->Kind() == 2 ? shape : nullptr;
}

// Gives the collider's circle the billboard's radius.
static inline void SetRadius_l728df0(UnkBillboard_l728df0* self, UnkCollisionObject* collider) {
    if (UnkBillboardShape_l728df0* circle = Circle_l728df0(collider))
        fn_7100d618f8(reinterpret_cast<UnkSphereShape_ovb0135*>(circle), self->char_class->collider_radius);
}

// Links a collider and the group it joins.
static inline void Attach_l728df0(UnkColliderNode* group, UnkCollisionObject* object) {
    auto* collider = reinterpret_cast<UnkCollider_l728df0*>(object);
    auto& members = reinterpret_cast<UnkMembers_l728df0*>(group)->list;
    members.begin()[members.count] = reinterpret_cast<UnkColliderNode*>(object);
    ++members.count;
    collider->groups.Add(group);
    group->flags = group->flags | collider->Flags();
    group->field_0x6b = group->field_0x6b ? true : collider->field_0x6b;
    group->field_0x28 = collider->field_0x28;
}

void fn_7100728df0(UnkBillboard_l728df0* self) {
    const s32 count = self->group_count;
    if (count < 1 || self->min_members < 1 || self->max_members < self->min_members)
        return;
    if (self->char_class->path_a.data == &g_file_path_pool->empty || self->char_class->field_0x78 < 1 ||
        self->char_class->field_0x7c < 1)
        return;

    u64* block = static_cast<u64*>(AllocateArray((u64)count * sizeof(UnkBillboardGroup_l728df0) + 8, 5));
    *block = count;
    self->groups = new (block + 1) UnkBillboardGroup_l728df0[count];

    if (ReflectedObject* object = AsCollision_l728df0(self->owner->collision)) {
        auto* collision = reinterpret_cast<UnkBillboardCollision_l728df0*>(object);
        auto* tracker = static_cast<UnkTracker_71008618cc*>(
            g_unk_7101d47310->field_0x608 ? g_unk_7101d47310->field_0x608->field_0x820 : nullptr);
        UnkColliderNode* links = fn_7100862400(reinterpret_cast<UnkCollisionComponent_Groups_ovb0107*>(collision),
                                               &GameManagerIdTable().field_0xd90);
        for (s32 i = 0; i < self->group_count; ++i) {
            char text[16];
            sprintf(text, "%d", i);
            CStrId name(text, true);
            UnkCollisionObject* collider =
                fn_71008640a4(reinterpret_cast<UnkCollisionContainer*>(collision), &name);
            if (!collider) {
                UnkBillboardCallback_l728df0 on_a = {AsCollision_l728df0(self->owner->collision), fn_710072a100};
                UnkBillboardCallback_l728df0 on_b = {AsCollision_l728df0(self->owner->collision), fn_710072a104};
                UnkBillboardCallback_l728df0 on_c = {AsCollision_l728df0(self->owner->collision), fn_710072a108};
                collider = collision->Create(&name, &name, &CStrId::Empty(), &GameManagerIdTable().field_0x9f0,
                                             0x802180, &on_a, &on_b, &on_c, i);
            }
            if (collider)
                SetRadius_l728df0(self, collider);
            self->groups[i].collider = collider;
            Attach_l728df0(links, collider);
        }
        fn_7100d5a304(tracker, reinterpret_cast<ReflectedObject*>(links));
    }

    if (auto* scene = reinterpret_cast<UnkScene_l728df0*>(fn_7100defcd4(g_unk_7101d47310))) {
        if (UnkBillboardOwners_l728df0* owners = scene->billboard_owners)
            owners->list.Add(self->owner->collision);
    }

    UnkBillboardRequest_l728df0 request;
    request.field_0x40 = true;
    request.field_0x42 = true;
    request.field_0x43 = true;
    request.field_0x44 = true;
    request.field_0x48 = nullptr;
    request.count = self->group_count * self->max_members;
    request.field_0x4 = self->char_class->field_0x78;
    request.field_0x8 = self->char_class->field_0x7c;
    request.field_0x30 = 0;
    request.field_0x41 = self->char_class->field_0xcc;
    fn_7100030938(&request.color_a, 0, self->char_class->color_a[0], self->char_class->color_a[1],
                  self->char_class->color_a[2], self->char_class->alpha_a);
    request.field_0x1c = self->char_class->field_0x8c;
    fn_7100030938(&request.color_b, 0, self->char_class->color_b[0], self->char_class->color_b[1],
                  self->char_class->color_b[2], self->char_class->alpha_b);
    request.field_0x42 = false;
    request.field_0x48 = self->char_class;
    self->id[0] = fn_7100e1c014(BillboardManager_l728df0(),
                                reinterpret_cast<UnkDropTarget_ovb0208*>(&self->char_class->path_a),
                                reinterpret_cast<UnkDropRequest2_ovb0208*>(&request));
    self->id[1] = fn_7100e1c014(BillboardManager_l728df0(),
                                reinterpret_cast<UnkDropTarget_ovb0208*>(&self->char_class->path_b),
                                reinterpret_cast<UnkDropRequest2_ovb0208*>(&request));
    request.ReleasePath();
}
