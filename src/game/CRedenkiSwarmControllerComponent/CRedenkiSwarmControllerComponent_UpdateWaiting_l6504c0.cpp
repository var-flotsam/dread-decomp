// CRedenkiSwarmControllerComponent's unit (tools/tu_map.py unit 977): the update of a swarm that waits. Once its
// delay is over and it stands in the current sub-area, the swarm's path gets the nodes from the kept node to the
// member furthest ahead, every member of that group moves to the new group they make, and the swarm goes to mode 2.
// Names and layouts are placeholders.
#include <new>

#include "base/global/CRntVector.h"
#include "base/global/UnkTwoStepStrId.h"
#include "base/math/CVector.h"
#include "base/math/Vector3.h"
#include "game/CFlockingSwarmControllerComponent.h"
#include "game/CRedenkiSwarmControllerComponent.h"
#include "game/CSwarmControllerComponent.h"
#include "game/SLogicPathNode.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2577.h"
#include "types.h"

using base::global::CRntVector;
using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;

struct UnkPathPointInit;
struct UnkRedenkiNamedList_ovb0084;
struct UnkSwarmPath_l73f888;
struct UnkSwarmNodeKey_l73f888;

struct UnkController_l6504c0;
struct UnkMember_l6504c0;

extern f32 g_unk_7101a5aee8;

void fn_710073ee48(UnkController_l6504c0* self, f32 dt);

// A node's key: its group and its index in the group.
struct UnkNodeKey_l6504c0 {
    u32 group;
    u32 index;
};

void fn_71007390d0(UnkController_l6504c0* self, UnkMember_l6504c0* member, const UnkNodeKey_l6504c0* key);

struct UnkMember_l6504c0 {
    u8 pad_0x0[0x24];
    bool active;  // 0x24
    u8 pad_0x25[0x48 - 0x25];
    UnkNodeKey_l6504c0 node;  // 0x48
    UnkNodeKey_l6504c0 next;  // 0x50
    u8 pad_0x58[0x69 - 0x58];
    bool changing_group;  // 0x69
    u8 pad_0x6a[0x148 - 0x6a];

    void SetNext(UnkNodeKey_l6504c0 key) { next = key; }
};
static_assert(sizeof(UnkMember_l6504c0) == 0x148, "UnkMember_l6504c0 layout");

struct UnkMemberList_l6504c0 {
    u8 pad_0x0[0x50];
    UnkMember_l6504c0* members;  // 0x50
    u8 pad_0x58[0x110 - 0x58];
    s32 count;  // 0x110

    bool IsActive(s64 i) {
        if (i >= count || !members)
            return false;
        return members[i].active;
    }
    UnkMember_l6504c0* At(s64 i) {
        if (i >= count)
            return nullptr;
        return members ? &members[i] : nullptr;
    }
};

struct UnkData_l6504c0 {
    u8 pad_0x0[0x10];
    UnkMemberList_l6504c0* list;  // 0x10
};

// A node of a path, and the copy of one that is added to a path.
struct UnkNode_l6504c0 {
    void** vtable;
    u32 values[5];  // 0x8

    UnkNode_l6504c0(const UnkNode_l6504c0& other) {
        vtable = reinterpret_cast<void**>(g_unk_7101cac8f0 + 0x10);
        values[0] = other.values[0];
        values[1] = other.values[1];
        values[2] = other.values[2];
        values[3] = other.values[3];
        values[4] = other.values[4];
    }
};
static_assert(sizeof(UnkNode_l6504c0) == 0x20, "UnkNode_l6504c0 layout");

// One group of nodes.
struct UnkRoute_l6504c0 {
    void** vtable;
    CRntVector<UnkNode_l6504c0> nodes;  // 0x8
    u8 pad_0x30[0x50 - 0x30];

    u32 Count() { return reinterpret_cast<u32 (*)(UnkRoute_l6504c0*)>(vtable[0x28 / 8])(this); }
    // Adds the node, a copy made for it.
    void Add(const UnkNode_l6504c0& node) {
        fn_7101059318(reinterpret_cast<UnkSwarmPath_l73f888*>(this), reinterpret_cast<const UnkPathPointInit*>(&node));
    }
};
static_assert(sizeof(UnkRoute_l6504c0) == 0x50, "UnkRoute_l6504c0 layout");

