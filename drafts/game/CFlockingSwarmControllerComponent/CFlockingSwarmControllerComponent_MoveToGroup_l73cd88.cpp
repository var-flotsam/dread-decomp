// CFlockingSwarmControllerComponent unit (unit 1158 of tools/tu_map.py): sends the members of one group to the
// allowed node nearest to any of them. When a route to that node is found, its points become the swarm's path and
// every member is turned, along the shorter way, to walk to where the nearest one leaves its own. Names and layouts
// are placeholders.
#include <math.h>

#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "game/CFlockingSwarmControllerComponent.h"
#include "game/CSwarmControllerComponent.h"
#include "game/SLogicPathNode.h"
#include "game/UnkTU1161.h"
#include "game/UnkVec3Result.h"
#include "game/navmesh/SNavMeshPath.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkOwnedList;
struct UnkPair_l73ca30;
struct UnkSwarmController_710074bc40;
struct UnkSwarmController_l74e028;
struct UnkSwarmMember_l73f888;
struct UnkSwarmPathPos_710074bc40;
struct UnkSwarmSlot_l74e028;

UnkOwnedList* fn_710073d630(base::global::CRntVector<UnkOwnedList>* self, u32 index);
UnkPair_l73ca30* fn_710073ca30(base::global::CRntVector<UnkPair_l73ca30>* self, u32 index);
bool fn_7100749ebc(UnkSwarmController_l74e028* self, UnkSwarmSlot_l74e028* slot);
f32 fn_710074bc40(UnkSwarmController_710074bc40* self, const UnkSwarmPathPos_710074bc40& a, f32 fa,
                  const UnkSwarmPathPos_710074bc40& b, f32 fb);
void fn_7100748370(UnkSwarmController_A5_b68* self, void* member, u32 index);
void fn_710073912c(UnkFlockingSwarm_l73f888* self, UnkSwarmMember_l73f888* member, s32 group);

// A node of the swarm's node graph: its group and its index within it.
struct UnkSwarmNodeKey_l73cd88 {
    s32 group;
    u32 index;

    bool operator==(const UnkSwarmNodeKey_l73cd88& other) const {
        return index == other.index && group == other.group;
    }
};

static inline UnkSwarmNodeKey_l73cd88 NodeKey(s32 group, u32 index) {
    return {group, index};
}

struct UnkSwarmPoint_l73cd88 {
    void** vtable;

    const CVector3D* Pos() {
        return reinterpret_cast<const CVector3D* (*)(UnkSwarmPoint_l73cd88*)>(vtable[0x18 / 8])(this);
    }
};

// A list of points: a group's nodes, or a route.
struct UnkSwarmPoints_l73cd88 {
    void** vtable;

    u32 Count() { return reinterpret_cast<u32 (*)(UnkSwarmPoints_l73cd88*)>(vtable[0x28 / 8])(this); }
    UnkSwarmPoint_l73cd88* Point(u32 index) {
        return reinterpret_cast<UnkSwarmPoint_l73cd88* (*)(UnkSwarmPoints_l73cd88*, u32)>(vtable[0x30 / 8])(this,
                                                                                                          index);
    }
};

// The route search's scratch space (fn_71002acfe4 builds it, fn_71002ad0dc releases it).
struct UnkSwarmRouteScratch_l73cd88 {
    u8 pad_0x0[0x10];
    UnkSwarmPoints_l73cd88 route;  // 0x10
    u8 pad_0x18[0x12a88 - 0x18];

    UnkSwarmRouteScratch_l73cd88() { fn_71002acfe4(this); }
    ~UnkSwarmRouteScratch_l73cd88() { fn_71002ad0dc(reinterpret_cast<UnkObject_71002ad0dc*>(this)); }
};

struct UnkSwarmPathPoint_l73cd88 {
    void** vtable;
    u8 pad_0x8[0x18];
    ~UnkSwarmPathPoint_l73cd88() { reinterpret_cast<void (*)(UnkSwarmPathPoint_l73cd88*)>(vtable[1])(this); }
};

