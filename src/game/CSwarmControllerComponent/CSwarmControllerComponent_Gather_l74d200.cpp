// CSwarmControllerComponent's unit: hands the valid swarm members near a point to a searcher, drawing on each
// member's charge, and records the ones taken in the searcher owner's group (created on demand).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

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

    UnkSwarmGroup_l74d200(void* ref)
        : vtable(g_unk_7101a6dee0 + 0x10), field_0x8(0), field_0x10(ref), members(0xf) {}
    UnkSwarmGroup_l74d200(UnkSwarmGroup_l74d200&& other)
        : vtable(g_unk_7101a6dee0 + 0x10), field_0x8(0), field_0x10(other.field_0x10),
          members(static_cast<CRntVector<UnkMember_l74d200*>&&>(other.members)) {}
};
static_assert(sizeof(UnkSwarmGroup_l74d200) == 0x40, "UnkSwarmGroup_l74d200 layout");

using UnkSwarmGroups_l74d200 = CRntSmallDictionary<void*, UnkSwarmGroup_l74d200>;

struct UnkSwarmController_l74d200 {
    u8 pad_0x0[0x278];
    UnkSwarmGroups_l74d200 groups;  // 0x278
};

struct UnkOwner_l74d200 {
    u8 pad_0x0[0x10];
    void* key;  // 0x10
};

// A point as its plane part and its height.
struct UnkPoint_l74d200 {
    base::math::CVector2D xy;
    f32 z;
    UnkPoint_l74d200(const base::math::CVector2D& xy_, const f32& z_) : xy(xy_), z(z_) {}
};

struct UnkSearcher_l74d200 {
    u8 pad_0x0[0x8];
    UnkOwner_l74d200* owner;  // 0x8
    u8 pad_0x10[0x5c];
    UnkPoint_l74d200 position;  // 0x6c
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

struct UnkSwarmController_l74b57c;
struct UnkSwarmMember_l74b57c;

// The key of the searcher's owner in the map of groups.
static inline void* OwnerKey_l74d200(const UnkSearcher_l74d200* searcher) {
    return searcher->owner ? searcher->owner->key : nullptr;
}

// Where the group lists `member`, or its end.
static inline UnkMember_l74d200* const* Find_l74d200(const CRntVector<UnkMember_l74d200*>* members,
                                                     UnkMember_l74d200* const& member) {
    for (u32 i = 0; i < members->count; ++i)
        if (members->data[i] == member)
            return &members->data[i];
    return &members->data[members->count];
}

// Moves `group` into the map under `key` and returns it there.
static inline UnkSwarmGroup_l74d200* AddGroup_l74d200(UnkSwarmGroups_l74d200* groups, void* key,
                                                     UnkSwarmGroup_l74d200&& group) {
    if (groups->count == groups->capacity)
        fn_710074ea40(reinterpret_cast<UnkSwarmEntryArray_l74ea40*>(groups), groups->step + groups->count);
    groups->keys[groups->count] = key;
    new (&groups->values[groups->count]) UnkSwarmGroup_l74d200(static_cast<UnkSwarmGroup_l74d200&&>(group));
    u32 n = groups->count + 1;
    UnkSwarmGroup_l74d200* end = &groups->values[n];
    UnkSwarmGroup_l74d200* first = groups->values;
    groups->count = n;
    return n ? end - 1 : first;
}

struct UnkSwarmTarget_A5_b65;

void fn_710074d200(void* controller, void* members, void* centre, UnkSwarmTarget_A5_b65* request, bool, f32 radius) {
    auto* self = static_cast<UnkSwarmController_l74d200*>(controller);
    auto* list = static_cast<UnkMemberList_l74d200*>(members);
    auto* point = static_cast<const base::math::CVector2D*>(centre);
    auto* searcher = reinterpret_cast<UnkSearcher_l74d200*>(request);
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
            near = Find_l74d200(taken, member) == &taken->data[taken->count];
        if (!near)
            continue;
        if (!fn_7100744e1c(reinterpret_cast<UnkUnit2560Element*>(member)))
            continue;
        if (member->target == nullptr || member->target->type->id == 0x7531238cb72381d8ull)
            continue;
        if (member->charge > searcher->cost) {
        UnkVec3Result pos = GetPositionFromParentAndOffset(reinterpret_cast<UnkStruct_71007455dc*>(member));
        const UnkPoint_l74d200& point3 = reinterpret_cast<const UnkPoint_l74d200&>(pos);
        searcher->position = UnkPoint_l74d200(point3.xy, point3.z);
        searcher->state |= 8;
        member->charge -= searcher->cost;
        if (!taken && tracked) {
            if (void* key = OwnerKey_l74d200(searcher)) {
                void* ref = reinterpret_cast<UnkHandle_l74d200*>(fn_7100d78378(static_cast<UnkWeakTarget*>(key)))->ref;
                taken = &AddGroup_l74d200(&self->groups, key, UnkSwarmGroup_l74d200(ref))->members;
            }
        }
        if (taken)
            taken->PushBack(member);
        } else {
            fn_710074b680(reinterpret_cast<UnkSwarmController_l74b57c*>(self),
                          reinterpret_cast<UnkSwarmMember_l74b57c*>(member), searcher, false);
        }
    }
}
