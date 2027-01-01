// CFlockingSwarmControllerComponent unit (unit 1158 of tools/tu_map.py): moves every active member of the swarm
// along the node graph. A member that has passed the node it heads for takes the next one: the members in the
// list of leaders go along the swarm's path and leave the list at its end, the others go round their group or
// change to another. Then the member's heading, distance and free width to the sides are refreshed.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/math/UnkZeroVector3.h"
#include "base/math/Vector3.h"
#include "game/CFlockingSwarmControllerComponent.h"
#include "game/CSwarmControllerComponent.h"
#include "game/UnkTU1161.h"
#include "game/UnkVec3Result.h"
#include "types.h"

using base::global::CRntVector;
using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;

// A node of the swarm's node graph: its group and its index within it.
struct UnkNodeKey_l73d9c0 {
    u32 group;
    u32 index;

    bool operator==(const UnkNodeKey_l73d9c0& other) const { return index == other.index && group == other.group; }
};

struct UnkNode_l73d9c0 {
    void** vtable;
    u8 pad_0x8[0xc];
    f32 width;  // 0x14

    const Vector3* Pos() { return reinterpret_cast<const Vector3* (*)(UnkNode_l73d9c0*)>(vtable[0x18 / 8])(this); }
};

struct UnkMember_l73d9c0 {
    u8 pad_0x0[0x20];
    u32 index;    // 0x20
    bool active;  // 0x24
    u8 pad_0x25[0x1f];
    f32 free_width;                // 0x44
    UnkNodeKey_l73d9c0 node;       // 0x48
    UnkNodeKey_l73d9c0 next_node;  // 0x50
    u8 pad_0x58[0x4];
    f32 lateral;     // 0x5c
    f32 node_width;  // 0x60
    f32 distance;    // 0x64
    bool field_0x68;
    bool changing_group;  // 0x69
    u8 pad_0x6a[0x1e];
    Vector3 heading;  // 0x88
    CVector3D side;   // 0x94
    u8 pad_0xa0[0xa8];
};
static_assert(sizeof(UnkMember_l73d9c0) == 0x148, "UnkMember_l73d9c0 layout");

struct UnkSwarm_l73d9c0 {
    u8 pad_0x0[0x50];
    UnkMember_l73d9c0* members;  // 0x50
    u8 pad_0x58[0xb8];
    s32 count;  // 0x110

    // Finds member `index`; false when there is none.
    bool Get(s64 index, UnkMember_l73d9c0*& member) {
        if (index >= count)
            return false;
        if (!members)
            return false;
        member = &members[index];
        return true;
    }
};

struct UnkSwarmHolder_l73d9c0 {
    u8 pad_0x0[0x10];
    UnkSwarm_l73d9c0* swarm;  // 0x10
};

struct UnkNodeGroup_l73d9c0 {
    void** vtable;
    u32 Count() { return reinterpret_cast<u32 (*)(UnkNodeGroup_l73d9c0*)>(vtable[0x28 / 8])(this); }
};

struct UnkGroupSource_l73d9c0 {
    void** vtable;
    u32 Group() { return reinterpret_cast<u32 (*)(UnkGroupSource_l73d9c0*)>(vtable[0x28 / 8])(this); }
    UnkNodeGroup_l73d9c0* GetGroup(u32 group) {
        return reinterpret_cast<UnkNodeGroup_l73d9c0* (*)(UnkGroupSource_l73d9c0*, u32)>(vtable[0x30 / 8])(this, group);
    }
};

struct UnkTunables_l73d9c0 {
    u8 pad_0x0[0xe8];
    f32 leader_delay;  // 0xe8
};

using UnkLeaders_l73d9c0 = CRntVector<UnkMember_l73d9c0*>;

