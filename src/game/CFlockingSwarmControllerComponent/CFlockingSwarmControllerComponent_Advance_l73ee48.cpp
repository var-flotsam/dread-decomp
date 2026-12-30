// CFlockingSwarmControllerComponent unit (tools/tu_map.py unit 1158): moves every active member along its way. One
// that has passed its next node takes the node after it and turns to face it; then each gets the distance to its
// next node, how far it is to the side of its way and the room it has there.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVector.h"
#include "base/math/UnkZeroVector3.h"
#include "base/math/Vector3.h"
#include "game/CFlockingSwarmControllerComponent.h"
#include "game/CSwarmControllerComponent.h"
#include "game/UnkTU1161.h"
#include "game/UnkVec3Result.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;

struct UnkSwarmController_A5_b68;
struct UnkSwarmMember_l73f888;

// A node of the swarm's node graph: its group and its index within it.
struct UnkSwarmNodeKey_l73ee48 {
    u32 group;
    u32 index;

    bool operator==(const UnkSwarmNodeKey_l73ee48& other) const {
        return index == other.index && group == other.group;
    }
};

struct UnkSwarmNode_l73ee48 {
    void** vtable;
    u8 pad_0x8[0xc];
    f32 room;  // 0x14, how far from the way members may go there

    const Vector3& Pos() {
        return *reinterpret_cast<const Vector3* (*)(UnkSwarmNode_l73ee48*)>(vtable[0x18 / 8])(this);
    }
};

// A list of a group's nodes, or of the groups.
struct UnkSwarmList_l73ee48 {
    void** vtable;
    u32 Count() { return reinterpret_cast<u32 (*)(UnkSwarmList_l73ee48*)>(vtable[0x28 / 8])(this); }
};

struct UnkSwarmMember_l73ee48 {
    u8 pad_0x0[0x24];
    bool active;  // 0x24
    u8 pad_0x25[0x1f];
    f32 size;                           // 0x44
    UnkSwarmNodeKey_l73ee48 node;       // 0x48
    UnkSwarmNodeKey_l73ee48 next_node;  // 0x50
    u8 pad_0x58[0x4];
    f32 lateral;     // 0x5c
    f32 half_width;  // 0x60
    f32 distance;    // 0x64: to the next node
    u8 pad_0x68;
    bool changing_group;  // 0x69
    u8 pad_0x6a[0x1e];
    Vector3 heading;  // 0x88
    CVector3D side;     // 0x94: across the way it follows
    u8 pad_0xa0[0xa8];
};
static_assert(sizeof(UnkSwarmMember_l73ee48) == 0x148, "member size");

struct UnkSwarm_l73ee48 {
    u8 pad_0x0[0x50];
    UnkSwarmMember_l73ee48* members;  // 0x50
    u8 pad_0x58[0xb8];
    s32 count;  // 0x110

    // Whether there is a member `index`.
    bool Has(s32 index) const { return index < count && members; }
};

struct UnkSwarmHolder_l73ee48 {
    u8 pad_0x0[0x10];
    UnkSwarm_l73ee48* swarm;  // 0x10
};

struct UnkFlockingSwarm_l73ee48 {
    void** vtable;
    u8 pad_0x8[0x78];
    UnkSwarmList_l73ee48* groups;  // 0x80
    u8 pad_0x88[0x60];
    UnkSwarmHolder_l73ee48* holder;  // 0xe8
    u8 pad_0xf0[0x230];
    UnkSwarmNodeKey_l73ee48 goal_node;  // 0x320
    u8 pad_0x328[0x10];
    u32 rules;  // 0x338
    u8 pad_0x33c[0x54];
    s32 mode;  // 0x390

