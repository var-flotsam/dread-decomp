// CFlockingSwarmControllerComponent unit (unit 1158 of tools/tu_map.py): moves every active member of the swarm
// along the node graph. A member that has passed the node it heads for takes the next one: the members in the
// list of leaders go along the swarm's path and leave the list at its end, the others go round their group or
// change to another. Then the member's heading, distance and free width to the sides are refreshed.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/IsNear.h"
#include "base/math/UnkZeroVector3.h"
#include "base/math/Vector3.h"
#include "game/CSwarmControllerComponent.h"
#include "game/UnkTU1161.h"
#include "game/UnkVec3Result.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;

// A node of the swarm's node graph: its group and its index within it.
struct UnkNodeKey_l73d9c0 {
    s32 group;
    s32 index;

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
    u64 node;                  // 0x48, a node key kept packed
    u64 next_node;             // 0x50, the same
    u8 pad_0x58[0x4];
    f32 lateral;     // 0x5c
    f32 node_width;  // 0x60
    f32 distance;    // 0x64
    bool field_0x68;
    bool changing_group;  // 0x69
    u8 pad_0x6a[0x1e];
    CVector3D heading;  // 0x88
    CVector3D side;     // 0x94
    u8 pad_0xa0[0xa8];

    UnkNodeKey_l73d9c0& Node() { return reinterpret_cast<UnkNodeKey_l73d9c0&>(node); }
    UnkNodeKey_l73d9c0& NextNode() { return reinterpret_cast<UnkNodeKey_l73d9c0&>(next_node); }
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
    s32 Count() { return reinterpret_cast<s32 (*)(UnkNodeGroup_l73d9c0*)>(vtable[0x28 / 8])(this); }
};

struct UnkGroupSource_l73d9c0 {
    void** vtable;
    s32 Group() { return reinterpret_cast<s32 (*)(UnkGroupSource_l73d9c0*)>(vtable[0x28 / 8])(this); }
    UnkNodeGroup_l73d9c0* GetGroup(s32 group) {
        return reinterpret_cast<UnkNodeGroup_l73d9c0* (*)(UnkGroupSource_l73d9c0*, s32)>(vtable[0x30 / 8])(this, group);
    }
};

struct UnkTunables_l73d9c0 {
    u8 pad_0x0[0xe8];
    f32 leader_delay;  // 0xe8
};

struct UnkLeaders_l73d9c0 {
    UnkMember_l73d9c0** data;
    u32 count;
    u32 capacity;
    u32 step;
    bool grow_on_access;
    u32 flags;
    base::IAllocator* allocator;