struct UnkFlocking_l73d9c0 {
    void** vtable;
    u8 pad_0x8[0x78];
    UnkGroupSource_l73d9c0* group_source;  // 0x80
    u8 pad_0x88[0x60];
    UnkSwarmHolder_l73d9c0* holder;  // 0xe8
    u8 pad_0xf0[0x1b8];
    f32 leader_timer;  // 0x2a8
    u8 pad_0x2ac[0x2c];
    u32 path_count;  // 0x2d8
    u8 pad_0x2dc[0x4c];
    UnkTunables_l73d9c0* tunables;  // 0x328
    u8 pad_0x330[0x8];
    u32 flags;  // 0x338
    u8 pad_0x33c[0x64];
    u32 loop_group;  // 0x3a0
    u32 loop_exit;   // 0x3a4
    u8 pad_0x3a8[0x4];
    UnkNodeKey_l73d9c0 path_end;  // 0x3ac
    u8 pad_0x3b4[0x4];
    UnkLeaders_l73d9c0 leaders;  // 0x3b8

    UnkSwarm_l73d9c0* Swarm() { return holder ? holder->swarm : nullptr; }
    UnkNode_l73d9c0* Node(UnkNodeKey_l73d9c0* key) {
        return reinterpret_cast<UnkNode_l73d9c0*>(fn_7100749e44(reinterpret_cast<UnkFlockingSwarm_l73f888*>(this),
                                                                reinterpret_cast<UnkSwarmNodeKey_l73f888*>(key)));
    }
    // Slot 53.
    UnkNodeGroup_l73d9c0* GetGroup(u32 group) {
        return reinterpret_cast<UnkNodeGroup_l73d9c0* (*)(UnkFlocking_l73d9c0*, u32)>(vtable[0x1a8 / 8])(this, group);
    }
    // Slot 89: a member turns sharply.
    void OnSharpTurn(UnkMember_l73d9c0* member) {
        reinterpret_cast<void (*)(UnkFlocking_l73d9c0*, UnkMember_l73d9c0*)>(vtable[0x2c8 / 8])(this, member);
    }
};
static_assert(__builtin_offsetof(UnkFlocking_l73d9c0, path_count) == 0x2d8, "UnkFlocking_l73d9c0 layout");
static_assert(__builtin_offsetof(UnkFlocking_l73d9c0, leaders) == 0x3b8, "UnkFlocking_l73d9c0 layout");

struct UnkSwarmController_A5_b68;
struct UnkSwarmMember_l73f888;
struct UnkSwarmController_l74e028;
struct UnkSwarmKey_l74e028;
struct UnkSwarmSlot_l74e028;
bool fn_710074e028(UnkSwarmController_l74e028* self, const UnkSwarmKey_l74e028& key, UnkSwarmSlot_l74e028* out);
struct UnkFlockingSwarm_l73cd88;
void fn_710073cd88(UnkFlockingSwarm_l73cd88* self);
UnkMember_l73d9c0** fn_710073ec80(UnkLeaders_l73d9c0* list, u32 index);

// Whether v is in [-0.001, 0.001].
inline bool IsNearZero_710073d9c0(f32 v) {
    return v - 0.001f <= 0.0f && v + 0.001f >= 0.0f;
}

template <class A, class B>
inline f32 Distance1_710073d9c0(const A& a, const B& b) {
    return fabsf(a.x - b.x) + fabsf(a.y - b.y) + fabsf(a.z - b.z);
}

inline bool IsNear_710073d9c0(const CVector3D& a, const CVector3D& b) {
    return fabsf(a.x - b.x) < 0.01f && fabsf(a.y - b.y) < 0.01f && fabsf(a.z - b.z) < 0.01f;
}