    UnkSwarm_l73ee48* Swarm() { return holder ? holder->swarm : nullptr; }
    UnkSwarmMember_l73ee48* Member(s32 index) {
        UnkSwarm_l73ee48* swarm = Swarm();
        return swarm->Has(index) ? &swarm->members[index] : nullptr;
    }
    UnkSwarmNode_l73ee48* Node(UnkSwarmNodeKey_l73ee48* key) {
        return reinterpret_cast<UnkSwarmNode_l73ee48*>(fn_7100749e44(
            reinterpret_cast<UnkFlockingSwarm_l73f888*>(this), reinterpret_cast<UnkSwarmNodeKey_l73f888*>(key)));
    }
    UnkSwarmList_l73ee48* Group(u32 index) {
        return reinterpret_cast<UnkSwarmList_l73ee48* (*)(UnkFlockingSwarm_l73ee48*, u32)>(vtable[0x1a8 / 8])(this,
                                                                                                            index);
    }
    void Call(u32 slot) { reinterpret_cast<void (*)(UnkFlockingSwarm_l73ee48*)>(vtable[slot / 8])(this); }
    void OnSharpTurn(UnkSwarmMember_l73ee48* member) {
        reinterpret_cast<void (*)(UnkFlockingSwarm_l73ee48*, UnkSwarmMember_l73ee48*)>(vtable[0x2c8 / 8])(this,
                                                                                                         member);
    }
};
static_assert(__builtin_offsetof(UnkFlockingSwarm_l73ee48, mode) == 0x390, "layout");

// Whether v is in [-0.001, 0.001].
inline bool IsNearZero_710073ee48(f32 v) {
    return v - 0.001f <= 0.0f && v + 0.001f >= 0.0f;
}

template <class A, class B>
inline f32 Distance1_710073ee48(const A& a, const B& b) {
    return fabsf(a.x - b.x) + fabsf(a.y - b.y) + fabsf(a.z - b.z);
}

inline bool IsNear_710073ee48(const CVector3D& a, const CVector3D& b) {
    return fabsf(a.x - b.x) < 0.01f && fabsf(a.y - b.y) < 0.01f && fabsf(a.z - b.z) < 0.01f;
}

