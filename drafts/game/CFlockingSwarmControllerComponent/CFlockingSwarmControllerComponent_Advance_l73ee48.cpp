// CFlockingSwarmControllerComponent unit (tools/tu_map.py unit 1158): moves every active member along its way. One
// that has passed its next node takes the node after it and turns to face it; then each gets the distance to its
// next node, how far it is to the side of its way and the room it has there. Names and layouts are placeholders.
#include <math.h>

#include "base/math/CVector.h"
#include "base/math/UnkZeroVector3.h"
#include "base/math/Vector3.h"
#include "game/CFlockingSwarmControllerComponent.h"
#include "game/CSwarmControllerComponent.h"
#include "game/UnkTU1161.h"
#include "game/UnkVec3Result.h"
#include "game/UnkVec3fOps.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;

struct UnkSwarmController_A5_b68;
struct UnkSwarmMember_l73f888;

void fn_7100748370(UnkSwarmController_A5_b68* self, void* member, u32 index);
void fn_710073912c(UnkFlockingSwarm_l73f888* self, UnkSwarmMember_l73f888* member, s32 group);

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

static inline bool IsNearZero_710073ee48(f32 v) {
    return v - 0.001f <= 0.0f && v + 0.001f >= 0.0f;
}

// The angle of a cosine, clamped to [0, pi].
static inline f32 SafeAcos_710073ee48(f32 c) {
    if (c >= 1.0f)
        return 0.0f;
    if (c <= -1.0f)
        return 3.14159265f;
    return acosf(c);
}

static inline f32 AngleBetween_710073ee48(const Vector3& a, const Vector3& b) {
    return SafeAcos_710073ee48(Dot(a, b) / (Length(a) * Length(b)));
}

static inline Vector3 Divided_710073ee48(const Vector3& v, f32 s) {
    return Vector3(v.x / s, v.y / s, v.z / s);
}

static inline f32 Lerp_710073ee48(const f32& from, const f32& to, f32 t) {
    const f32 end = to;
    if (t >= 1.0f)
        return end;
    const f32 start = from;
    if (t < 0.0f)
        return start;
    const f32 rest = 1.0f - t;
    return end * t + rest * start;
}

void fn_710073ee48(UnkFlockingSwarm_l73ee48* self) {
    bool found;
    u8 in_graph = 1;
    s32 count = self->holder->swarm->count;
    for (s32 i = 0; i < count; ++i) {
        UnkSwarmMember_l73ee48* member = &self->holder->swarm->members[i];
        if (!member->active)
            continue;
        self->rules |= 1;
        UnkVec3Result at = fn_7100745e24(reinterpret_cast<UnkParent_71007455dc*>(member));
        const Vector3& pos = reinterpret_cast<const Vector3&>(at);
        UnkSwarmNodeKey_l73ee48 next = member->next_node;
        UnkSwarmNode_l73ee48* node = self->Node(&next);
        if (!node)
            continue;
        Vector3 goal = node->Pos();
        const CVector3D side = member->side;
        Vector3 forward(side.y, -side.x, 0.0f);
        Vector3 heading = goal - pos;
        f32 distance = Length(heading);
        bool passed = true;
        if (!(distance + 0.001f >= 0.0f && distance - 0.001f <= 0.0f)) {
            heading = Divided_710073ee48(heading, distance);
            passed = Dot(forward, heading) < 0.0f;
        }
        UnkSwarmNodeKey_l73ee48 current;
        if (passed) {
            // Takes the first node after it that is not at the same place.
            current = member->next_node;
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
                if (member->node.group != current.group) {
                    fn_7100748370(reinterpret_cast<UnkSwarmController_A5_b68*>(self), member, member->node.group);
                    fn_710073912c(reinterpret_cast<UnkFlockingSwarm_l73f888*>(self),
                                  reinterpret_cast<UnkSwarmMember_l73f888*>(member), current.group);
                }
                member->node = current;
                member->next_node = next;
                member->changing_group = member->next_node.group != member->node.group;
                node = self->Node(&next);
                Vector3 way = node->Pos() - goal;
                f32 moved = fabsf(way.x) + fabsf(way.y);
                if (moved + 0.001f >= 0.0f && moved - 0.001f <= 0.0f) {
                    heading = member->heading;
                    distance = 0.0f;
                } else {
                    way = Normalized(way);
                    goal = node->Pos();
                    heading = goal - pos;
                    f32 off = fabsf(goal.x - pos.x) + fabsf(goal.y - pos.y) + fabsf(goal.z - pos.z);
                    if (off + 0.001f >= 0.0f && off - 0.001f <= 0.0f)
                        heading = goal - self->Node(&current)->Pos();
                    distance = Length(heading);
                    member->half_width = node->room;
                    if (AngleBetween_710073ee48(way, forward) > 1.9634955f)
                        self->OnSharpTurn(member);
                    heading = Divided_710073ee48(heading, distance);
                    member->side = CVector3D{-way.y, way.x, 0.0f};
                }
            }
        }
        member->distance = distance;
        member->heading = heading;

        current = member->node;
        UnkSwarmNode_l73ee48* from = self->Node(&current);
        if (!from)
            continue;
        Vector3 way = goal - from->Pos();
        f32 lateral = member->lateral;
        if (!IsNearZero_710073ee48(way.x + way.y)) {
            lateral = fabsf(distance * sinf(AngleBetween_710073ee48(heading, way)));
            member->lateral = lateral;
        }
        f32 room;
        if (fabsf(way.x - g_unk_710164779c.x) < 0.01f && fabsf(way.y - g_unk_710164779c.y) < 0.01f &&
            fabsf(way.z - g_unk_710164779c.z) < 0.01f)
            room = from->room;
        else
            room = Lerp_710073ee48(from->room, node->room, 1.0f - distance / Length(way));
        f32 size = room - lateral;
        member->size = size < 10.0f ? 10.0f : size;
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