// The path's groups of nodes.
struct UnkPath_l6504c0 {
    void** vtable;
    u8 pad_0x8[0x8];
    UnkRoute_l6504c0* routes;  // 0x10

    u32 Count() { return reinterpret_cast<u32 (*)(UnkPath_l6504c0*)>(vtable[0x28 / 8])(this); }
    UnkRoute_l6504c0* Route(u32 i) {
        return reinterpret_cast<UnkRoute_l6504c0* (*)(UnkPath_l6504c0*, u32)>(vtable[0x30 / 8])(this, i);
    }
};

// The members at one group of nodes.
struct UnkGroup_l6504c0 {
    CRntVector<UnkMember_l6504c0*> members{0xf};
    u32 field_0x28 = 3;
    UnkEmptyStrId name;  // 0x30
};
static_assert(sizeof(UnkGroup_l6504c0) == 0x38, "UnkGroup_l6504c0 layout");

struct UnkGroups_l6504c0 {
    UnkGroup_l6504c0* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool grow_on_access;

    void Reserve(u32 n) { fn_710065b430(reinterpret_cast<CRntVector<UnkRedenkiNamedList_ovb0084>*>(this), n); }

    // The group at `index`, growing the array to it.
    UnkGroup_l6504c0& GrowAt(u32 index) {
        if (grow_on_access && count <= index) {
            u32 n = capacity;
            if (n <= index && step != 0)
                n = (index / step + 1) * step;
            Reserve(n);
            Reserve(index + 1);
            for (u32 i = count; i < index + 1; ++i)
                new (&data[i]) UnkGroup_l6504c0();
            count = index + 1;
        }
        return data[index];
    }
};

struct UnkTransform_l6504c0 {
    u8 pad_0x0[0x44];
    f32 x;  // 0x44
    u8 pad_0x48[0x54 - 0x48];
    f32 y;  // 0x54
    u8 pad_0x58[0x64 - 0x58];
    f32 z;  // 0x64

    Vector3 Translation() const { return Vector3(x, y, z); }
};

struct UnkController_l6504c0 {
    void** vtable;
    u8 pad_0x8[0x30 - 0x8];
    UnkTransform_l6504c0* transform;  // 0x30
    u8 pad_0x38[0x80 - 0x38];
    UnkPath_l6504c0* path;  // 0x80
    u8 pad_0x88[0xe8 - 0x88];
    UnkData_l6504c0* data;  // 0xe8
    u8 pad_0xf0[0x1a8 - 0xf0];
    UnkGroups_l6504c0 groups;  // 0x1a8
    u8 pad_0x1c0[0x2c8 - 0x1c0];
    UnkRoute_l6504c0 route;  // 0x2c8
    u8 pad_0x318[0x320 - 0x318];
    UnkNodeKey_l6504c0 target;  // 0x320
    u8 pad_0x328[0x395 - 0x328];
    bool field_0x395;
    u8 pad_0x396[0x568 - 0x396];
    f32 delay;  // 0x568
    f32 field_0x56c;

    UnkMemberList_l6504c0* List() { return data ? data->list : nullptr; }
    bool CanStart() { return reinterpret_cast<bool (*)(UnkController_l6504c0*)>(vtable[0x300 / 8])(this); }
};
static_assert(__builtin_offsetof(UnkController_l6504c0, field_0x56c) == 0x56c, "UnkController_l6504c0 layout");

// What this file reads of the sub-area manager.
struct UnkSubAreas_l6504c0 {
    u8 pad_0x0[0x3f0];
    UnkRecB_b189* current;  // 0x3f0
};

inline UnkManager* Manager_l6504c0() {
    UnkManager* manager = g_unk_7101d47360;
    if (!manager) {
        manager = static_cast<UnkManager*>(AllocateObject(0xae8, 0x3f));
        fn_7100ee1f34(manager);
        g_unk_7101d47360 = manager;
    }
    return manager;
}

// The node after `index` in a closed group of `count`.
inline u32 NextIndex_l6504c0(u32 index, u32 count) {
    return index + 1 == count ? 0 : index + 1;
}

// How far `index` is ahead of `from` in a closed group of `count`.
inline u32 Ahead_l6504c0(u32 index, u32 from, u32 count) {
    return index - from + (index < from ? count : 0);
}