template <class A, class B>
inline f32 Dot_710073d9c0(const A& a, const B& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

template <class T>
inline f32 Length_710073d9c0(const T& v) {
    return sqrtf(v.x * v.x + v.y * v.y + v.z * v.z);
}

template <class A, class B>
inline f32 AngleBetween_710073d9c0(const A& a, const B& b) {
    f32 cos_angle = Dot_710073d9c0(a, b) / (Length_710073d9c0(a) * Length_710073d9c0(b));
    if (cos_angle >= 1.0f)
        return 0.0f;
    if (cos_angle <= -1.0f)
        return 3.14159265f;
    return acosf(cos_angle);
}

inline f32 Lerp_710073d9c0(f32 a, f32 b, f32 t) {
    if (t >= 1.0f)
        return b;
    if (t < 0.0f)
        return a;
    return a * (1.0f - t) + b * t;
}

// Moves a member along its way; `advance` takes the key on to the node after it, and tells whether there is one.
template <class Advance>
static inline void Move_710073d9c0(UnkFlocking_l73d9c0* self, UnkMember_l73d9c0* member, Advance advance) {
    f32 distance;
    UnkVec3Result pos = fn_7100745e24(reinterpret_cast<UnkParent_71007455dc*>(member));
    UnkNodeKey_l73d9c0 next = member->next_node;
    UnkNode_l73d9c0* node = self->Node(&next);
    if (!node)
        return;
    Vector3 goal = *node->Pos();
    const CVector3D side = member->side;
    Vector3 before(side.y, -side.x, 0.0f);
    const f32 gx = goal.x;
    const f32 gy = goal.y;
    Vector3 heading(gx - pos.x, gy - pos.y, goal.z - pos.z);
    distance = Length_710073d9c0(heading);
    bool reached;
    if (IsNearZero_710073d9c0(distance)) {
        reached = true;
    } else {
        heading.x /= distance;
        heading.y /= distance;
        heading.z /= distance;
        reached = Dot_710073d9c0(before, heading) < 0.0f;
    }
    if (reached) {
        // Takes the first node after it that is not at the same place.
        UnkNodeKey_l73d9c0 current = member->next_node;
        bool found;
        bool same;
        do {
            found = advance(next);
            UnkNode_l73d9c0* a = self->Node(&current);
            UnkNode_l73d9c0* b = self->Node(&next);
            if (!a || !b) {
                found = false;
                break;
            }
            same = current == next;
            if (!same) {
                CVector2D pa;
                fn_710007b430(&pa, reinterpret_cast<const CVector3D*>(a->Pos()));
                CVector2D pb;
                fn_710007b430(&pb, reinterpret_cast<const CVector3D*>(b->Pos()));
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
            const Vector3& place = *node->Pos();
            Vector3 leg(place.x - goal.x, place.y - goal.y, place.z - goal.z);
            if (IsNearZero_710073d9c0(fabsf(leg.x) + fabsf(leg.y))) {
                distance = 0.0f;
                heading = member->heading;
            } else {
                const f32 inv = 1.0f / (Length_710073d9c0(leg) + 0.0001f);
                goal = *node->Pos();
                Vector3 way;
                if (IsNearZero_710073d9c0(Distance1_710073d9c0(goal, pos))) {
                    const Vector3& left = *self->Node(&current)->Pos();
                    way = Vector3(goal.x - left.x, goal.y - left.y, goal.z - left.z);
                } else {
                    way = Vector3(goal.x - pos.x, goal.y - pos.y, goal.z - pos.z);
                }
                leg.x *= inv;
                leg.y *= inv;
                leg.z *= inv;
                distance = Length_710073d9c0(way);
                member->node_width = node->width;
                if (AngleBetween_710073d9c0(leg, before) > 1.9634955f)
                    self->OnSharpTurn(member);
                heading = Vector3(way.x / distance, way.y / distance, way.z / distance);
                member->side = CVector3D{-leg.y, leg.x, 0.0f};
            }
        }
    }
    member->distance = distance;
    member->heading = heading;

    UnkNodeKey_l73d9c0 key = member->node;
    if (UnkNode_l73d9c0* from = self->Node(&key)) {
        const Vector3 start = *from->Pos();
        CVector3D leg = {goal.x - start.x, goal.y - start.y, goal.z - start.z};
        f32 lateral = member->lateral;
        if (!IsNearZero_710073d9c0(leg.x + leg.y)) {
            lateral = fabsf(distance * sinf(AngleBetween_710073d9c0(heading, leg)));
            member->lateral = lateral;
        }
        f32 width;
        if (IsNear_710073d9c0(leg, g_unk_710164779c)) {
            width = from->width;
        } else {
            const f32 t = 1.0f - distance / Length_710073d9c0(leg);
            width = Lerp_710073d9c0(from->width, node->width, t);
        }
        width -= lateral;
        member->free_width = !(width < 10.0f) ? width : 10.0f;
    }
}

// The step from a node of a ring to its neighbour.
inline s32 RingStep_710073d9c0(UnkNodeKey_l73d9c0 from, const UnkNodeKey_l73d9c0& to) {
    const u32 a = from.index;
    const u32 b = to.index;
    if (b != 1 && a == 0)
        return -1;
    if (a != 1 && b == 0)
        return 1;
    return b - a;
}

// The member's place in the list, or the list's end.
inline u64 IndexOf_710073d9c0(const UnkLeaders_l73d9c0& list, const UnkMember_l73d9c0* member) {
    u64 i = 0;
    while (i < list.count && list.data[i] != member)
        ++i;
    return i;
}

// Takes the member at `place` out of the list.
inline void Erase_710073d9c0(UnkLeaders_l73d9c0& list, UnkMember_l73d9c0** place) {
    const u32 index = place - list.data;
    if (list.count > index) {
        __builtin_memcpy(place, place + 1, (u64)(list.count - 1 - index) * sizeof(place[0]));
        --list.count;
    }
}

// Moves a leader along the swarm's path. Returns whether it left the list of leaders at the path's end.
static inline void MoveLeader_710073d9c0(UnkFlocking_l73d9c0* self, UnkMember_l73d9c0* member, bool& left) {
    Move_710073d9c0(self, member, [&](UnkNodeKey_l73d9c0& next) {
        bool moved = false;
        const u64 place = IndexOf_710073d9c0(self->leaders, member);
        if (place != self->leaders.count) {
            const UnkNodeKey_l73d9c0 to = member->next_node;
            if (to.group == self->loop_group) {
                const s32 step = RingStep_710073d9c0(member->node, to);
                u32 exit = self->loop_exit;
                const u32 last = self->group_source->GetGroup(to.group)->Count() - 1;
                if (step != -1)
                    exit = exit == 0 ? last : exit - 1;
                if (exit == to.index) {
                    next.group = self->group_source->Group();
                    next.index = 0;
                } else if (step == -1 && next.index == 0) {
                    next.index = last;
                } else if (step == 1 && next.index == last) {
                    next.index = 0;
                } else {
                    next.index += step;
                }
            } else if (to.index == self->path_count - 1) {
                next.group = self->path_end.group;
                next.index = self->path_end.index;
                Erase_710073d9c0(self->leaders, self->leaders.data + place);
                left = true;
            } else {
                ++next.index;
            }
            moved = true;
        }
        return moved;
    });
}

// Moves a member that leads nobody: round its group, or on to another.
static inline void MoveOther_710073d9c0(UnkFlocking_l73d9c0* self, UnkMember_l73d9c0* member) {
    Move_710073d9c0(self, member, [&](UnkNodeKey_l73d9c0& next) {
        if (!member->changing_group &&
            fn_710074e028(reinterpret_cast<UnkSwarmController_l74e028*>(self),
                          reinterpret_cast<const UnkSwarmKey_l74e028&>(next),
                          reinterpret_cast<UnkSwarmSlot_l74e028*>(&next)))
            return true;
        UnkNodeGroup_l73d9c0* group = self->GetGroup(next.group);
        const u32 count = group->Count();
        if (!group || count == 1)
            return false;
        const u32 index = next.index;
        next.index = index < group->Count() - 1 ? next.index + 1 : 0;
        return true;
    });
}

// CLEANUP(steering): barrier: after the rank step, keeps the two stores of the heading in a leader's move a pair.
void fn_710073d9c0(UnkFlocking_l73d9c0* self, f32 dt) {
    self->leader_timer -= dt;
    if (self->leader_timer < 0.0f && self->leaders.count == 0)
        fn_710073cd88(reinterpret_cast<UnkFlockingSwarm_l73cd88*>(self));
    u32 leader = -1;
    if (self->leaders.count != 0) {
        leader = self->leaders.data[0]->index;
        self->leader_timer = self->tunables->leader_delay;
    }

    u32 rank = 0;
    for (s32 i = 0; i < self->holder->swarm->count; ++i) {
        UnkMember_l73d9c0* member;
        if (!self->Swarm()->Get(i, member) || !member->active)
            continue;
        self->flags |= 1;
        if (i == leader) {
            bool left = false;
            MoveLeader_710073d9c0(self, member, left);
            rank += !left;
            // barrier: the two stores of the heading in a leader's move stay a pair
            __asm__ volatile("");
            leader = self->leaders.count > rank ? (*fn_710073ec80(&self->leaders, rank))->index : -1;
        } else {
            MoveOther_710073d9c0(self, member);
        }
    }
}