struct UnkSwarmPath_l73cd88 {
    void** vtable;
    base::global::CRntVector<UnkSwarmPathPoint_l73cd88> points;  // 0x8
};

struct UnkSwarmMember_l73cd88 {
    u8 pad_0x0[0x24];
    bool active;  // 0x24
    u8 pad_0x25[0x23];
    UnkSwarmNodeKey_l73cd88 node;       // 0x48
    UnkSwarmNodeKey_l73cd88 next_node;  // 0x50
    u8 pad_0x58[0xc];
    f32 distance;  // 0x64: to the next node
    u8 pad_0x68;
    bool changing_group;  // 0x69
    u8 pad_0x6a[0x2a];
    CVector3D side;  // 0x94
    u8 pad_0xa0[0xa8];

    UnkSwarmNodeKey_l73cd88 Node() const { return node; }
    UnkSwarmNodeKey_l73cd88 NextNode() const { return next_node; }
    void SetNodes(UnkSwarmNodeKey_l73cd88 from, UnkSwarmNodeKey_l73cd88 to) {
        node = from;
        next_node = to;
    }
};
static_assert(sizeof(UnkSwarmMember_l73cd88) == 0x148, "member size");

struct UnkSwarm_l73cd88 {
    u8 pad_0x0[0x50];
    UnkSwarmMember_l73cd88* members;  // 0x50
    u8 pad_0x58[0xb8];
    s32 count;  // 0x110

    // Whether there is a member `index`.
    bool Has(s32 index) const { return index < count && members; }
};

struct UnkSwarmHolder_l73cd88 {
    u8 pad_0x0[0x10];
    UnkSwarm_l73cd88* swarm;  // 0x10
};

struct UnkSwarmGroups_l73cd88 {
    void** vtable;
    u32 Count() { return reinterpret_cast<u32 (*)(UnkSwarmGroups_l73cd88*)>(vtable[0x28 / 8])(this); }
};

// Where the members leave the group for the route: past which node, how far from it, and where it leads.
struct UnkSwarmExit_l73cd88 {
    UnkSwarmNodeKey_l73cd88 from;  // 0x0
    f32 distance;                  // 0x8
    UnkSwarmNodeKey_l73cd88 to;    // 0xc
};

struct UnkFlockingSwarm_l73cd88 {
    void** vtable;
    u8 pad_0x8[0x78];
    UnkSwarmGroups_l73cd88* groups;  // 0x80
    u8 pad_0x88[0x60];
    UnkSwarmHolder_l73cd88* holder;  // 0xe8
    u8 pad_0xf0[0x28];
    base::global::CRntVector<base::global::CRntVector<UnkSwarmNodeKey_l73cd88>> exits;  // 0x118: each group's
    u8 pad_0x140[0x188];
    UnkSwarmPath_l73cd88 path;  // 0x2c8
    u8 pad_0x2f8[0x9d];
    bool leaving;  // 0x395
    u8 pad_0x396[0xa];
    UnkSwarmExit_l73cd88 exit;                                 // 0x3a0
    base::global::CRntVector<UnkSwarmMember_l73cd88*> leavers;  // 0x3b8