// Where the node at `index` is in a path that got the nodes after `from` from `base` on.
inline u32 NewIndex_l6504c0(u32 index, u32 from, u32 count, u32 base) {
    return base + index - from - 1 + (from > index ? count : 0);
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_71006504c0(UnkController_l6504c0* self, f32 dt) {
    fn_710073ee48(self, dt);
    if (self->delay >= 0.0f) {
        self->delay -= dt;
        return;
    }
    UnkRecB_b189* current = reinterpret_cast<UnkSubAreas_l6504c0*>(Manager_l6504c0())->current;
    if (!current)
        return;

    CRntVector<UnkRecB_b189*> found(0xf);
    UnkManager* manager = Manager_l6504c0();
    bool anyFound;
    {
        CVector2D at;
        Vector3 pos = self->transform->Translation();
        fn_710007b430(&at, reinterpret_cast<const CVector3D*>(&pos));
        anyFound = fn_7100ee2bd8(reinterpret_cast<UnkObjMgrB_b189*>(manager), &found, &at, 4, nullptr);
    }
    if (anyFound) {
        bool inside = false;
        for (u32 i = 0; i < found.count && !inside; ++i)
            inside = found.GrowAt(i) == current;
        if (inside && self->field_0x56c > g_unk_7101a5aee8 && self->CanStart()) {
            // Lengthens the swarm's path by the nodes its members still have to pass, and moves the members to them.
            const s32 n = self->data->list->count;
            UnkNodeKey_l6504c0 key = {0, 0};
            for (s32 i = 0; i < n; i++) {
                if (!self->List()->IsActive(i))
                    continue;
                key = self->target;
                const u32 oldGroup = key.group;
                const u32 newGroup = self->path->Count();
                UnkGroup_l6504c0& group = self->groups.GrowAt(oldGroup);
                UnkRoute_l6504c0& way = self->route;
                const u32 base = way.nodes.count;
                if (group.members.count != 0) {
                    // The nodes up to the member furthest ahead.
                    UnkPath_l6504c0* path = self->path;
                    const u32 from = key.index;
                    const u32 count = path->Route(key.group)->Count();
                    u32 steps = 0;
                    for (UnkMember_l6504c0* member : group.members) {
                        if (member->active && key.group == member->next.group) {
                            u32 ahead = Ahead_l6504c0(member->next.index, from, count);
                            if (ahead > steps)
                                steps = ahead;
                        }
                    }
                    UnkRoute_l6504c0* route = &self->path->routes[oldGroup];
                    u32 index = NextIndex_l6504c0(from, count);
                    for (u32 j = 0; j < steps; j++) {
                        way.Add(UnkNode_l6504c0(route->nodes[index]));
                        index = NextIndex_l6504c0(index, count);
                    }
                    self->field_0x395 = true;

                    const u32 total = route->Count();
                    for (s32 j = 0; j < n; j++) {
                        UnkMember_l6504c0* member = self->data->list->At(j);
                        if (!member->active)
                            continue;
                        if (oldGroup == member->node.group) {
                            UnkNodeKey_l6504c0 node = {newGroup, NewIndex_l6504c0(member->node.index, from, total, base)};
                            fn_71007390d0(self, member, &node);
                        }
                        if (oldGroup == member->next.group) {
                            member->SetNext({newGroup, NewIndex_l6504c0(member->next.index, from, total, base)});
                            member->changing_group = newGroup != member->node.group;
                        }
                    }
                } else {
                    way.Add(UnkNode_l6504c0(*reinterpret_cast<const UnkNode_l6504c0*>(
                        fn_7100749e44(reinterpret_cast<UnkFlockingSwarm_l73f888*>(self),
                                      reinterpret_cast<UnkSwarmNodeKey_l73f888*>(&key)))));
                    self->field_0x395 = true;
                    for (s32 j = 0; j < n; j++) {
                        UnkMember_l6504c0* member = self->data->list->At(j);
                        if (oldGroup == member->next.group) {
                            member->SetNext({newGroup, base});
                            member->changing_group = newGroup != member->node.group;
                        }
                    }
                }
                break;
            }
            fn_710073f7bc(reinterpret_cast<UnkRedenkiSwarmController*>(self), 2);
        }
    }
    found.Free();
}