    // The member's place in the list, or the count.
    u64 IndexOf(const UnkMember_l73d9c0* member) const {
        u64 i = 0;
        while (i < count && data[i] != member)
            ++i;
        return i;
    }
    void Erase(UnkMember_l73d9c0** place) {
        u32 index = place - data;
        if (count > index) {
            __builtin_memcpy(place, place + 1, (u64)(count - 1 - index) * sizeof(data[0]));
            --count;
        }
    }
};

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
    s32 loop_group;  // 0x3a0
    s32 loop_exit;   // 0x3a4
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
    UnkNodeGroup_l73d9c0* GetGroup(s32 group) {
        return reinterpret_cast<UnkNodeGroup_l73d9c0* (*)(UnkFlocking_l73d9c0*, s32)>(vtable[0x1a8 / 8])(this, group);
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
void fn_7100748370(UnkSwarmController_A5_b68* self, void* member, u32 index);
void fn_710073912c(UnkFlockingSwarm_l73f888* self, UnkSwarmMember_l73f888* member, s32 group);
bool fn_710074e028(UnkSwarmController_l74e028* self, const UnkSwarmKey_l74e028& key, UnkSwarmSlot_l74e028* out);
void fn_710073cd88(UnkFlocking_l73d9c0* self);  // picks a new leader
UnkMember_l73d9c0** fn_710073ec80(UnkLeaders_l73d9c0* list, u32 index);

struct UnkPlanar_l73d9c0 : CVector2D {
    explicit UnkPlanar_l73d9c0(const Vector3* v) { fn_710007b430(this, reinterpret_cast<const CVector3D*>(v)); }
};

template <class A, class B>
inline CVector3D Offset(const A& from, const B& to) {
    return CVector3D{to.x - from.x, to.y - from.y, to.z - from.z};
}

inline CVector3D Divided(const CVector3D& v, f32 s) { return CVector3D{v.x / s, v.y / s, v.z / s}; }

// The way the member's segment goes: its side direction, turned back.
inline CVector3D Forward(const UnkMember_l73d9c0* member) {
    CVector3D forward;
    forward.y = -member->side.x;
    forward.x = member->side.y;
    forward.z = 0.0f;
    return forward;
}

inline f32 AngleBetween(const CVector3D& a, const CVector3D& b) {
    f32 cosine = Dot(a, b) / (Length(a) * Length(b));
    if (cosine >= 1.0f)
        return 0.0f;
    if (cosine <= -1.0f)
        return 3.1415927f;
    return acosf(cosine);
}

inline bool IsNear(const CVector3D& a, const CVector3D& b, f32 margin) {
    return fabsf(a.x - b.x) < margin && fabsf(a.y - b.y) < margin && fabsf(a.z - b.z) < margin;
}

inline f32 LerpClamped(const f32& from, const f32& to, f32 t) {
    if (t >= 1.0f)
        return to;
    if (t < 0.0f)
        return from;
    return to * t + from * (1.0f - t);
}

// The step from a node of a ring to its neighbour.
inline s32 RingStep(s32 from, s32 to) {
    if (to != 1 && from == 0)
        return -1;
    if (from != 1 && to == 0)
        return 1;
    return to - from;
}

// Whether two nodes are the same one or stand at the same place.
inline bool IsSamePlace(const CVector2D& a, const CVector2D& b) {
    return fabsf(a.x - b.x) + fabsf(a.y - b.y) < 0.001f;
}

// Puts the member between two nodes, changing its group when the first is in another.
inline void SetNodes(UnkFlocking_l73d9c0* self, UnkMember_l73d9c0* member, const UnkNodeKey_l73d9c0& node,
                     const UnkNodeKey_l73d9c0& next) {
    if (node.group != member->Node().group) {
        fn_7100748370(reinterpret_cast<UnkSwarmController_A5_b68*>(self), member, member->Node().group);
        fn_710073912c(reinterpret_cast<UnkFlockingSwarm_l73f888*>(self),
                      reinterpret_cast<UnkSwarmMember_l73f888*>(member), node.group);
    }
    member->Node() = node;
    member->NextNode() = next;
    member->changing_group = member->NextNode().group != member->Node().group;
}

// The width free at the member's place: between the two nodes' widths, by how far it still has to go.
inline f32 WidthAt(const UnkNode_l73d9c0* from, const UnkNode_l73d9c0* to, const CVector3D& segment, f32 distance) {
    if (IsNear(segment, g_unk_710164779c, 0.01f))
        return from->width;
    return LerpClamped(from->width, to->width, 1.0f - distance / Length(segment));
}

void fn_710073d9c0(UnkFlocking_l73d9c0* self, f32 dt) {
    self->leader_timer -= dt;
    if (self->leader_timer < 0.0f && self->leaders.count == 0)
        fn_710073cd88(self);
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
            UnkVec3Result pos = fn_7100745e24(reinterpret_cast<UnkParent_71007455dc*>(member));
            UnkNodeKey_l73d9c0 next = member->next_node;
            if (UnkNode_l73d9c0* node = self->Node(&next)) {
                Vector3 target = *node->Pos();
                CVector3D forward = Forward(member);
                CVector3D heading = Offset(pos, target);
                f32 distance = Length(heading);
                bool passed = true;
                if (!IsNear(distance, 0.0f)) {
                    heading = Divided(heading, distance);
                    passed = Dot(forward, heading) < 0.0f;
                }
                UnkNodeKey_l73d9c0 current;
                if (passed) {
                    current = member->next_node;
                    bool moved;
                    for (;;) {
                        moved = false;
                        u64 place = self->leaders.IndexOf(member);
                        if (place != self->leaders.count) {
                            s32 to_group = member->next_node.group;
                            s32 to = member->next_node.index;
                            if (to_group == self->loop_group) {
                                s32 step = RingStep(member->node.index, to);
                                s32 exit = self->loop_exit;
                                s32 last = self->group_source->GetGroup(to_group)->Count() - 1;
                                if (step != -1)
                                    exit = exit == 0 ? last : exit - 1;
                                if (exit == to) {
                                    next.group = self->group_source->Group();
                                    next.index = 0;
                                } else if (step == -1 && next.index == 0) {
                                    next.index = last;
                                } else if (step == 1 && next.index == last) {
                                    next.index = 0;
                                } else {
                                    next.index += step;
                                }
                            } else if (to == self->path_count - 1) {
                                next.group = self->path_end.group;
                                next.index = self->path_end.index;
                                self->leaders.Erase(place);
                                left = true;
                            } else {
                                next.index += 1;
                            }
                            moved = true;
                        }
                        UnkNode_l73d9c0* a = self->Node(&current);
                        UnkNode_l73d9c0* b = self->Node(&next);
                        if (!a || !b) {
                            moved = false;
                            break;
                        }
                        bool same = true;
                        if (!(current == next)) {
                            UnkPlanar_l73d9c0 a_pos(a->Pos());
                            UnkPlanar_l73d9c0 b_pos(b->Pos());
                            same = IsSamePlace(a_pos, b_pos);
                        }
                        if (!(moved & same))
                            break;
                    }

                    if (moved) {
                        SetNodes(self, member, current, next);
                        node = self->Node(&next);
                        const Vector3* ahead = node->Pos();
                        if (IsNear(fabsf(ahead->x - target.x) + fabsf(ahead->y - target.y), 0.0f)) {
                            heading = member->heading;
                            distance = 0.0f;
                        } else {
                            CVector3D segment = Offset(target, *ahead);
                            f32 scale = InvLengthEps(segment);
                            target = *node->Pos();
                            heading = Offset(pos, target);
                            if (IsNear(fabsf(target.x - pos.x) + fabsf(target.y - pos.y) + fabsf(target.z - pos.z), 0.0f))
                                heading = Offset(*self->Node(&current)->Pos(), target);
                            distance = Length(heading);
                            segment = segment * scale;
                            member->node_width = node->width;
                            if (AngleBetween(segment, forward) > 1.9634955f)
                                self->OnSharpTurn(member);
                            heading = Divided(heading, distance);
                            member->side = CVector3D{-segment.y, segment.x, 0.0f};
                        }
                    }
                }

                member->heading = heading;
                member->distance = distance;
                current = member->node;
                if (UnkNode_l73d9c0* from = self->Node(&current)) {
                    CVector3D segment = Offset(*from->Pos(), target);
                    f32 lateral = member->lateral;
                    if (!IsNear(segment.x + segment.y, 0.0f)) {
                        lateral = fabsf(distance * sinf(AngleBetween(heading, segment)));
                        member->lateral = lateral;
                    }
                    f32 width = WidthAt(from, node, segment, distance) - lateral;
                    member->free_width = !(width < 10.0f) ? width : 10.0f;
                }
            }
            if (!left)
                ++rank;
            leader = rank < self->leaders.count ? (*fn_710073ec80(&self->leaders, rank))->index : -1;
        } else {
            UnkVec3Result pos = fn_7100745e24(reinterpret_cast<UnkParent_71007455dc*>(member));
            UnkNodeKey_l73d9c0 next = member->next_node;
            UnkNode_l73d9c0* node = self->Node(&next);
            if (!node)
                continue;
            Vector3 target = *node->Pos();
            CVector3D forward = Forward(member);
            CVector3D heading = Offset(pos, target);
            f32 distance = Length(heading);
            bool passed = true;
            if (!IsNear(distance, 0.0f)) {
                heading = Divided(heading, distance);
                passed = Dot(forward, heading) < 0.0f;
            }
            UnkNodeKey_l73d9c0 current;
            if (passed) {
                current = member->next_node;
                bool moved;
                for (;;) {
                    if (!member->changing_group &&
                        fn_710074e028(reinterpret_cast<UnkSwarmController_l74e028*>(self),
                                      reinterpret_cast<const UnkSwarmKey_l74e028&>(next),
                                      reinterpret_cast<UnkSwarmSlot_l74e028*>(&next))) {
                        moved = true;
                    } else {
                        UnkNodeGroup_l73d9c0* group = self->GetGroup(next.group);
                        s32 count = group->Count();
                        if (group && count != 1) {
                            u32 index = next.index;
                            next.index = index < u32(group->Count() - 1) ? next.index + 1 : 0;
                            moved = true;
                        } else {
                            moved = false;
                        }
                    }
                    UnkNode_l73d9c0* a = self->Node(&current);
                    UnkNode_l73d9c0* b = self->Node(&next);
                    if (!a || !b) {
                        moved = false;
                        break;
                    }
                    bool same = true;
                    if (!(current == next)) {
                        UnkPlanar_l73d9c0 a_pos(a->Pos());
                        UnkPlanar_l73d9c0 b_pos(b->Pos());
                        same = IsSamePlace(a_pos, b_pos);
                    }
                    if (!(moved & same))
                        break;
                }

                if (moved) {
                    SetNodes(self, member, current, next);
                    node = self->Node(&next);
                    const Vector3* ahead = node->Pos();
                    if (IsNear(fabsf(ahead->x - target.x) + fabsf(ahead->y - target.y), 0.0f)) {
                        heading = member->heading;
                        distance = 0.0f;
                    } else {
                        CVector3D segment = Offset(target, *ahead);
                        f32 scale = InvLengthEps(segment);
                        target = *node->Pos();
                        heading = Offset(pos, target);
                        if (IsNear(fabsf(target.x - pos.x) + fabsf(target.y - pos.y) + fabsf(target.z - pos.z), 0.0f))
                            heading = Offset(*self->Node(&current)->Pos(), target);
                        distance = Length(heading);
                        segment = segment * scale;
                        member->node_width = node->width;
                        if (AngleBetween(segment, forward) > 1.9634955f)
                            self->OnSharpTurn(member);
                        heading = Divided(heading, distance);
                        member->side = CVector3D{-segment.y, segment.x, 0.0f};
                    }
                }
            }

            member->distance = distance;
            member->heading = heading;
            current = member->node;
            UnkNode_l73d9c0* from = self->Node(&current);
            if (!from)
                continue;
            CVector3D segment = Offset(*from->Pos(), target);
            f32 lateral = member->lateral;
            if (!IsNear(segment.x + segment.y, 0.0f)) {
                lateral = fabsf(distance * sinf(AngleBetween(heading, segment)));
                member->lateral = lateral;
            }
            f32 width = WidthAt(from, node, segment, distance) - lateral;
            member->free_width = !(width < 10.0f) ? width : 10.0f;
        }
    }
}