    UnkSwarm_l73cd88* Swarm() { return holder ? holder->swarm : nullptr; }
    UnkSwarmMember_l73cd88* Member(s32 index) {
        UnkSwarm_l73cd88* swarm = Swarm();
        return swarm->Has(index) ? &swarm->members[index] : nullptr;
    }
    UnkSwarmPoints_l73cd88* Group(u32 index) {
        return reinterpret_cast<UnkSwarmPoints_l73cd88* (*)(UnkFlockingSwarm_l73cd88*, u32)>(vtable[0x1a8 / 8])(
            this, index);
    }
    UnkSwarmPoint_l73cd88* Node(UnkSwarmNodeKey_l73cd88* key) {
        return reinterpret_cast<UnkSwarmPoint_l73cd88*>(fn_7100749e44(
            reinterpret_cast<UnkFlockingSwarm_l73f888*>(this), reinterpret_cast<UnkSwarmNodeKey_l73f888*>(key)));
    }
    base::global::CRntVector<UnkSwarmNodeKey_l73cd88>* Exits(u32 group) {
        return reinterpret_cast<base::global::CRntVector<UnkSwarmNodeKey_l73cd88>*>(
            fn_710073d630(reinterpret_cast<base::global::CRntVector<UnkOwnedList>*>(&exits), group));
    }
    bool IsFree(UnkSwarmNodeKey_l73cd88* key) {
        return fn_7100749ebc(reinterpret_cast<UnkSwarmController_l74e028*>(this),
                             reinterpret_cast<UnkSwarmSlot_l74e028*>(key));
    }
    f32 WayLength(const UnkSwarmNodeKey_l73cd88& a, f32 fa, const UnkSwarmNodeKey_l73cd88& b, f32 fb) {
        return fn_710074bc40(reinterpret_cast<UnkSwarmController_710074bc40*>(this),
                             reinterpret_cast<const UnkSwarmPathPos_710074bc40&>(a), fa,
                             reinterpret_cast<const UnkSwarmPathPos_710074bc40&>(b), fb);
    }
    const UnkSwarmNodeKey_l73cd88& ExitNode() { return exit.from; }
};
static_assert(__builtin_offsetof(UnkFlockingSwarm_l73cd88, path) == 0x2c8, "layout");
static_assert(__builtin_offsetof(UnkFlockingSwarm_l73cd88, leavers) == 0x3b8, "layout");

static inline UnkVec3Result Position(UnkSwarmMember_l73cd88* member) {
    return fn_7100745e24(reinterpret_cast<UnkParent_71007455dc*>(member));
}

static inline CVector3D Negated(const CVector3D& v) {
    CVector3D n;
    n.x = -v.x;
    n.y = -v.y;
    n.z = -v.z;
    return n;
}

static inline f32 Length(const CVector3D& v) {
    return sqrtf(v.x * v.x + v.y * v.y + v.z * v.z);
}

static inline CVector3D Between(const CVector3D& to, const CVector3D& from) {
    CVector3D d;
    d.x = to.x - from.x;
    d.y = to.y - from.y;
    d.z = to.z - from.z;
    return d;
}

// Turns the member's side to the left of `way` and returns the way's length.
static inline f32 FaceAlong(UnkSwarmMember_l73cd88* member, const CVector3D& way) {
    f32 length = Length(way);
    if (length > 0.0f) {
        member->side.x = -way.y / length;
        member->side.y = way.x / length;
        member->side.z = 0.0f;
    }
    return length;
}

