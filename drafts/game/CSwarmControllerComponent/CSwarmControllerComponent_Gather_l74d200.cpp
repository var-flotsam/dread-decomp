// CSwarmControllerComponent's unit: hands the valid swarm members near a point to a searcher, drawing on each
// member's charge, and records the ones taken in the searcher owner's group (created on demand).
// Names and layouts are placeholders.
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/math/Vector3.h"
#include "game/CSwarmControllerComponent.h"
#include "game/UnkSwarmSlot.h"
#include "game/UnkTU1159.h"
#include "game/UnkTU2523.h"
#include "game/UnkVec3Result.h"
#include "types.h"

using base::global::CRntSmallDictionary;
using base::global::CRntVector;

struct UnkOffsetObj_1159_l7452d0;
struct UnkSwarmEntryArray_l74ea40;

void fn_710074ea40(UnkSwarmEntryArray_l74ea40* self, u32 n);

struct UnkTargetType_l74d200 {
    u8 pad_0x0[0x30];
    u64 id;  // 0x30
};

struct UnkTarget_l74d200 {
    UnkTargetType_l74d200* type;  // 0x0
};

struct UnkMember_l74d200 {
    u8 pad_0x0[0x58];
    UnkTarget_l74d200* target;  // 0x58
    u8 pad_0x60[0x124];
    f32 charge;  // 0x184
};

struct UnkMemberList_l74d200 {
    u8 pad_0x0[0xb8];
    UnkMember_l74d200** members;  // 0xb8
    u32 count;                    // 0xc0
    u8 pad_0xc4[0x1c];
    u32 active;  // 0xe0
};

// The searcher owner's group of taken members (a slot of the controller's map).
struct UnkSwarmGroup_l74d200 {
    char* vtable;  // 0x0
    u32 field_0x8;
    u32 pad_0xc;
    void* field_0x10;
    CRntVector<UnkMember_l74d200*> members;  // 0x18
};
static_assert(sizeof(UnkSwarmGroup_l74d200) == 0x40, "UnkSwarmGroup_l74d200 layout");

struct UnkSwarmController_l74d200 {
    u8 pad_0x0[0x278];
    CRntSmallDictionary<void*, UnkSwarmGroup_l74d200> groups;  // 0x278
};

struct UnkOwner_l74d200 {
    u8 pad_0x0[0x10];
    void* key;  // 0x10
};

struct UnkSearcher_l74d200 {
    u8 pad_0x0[0x8];
    UnkOwner_l74d200* owner;  // 0x8
    u8 pad_0x10[0x5c];
    UnkVec3Result position;  // 0x6c
    u8 pad_0x78[0x1c];
    u32 state;  // 0x94
    u8 pad_0x98[0x1c];
    u32 flags;  // 0xb4
    u8 pad_0xb8[0x40];
    f32 cost;  // 0xf8
};

struct UnkHandle_l74d200 {
    u8 pad_0x0[0x10];
    void* ref;  // 0x10
};

void fn_710074b680(UnkSwarmController_l74d200* self, UnkMember_l74d200* member, UnkSearcher_l74d200* searcher,
                   bool flag);

inline bool Contains(const CRntVector<UnkMember_l74d200*>& v, UnkMember_l74d200* member) {
    u64 n = v.count;
    u64 i = 0;
    for (; i < n; ++i)
        if (v.data[i] == member)
            break;
    return i != n;
}

inline UnkSwarmGroup_l74d200* AddGroup(UnkSwarmController_l74d200* self, void* key) {
    void* ref = reinterpret_cast<UnkHandle_l74d200*>(fn_7100d78378(static_cast<UnkWeakTarget*>(key)))->ref;
    base::IAllocator* allocator = GetDefaultAllocator();
    auto& groups = self->groups;
    if (groups.count == groups.capacity)
        fn_710074ea40(reinterpret_cast<UnkSwarmEntryArray_l74ea40*>(&groups), groups.step + groups.count);
    groups.keys[groups.count] = key;
    UnkSwarmGroup_l74d200* group = &groups.values[groups.count];
    group->field_0x8 = 0;
    group->vtable = g_unk_7101a6dee0 + 0x10;
    group->field_0x10 = ref;
    group->members.data = nullptr;
    group->members.count = 0;
    group->members.capacity = 0;
    group->members.step = 10;
    group->members.grow_on_access = true;
    group->members.flags = 0xf;
    group->members.allocator = allocator;
    u32 n = ++groups.count;
    UnkSwarmGroup_l74d200* end = &groups.values[n];
    return n ? &end[-1] : end;
}

void fn_710074d200(UnkSwarmController_l74d200* self, UnkMemberList_l74d200* list, const base::math::CVector2D* point,
                   UnkSearcher_l74d200* searcher, f32 radius) {
    const bool tracked = (searcher->flags & 0x30) != 0;
    CRntVector<UnkMember_l74d200*>* taken = nullptr;
    if (tracked && searcher->owner && searcher->owner->key) {
        UnkSwarmGroup_l74d200* group = self->groups.Find(searcher->owner->key);
        if (group != self->groups.End()) {
            if (group->field_0x10)
                taken = &group->members;
            else
                fn_710074a568(reinterpret_cast<UnkSwarmSlots*>(&self->groups), reinterpret_cast<UnkSwarmSlot*>(group));
        }
    }

    for (u64 i = 0; i < list->count && list->active != 0; ++i) {
        UnkMember_l74d200* member = list->members[i];
        bool near = true;
        if (radius > 0.0f) {
            base::math::Vector3 pos = fn_71007452d0(reinterpret_cast<const UnkOffsetObj_1159_l7452d0*>(member));
            base::math::CVector2D flat;
            fn_710007b430(&flat, reinterpret_cast<const base::math::CVector3D*>(&pos));
            f32 dx = point->x - flat.x;
            f32 dy = point->y - flat.y;
            near = !(dx * dx + dy * dy > radius);
        }
        if (taken && near)
            near = !Contains(*taken, member);
        if (!near)
            continue;
        if (!fn_7100744e1c(reinterpret_cast<UnkSwarmMember_ovb6*>(member)))
            continue;
        if (member->target == nullptr || member->target->type->id == 0x7531238cb72381d8ull)
            continue;
        if (!(member->charge > searcher->cost)) {
            fn_710074b680(self, member, searcher, false);
            continue;
        }
        UnkVec3Result pos = GetPositionFromParentAndOffset(reinterpret_cast<UnkStruct_71007455dc*>(member));
        searcher->position.x = pos.x;
        searcher->position.y = pos.y;
        searcher->position.z = pos.z;
        searcher->state |= 8;
        member->charge -= searcher->cost;
        if (!taken && tracked) {
            if (searcher->owner == nullptr) {
                taken = nullptr;
                continue;
            }
            void* key = searcher->owner->key;
            if (key == nullptr)
                continue;
            taken = &AddGroup(self, key)->members;
        }
        if (taken)
            taken->PushBack(member);
    }
}