template <class A, class B>
inline f32 Dot_710073ee48(const A& a, const B& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

template <class T>
inline f32 Length_710073ee48(const T& v) {
    return sqrtf(v.x * v.x + v.y * v.y + v.z * v.z);
}

template <class A, class B>
inline f32 AngleBetween_710073ee48(const A& a, const B& b) {
    f32 cos_angle = Dot_710073ee48(a, b) / (Length_710073ee48(a) * Length_710073ee48(b));
    if (cos_angle >= 1.0f)
        return 0.0f;
    if (cos_angle <= -1.0f)
        return 3.14159265f;
    return acosf(cos_angle);
}

inline f32 Lerp_710073ee48(f32 a, f32 b, f32 t) {
    if (t >= 1.0f)
        return b;
    if (t < 0.0f)
        return a;
    return a * (1.0f - t) + b * t;
}

void fn_710073ee48(UnkController_l6504c0* controller, f32) {
    // This function's view of the controller.
    UnkFlockingSwarm_l73ee48* self = reinterpret_cast<UnkFlockingSwarm_l73ee48*>(controller);
    bool found;
    u8 in_graph = 1;
    s32 count = self->holder->swarm->count;
    for (s32 i = 0; i < count; ++i) {
        UnkSwarmMember_l73ee48* member = &self->holder->swarm->members[i];
        if (!member->active)
            continue;
        self->rules |= 1;
        UnkVec3Result pos = fn_7100745e24(reinterpret_cast<UnkParent_71007455dc*>(member));
        UnkSwarmNodeKey_l73ee48 next = member->next_node;
        UnkSwarmNode_l73ee48* node = self->Node(&next);
        if (!node)
            continue;
        Vector3 goal = node->Pos();
        const CVector3D side = member->side;
        Vector3 before(side.y, -side.x, 0.0f);
        Vector3 heading(goal.x - pos.x, goal.y - pos.y, goal.z - pos.z);
        f32 distance = Length_710073ee48(heading);
        bool reached;
        if (IsNearZero_710073ee48(distance)) {
            reached = true;
        } else {
            heading.x /= distance;
            heading.y /= distance;
            heading.z /= distance;
            reached = Dot_710073ee48(before, heading) < 0.0f;
        }
        if (reached) {
            // Takes the first node after it that is not at the same place.
            UnkSwarmNodeKey_l73ee48 current = member->next_node;
            bool same;
            do {
                UnkSwarmList_l73ee48* nodes = self->Group(next.group);
                if (nodes) {
                    if (next.index < nodes->Count() - 1)
                        ++next.index;
                    else if (next.group < self->groups->Count())
                        next.index = 0;
                    else
                        next = self->goal_node;
                    found = true;
                } else {
                    found = false;
                    in_graph = 0;
                }
                UnkSwarmNode_l73ee48* a = self->Node(&current);
                UnkSwarmNode_l73ee48* b = self->Node(&next);
                if (!a || !b) {
                    found = false;
                    break;
                }
                same = current == next;
                if (!same) {
                    CVector2D pa;
                    fn_710007b430(&pa, reinterpret_cast<const CVector3D*>(&a->Pos()));
                    CVector2D pb;
                    fn_710007b430(&pb, reinterpret_cast<const CVector3D*>(&b->Pos()));
                    same = fabsf(pa.x - pb.x) + fabsf(pa.y - pb.y) < 0.001f;
                }
            } while (found && same);
            if (found) {
                const u32 group = member->node.group;
                if (current.group != group) {
                    fn_7100748370(reinterpret_cast<UnkSwarmController_A5_b68*>(self), member, group);
                    fn_710073912c(reinterpret_cast<UnkFlockingSwarm_l73f888*>(self),
                                  reinterpret_cast<UnkSwarmMember_l73f888*>(member), current.group);
                }
                member->node = current;
                member->next_node = next;
                member->changing_group = member->next_node.group != member->node.group;
                node = self->Node(&next);
                const Vector3& place = node->Pos();
                Vector3 leg(place.x - goal.x, place.y - goal.y, place.z - goal.z);
                if (IsNearZero_710073ee48(fabsf(leg.x) + fabsf(leg.y))) {
                    distance = 0.0f;
                    heading = member->heading;
                } else {
                    const f32 inv = 1.0f / (Length_710073ee48(leg) + 0.0001f);
                    goal = node->Pos();
                    Vector3 way;
                    if (IsNearZero_710073ee48(Distance1_710073ee48(goal, pos))) {
                        const Vector3& left = self->Node(&current)->Pos();
                        way = Vector3(goal.x - left.x, goal.y - left.y, goal.z - left.z);
                    } else {
                        way = Vector3(goal.x - pos.x, goal.y - pos.y, goal.z - pos.z);
                    }
                    leg.x *= inv;
                    leg.y *= inv;
                    leg.z *= inv;
                    distance = Length_710073ee48(way);
                    member->half_width = node->room;
                    if (AngleBetween_710073ee48(leg, before) > 1.9634955f)
                        self->OnSharpTurn(member);
                    heading = Vector3(way.x / distance, way.y / distance, way.z / distance);
                    member->side = CVector3D{-leg.y, leg.x, 0.0f};
                }
            }
        }
        member->distance = distance;
        member->heading = heading;

        UnkSwarmNodeKey_l73ee48 key = member->node;
        if (UnkSwarmNode_l73ee48* from = self->Node(&key)) {
            const Vector3 start = from->Pos();
            CVector3D leg = {goal.x - start.x, goal.y - start.y, goal.z - start.z};
            f32 lateral = member->lateral;
            if (!IsNearZero_710073ee48(leg.x + leg.y)) {
                lateral = fabsf(distance * sinf(AngleBetween_710073ee48(heading, leg)));
                member->lateral = lateral;
            }
            f32 room;
            if (IsNear_710073ee48(leg, g_unk_710164779c)) {
                room = from->room;
            } else {
                const f32 t = 1.0f - distance / Length_710073ee48(leg);
                room = Lerp_710073ee48(from->room, node->room, t);
            }
            room -= lateral;
            member->size = !(room < 10.0f) ? room : 10.0f;
        }
    }
    if (!in_graph) {
        self->Call(0x270);
        return;
    }

    // Once every member is out of the groups, what the swarm was doing is over.
    u32 members = self->holder->swarm->count;
    for (u32 i = 0; i < members; ++i) {
        UnkSwarmMember_l73ee48* member = self->Member(i);
        if (!member || !member->active)
            continue;
        u32 group = member->node.group;
        if (self->groups->Count() <= group)
            return;
    }
    if (self->mode == 0)
        return;
    if (self->mode == 3)
        self->Call(0x2a0);
    self->mode = 0;
    self->Call(0x260);
}