void fn_710073cd88(UnkFlockingSwarm_l73cd88* self) {
    s32 group = -1;
    f32 nearest = 122500.0f;
    UnkSwarmNodeKey_l73cd88* goal = nullptr;
    UnkSwarmMember_l73cd88* leader = nullptr;
    for (s32 i = 0; i < self->holder->swarm->count; ++i) {
        UnkSwarmMember_l73cd88* member = self->Member(i);
        if (!member || !member->active)
            continue;
        u32 member_group = member->node.group;
        if (self->groups->Count() <= member_group)
            continue;
        if (group < 0)
            group = member_group;
        else if (group != static_cast<s32>(member_group))
            return;
        for (u32 j = 0; j < self->Exits(member_group)->count; ++j) {
            UnkSwarmNodeKey_l73cd88* key = reinterpret_cast<UnkSwarmNodeKey_l73cd88*>(fn_710073ca30(
                reinterpret_cast<base::global::CRntVector<UnkPair_l73ca30>*>(self->Exits(member_group)), j));
            const CVector3D* place = self->Node(key)->Pos();
            f32 x = place->x;
            f32 z = place->z;
            f32 y = place->y;
            if (!self->IsFree(key))
                continue;
            UnkVec3Result at = Position(member);
            f32 dx = at.x - x;
            f32 dy = at.y - y;
            f32 dz = at.z - z;
            f32 distance = dx * dx + dy * dy + dz * dz;
            if (distance < nearest) {
                nearest = distance;
                leader = member;
                goal = key;
            }
        }
    }
    if (!goal)
        return;

    self->exit.from = leader->next_node;
    self->exit.distance = leader->distance;
    self->exit.to = *goal;

    UnkSwarmRouteScratch_l73cd88 scratch;
    CVector2D from;
    {
        UnkVec3Result at = Position(leader);
        fn_710007b430(&from, reinterpret_cast<const CVector3D*>(&at));
    }
    CVector2D to;
    fn_710007b430(&to, self->Node(goal)->Pos());
    if (!fn_710073cbe4(reinterpret_cast<UnkRedenkiSwarm_ovb0084*>(self), &from, &to,
                       reinterpret_cast<UnkRedenkiScratch_ovb0084*>(&scratch), false))
        return;

    self->path.points.Clear();
    self->leaving = true;
    for (u32 i = 0; i < scratch.route.Count() - 1; ++i)
        fn_71010592b0(reinterpret_cast<UnkMinimapPath_CMinimapData*>(&self->path), scratch.route.Point(i)->Pos());

    f32 leader_distance = leader->distance;
    for (s32 i = 0; i < self->holder->swarm->count; ++i) {
        UnkSwarmMember_l73cd88* member = self->Member(i);
        if (!member || !member->active)
            continue;
        if (member == leader) {
            UnkSwarmNodeKey_l73cd88 next = {0, 0};
            if (self->path.points.count >= 2) {
                next = NodeKey(self->groups->Count(), 1);
                self->leavers.PushBack(member);
            } else {
                next = *goal;
            }
            leader->next_node = next;
            leader->changing_group = leader->node.group != next.group;
            UnkSwarmNodeKey_l73cd88 node = leader->node;
            CVector3D start = *self->Node(&node)->Pos();
            leader->distance = FaceAlong(leader, Between(*self->Node(&next)->Pos(), start));
        } else {
            self->leavers.PushBack(member);
            f32 distance;
            if (member->NextNode() == self->ExitNode()) {
                UnkSwarmNodeKey_l73cd88 next = {static_cast<s32>(self->groups->Count()), 0};
                member->next_node = next;
                member->changing_group = next.group != member->node.group;
                UnkSwarmNodeKey_l73cd88 node = leader->node;
                CVector3D start = *self->Node(&node)->Pos();
                CVector3D way = Between(*self->Node(&next)->Pos(), start);
                f32 inv = 1.0f / (Length(way) + 0.0001f);
                way.x *= inv;
                way.y *= inv;
                way.z *= inv;
                distance = FaceAlong(member, way);
            } else {
                f32 onward = self->WayLength(member->NextNode(), member->distance, self->ExitNode(), leader_distance);
                f32 back = self->WayLength(self->ExitNode(), leader_distance, member->NextNode(), member->distance);
                if (!(back < onward))
                    continue;
                // Turns round: its next node becomes the one it comes from.
                UnkSwarmNodeKey_l73cd88 node = member->Node();
                UnkSwarmNodeKey_l73cd88 next = member->NextNode();
                if (next.group != node.group) {
                    fn_7100748370(reinterpret_cast<UnkSwarmController_A5_b68*>(self), member, node.group);
                    fn_710073912c(reinterpret_cast<UnkFlockingSwarm_l73f888*>(self),
                                  reinterpret_cast<UnkSwarmMember_l73f888*>(member), next.group);
                }
                member->SetNodes(next, node);
                member->changing_group = next.group != node.group;
                member->side = Negated(member->side);
                UnkSwarmPoints_l73cd88* nodes = self->Group(node.group);
                u32 count = nodes->Count();
                u32 after = node.index + 1 < count ? node.index + 1 : 0;
                const CVector3D* end = nodes->Point(after)->Pos();
                const CVector3D* start = nodes->Point(node.index)->Pos();
                f32 dx = end->x - start->x;
                f32 dy = end->y - start->y;
                f32 dz = end->z - start->z;
                distance = sqrtf(dx * dx + dy * dy + dz * dz) - member->distance;
            }
            member->distance = distance;
        }
    }
}
