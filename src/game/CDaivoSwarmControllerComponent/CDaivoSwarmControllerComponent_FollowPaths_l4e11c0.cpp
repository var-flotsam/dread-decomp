// CDaivoSwarmControllerComponent's unit (tools/tu_map.py unit 768): while the swarm moves (+0x588), each active group
// goes along its path: one that has passed its next node takes the node after it and turns to face it. Once the swarm
// has stopped, the members of its groups are marked and the controller's next state is chosen.
#include <math.h>

#include "base/math/CVector.h"
#include "base/math/UnkZeroVector3.h"
#include "base/math/Vector3.h"
#include "game/CFlockingSwarmControllerComponent.h"
#include "game/CSwarmControllerComponent.h"
#include "game/UnkTU1159.h"
#include "game/UnkTU1161.h"
#include "game/UnkVec3Result.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;

// A node of the swarm's node graph: its group and its index within it.
struct UnkSwarmNodeKey_l4e11c0 {
    u32 group;
    u32 index;

    bool operator==(const UnkSwarmNodeKey_l4e11c0& other) const {
        return index == other.index && group == other.group;
    }
};

struct UnkSwarmNode_l4e11c0 {
    void** vtable;
    u8 pad_0x8[0xc];
    f32 room;  // 0x14, how far from the way members may go there

    const Vector3& Pos() {
        return *reinterpret_cast<const Vector3* (*)(UnkSwarmNode_l4e11c0*)>(vtable[0x18 / 8])(this);
    }
};

// A list of a group's nodes, or of the groups.
struct UnkSwarmList_l4e11c0 {
    void** vtable;
    u32 Count() { return reinterpret_cast<u32 (*)(UnkSwarmList_l4e11c0*)>(vtable[0x28 / 8])(this); }
};

struct UnkSwarmUnit_l4e11c0 {
    u8 pad_0x0[0x25];
    u8 field_0x25;  // 0x25
};

struct UnkSwarmMember_l4e11c0 {
    u8 pad_0x0[0x24];
    bool active;  // 0x24
    u8 pad_0x25[0x1f];
    f32 size;                           // 0x44
    UnkSwarmNodeKey_l4e11c0 node;       // 0x48
    UnkSwarmNodeKey_l4e11c0 next_node;  // 0x50
    u8 pad_0x58[0x4];
    f32 lateral;     // 0x5c
    f32 half_width;  // 0x60
    f32 distance;    // 0x64: to the next node
    u8 pad_0x68;
    bool changing_group;  // 0x69
    u8 pad_0x6a[0x1e];
    Vector3 heading;  // 0x88
    CVector3D side;   // 0x94: across the way it follows
    u8 pad_0xa0[0x18];
    UnkSwarmUnit_l4e11c0** units;  // 0xb8
    u32 unit_count;                // 0xc0
    u8 pad_0xc4[0x84];

    UnkSwarmUnit_l4e11c0** begin() { return units; }
    UnkSwarmUnit_l4e11c0** end() { return units + unit_count; }
};
static_assert(sizeof(UnkSwarmMember_l4e11c0) == 0x148, "member size");

struct UnkSwarm_l4e11c0 {
    u8 pad_0x0[0x50];
    UnkSwarmMember_l4e11c0* members;  // 0x50
    u8 pad_0x58[0xb8];
    s32 count;  // 0x110

    // Whether there is a member `index`.
    bool Has(s32 index) const { return index < count && members; }
};

struct UnkSwarmHolder_l4e11c0 {
    u8 pad_0x0[0x10];
    UnkSwarm_l4e11c0* swarm;  // 0x10
};

struct UnkDaivoSwarm_l4e11c0 {
    void** vtable;
    u8 pad_0x8[0xe0];
    UnkSwarmHolder_l4e11c0* holder;  // 0xe8
    u8 pad_0xf0[0x248];
    u32 rules;  // 0x338
    u8 pad_0x33c[0x218];
    bool field_0x554;
    u8 pad_0x555[0x17];
    f32 field_0x56c;
    u8 pad_0x570[0x18];
    bool moving;  // 0x588

    UnkSwarm_l4e11c0* Swarm() { return holder ? holder->swarm : nullptr; }
    UnkSwarmMember_l4e11c0* Member(s32 index) {
        UnkSwarm_l4e11c0* swarm = Swarm();
        return swarm->Has(index) ? &swarm->members[index] : nullptr;
    }
    UnkSwarmNode_l4e11c0* Node(UnkSwarmNodeKey_l4e11c0* key) {
        return reinterpret_cast<UnkSwarmNode_l4e11c0*>(fn_7100749e44(
            reinterpret_cast<UnkFlockingSwarm_l73f888*>(this), reinterpret_cast<UnkSwarmNodeKey_l73f888*>(key)));
    }
    UnkSwarmList_l4e11c0* Group(u32 index) {
        return reinterpret_cast<UnkSwarmList_l4e11c0* (*)(UnkDaivoSwarm_l4e11c0*, u32)>(vtable[0x1a8 / 8])(this,
                                                                                                            index);
    }
    void Slot2e8(u8 state, bool arg) {
        reinterpret_cast<void (*)(UnkDaivoSwarm_l4e11c0*, u8, bool)>(vtable[0x2e8 / 8])(this, state, arg);
    }
    bool Slot300() { return reinterpret_cast<bool (*)(UnkDaivoSwarm_l4e11c0*)>(vtable[0x300 / 8])(this); }
    void OnSharpTurn(UnkSwarmMember_l4e11c0* member) {
        reinterpret_cast<void (*)(UnkDaivoSwarm_l4e11c0*, UnkSwarmMember_l4e11c0*)>(vtable[0x2c8 / 8])(this,
                                                                                                         member);
    }
};
static_assert(__builtin_offsetof(UnkDaivoSwarm_l4e11c0, moving) == 0x588, "layout");

void fn_710065034c(UnkDaivoSwarm_l4e11c0* self, f32 dt);
bool fn_71006502f4(UnkDaivoSwarm_l4e11c0* self, const UnkVec3Result* pos);

// Whether v is in [-0.001, 0.001].
inline bool IsNearZero_71004e11c0(f32 v) {
    return v - 0.001f <= 0.0f && v + 0.001f >= 0.0f;
}

template <class A, class B>
inline f32 Distance1_71004e11c0(const A& a, const B& b) {
    return fabsf(a.x - b.x) + fabsf(a.y - b.y) + fabsf(a.z - b.z);
}

inline bool IsNear_71004e11c0(const CVector3D& a, const CVector3D& b) {
    return fabsf(a.x - b.x) < 0.01f && fabsf(a.y - b.y) < 0.01f && fabsf(a.z - b.z) < 0.01f;
}

template <class A, class B>
inline f32 Dot_71004e11c0(const A& a, const B& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

template <class T>
inline f32 Length_71004e11c0(const T& v) {
    return sqrtf(v.x * v.x + v.y * v.y + v.z * v.z);
}

template <class A, class B>
inline f32 AngleBetween_71004e11c0(const A& a, const B& b) {
    f32 cos_angle = Dot_71004e11c0(a, b) / (Length_71004e11c0(a) * Length_71004e11c0(b));
    if (cos_angle >= 1.0f)
        return 0.0f;
    if (cos_angle <= -1.0f)
        return 3.14159265f;
    return acosf(cos_angle);
}

inline f32 Lerp_71004e11c0(f32 a, f32 b, f32 t) {
    if (t >= 1.0f)
        return b;
    if (t < 0.0f)
        return a;
    return a * (1.0f - t) + b * t;
}

// Past the first node of its group, the units fn_7100744e1c accepts are marked.
static inline void MarkUnits(UnkSwarmMember_l4e11c0* member, UnkSwarmNodeKey_l4e11c0 key) {
    if (key.index != 0) {
        for (u32 i = 0; i < member->unit_count; ++i) {
            UnkSwarmUnit_l4e11c0* unit = member->units[i];
            if (fn_7100744e1c(reinterpret_cast<UnkUnit2560Element*>(unit)))
                unit->field_0x25 = 1;
        }
    }
}

static inline void Stop_l4e11c0(UnkDaivoSwarm_l4e11c0* self) {
    const s32 members = self->holder->swarm->count;
    for (s32 i = 0; i < members; ++i) {
        UnkSwarmMember_l4e11c0* member = self->Member(i);
        if (!member || !member->active)
            continue;
        for (UnkSwarmUnit_l4e11c0* unit : *member)
            unit->field_0x25 = 1;
    }
    if (self->field_0x554) {
        fn_710073f7bc(reinterpret_cast<UnkRedenkiSwarmController*>(self), 2);
        self->Slot2e8(4, false);
        return;
    }
    if (self->field_0x56c > 0.1f && self->Slot300()) {
        fn_710073f7bc(reinterpret_cast<UnkRedenkiSwarmController*>(self), 2);
        return;
    }
    UnkParent_71007455dc* target = fn_7100739c64(reinterpret_cast<UnkSwarmUpdate_b65a4*>(self));
    if (!target)
        return;
    const UnkVec3Result pos = fn_7100745e24(target);
    if (fn_71006502f4(self, &pos))
        fn_710073f7bc(reinterpret_cast<UnkRedenkiSwarmController*>(self), 1);
}

// NON_MATCHING(minor): the two address computations (add, madd) just before the inner loop swap places
void fn_71004e11c0(UnkDaivoSwarm_l4e11c0* self, f32 dt) {
    if (self->moving) {
        s32 count = self->holder->swarm->count;
        for (s32 i = 0; i < count; ++i) {
            UnkSwarmMember_l4e11c0* member = &self->holder->swarm->members[i];
            if (!member->active)
                continue;
            self->rules |= 1;
            UnkVec3Result pos = fn_7100745e24(reinterpret_cast<UnkParent_71007455dc*>(member));
            UnkSwarmNodeKey_l4e11c0 next = member->next_node;
            UnkSwarmNode_l4e11c0* node = self->Node(&next);
            if (!node)
                continue;
            Vector3 goal = node->Pos();
            const CVector3D side = member->side;
            Vector3 before(side.y, -side.x, 0.0f);
            Vector3 heading(goal.x - pos.x, goal.y - pos.y, goal.z - pos.z);
            f32 distance = Length_71004e11c0(heading);
            bool reached;
            if (IsNearZero_71004e11c0(distance)) {
                reached = true;
            } else {
                heading.x /= distance;
                heading.y /= distance;
                heading.z /= distance;
                reached = Dot_71004e11c0(before, heading) < 0.0f;
            }
            // CLEANUP(steering): the block ends current's life where key's begins; they share a stack slot.
            {
                UnkSwarmNodeKey_l4e11c0 current;
                if (reached) {
                    // Takes the first node after it that is not at the same place.
                    current = member->next_node;
                    UnkSwarmNodeKey_l4e11c0 here = current;
                    while (true) {
                        MarkUnits(member, here);
                        bool found;
                        UnkSwarmList_l4e11c0* nodes = self->Group(next.group);
                        if (!nodes) {
                            self->moving = false;
                            found = false;
                        } else {
                            if (!self->field_0x554 && next.index >= 4)
                                self->moving = false;
                            if (next.index >= nodes->Count() - 1) {
                                self->moving = false;
                                found = false;
                            } else {
                                ++next.index;
                                found = true;
                            }
                        }
                        UnkSwarmNode_l4e11c0* a = self->Node(&current);
                        UnkSwarmNode_l4e11c0* b = self->Node(&next);
                        if (!a || !b)
                            break;
                        bool same = current == next;
                        CVector2D pa;
                        CVector2D pb;
                        if (!same) {
                            fn_710007b430(&pa, reinterpret_cast<const CVector3D*>(&a->Pos()));
                            fn_710007b430(&pb, reinterpret_cast<const CVector3D*>(&b->Pos()));
                            same = fabsf(pa.x - pb.x) + fabsf(pa.y - pb.y) < 0.001f;
                        }
                        if (!(found && same)) {
                            if (found) {
                                fn_71007390d0(reinterpret_cast<UnkController_l6504c0*>(self),
                                              reinterpret_cast<UnkMember_l6504c0*>(member),
                                              reinterpret_cast<const UnkNodeKey_l6504c0*>(&current));
                                member->next_node = next;
                                member->changing_group = member->next_node.group != member->node.group;
                                node = self->Node(&next);
                                const Vector3& place = node->Pos();
                                Vector3 leg(place.x - goal.x, place.y - goal.y, place.z - goal.z);
                                if (IsNearZero_71004e11c0(fabsf(leg.x) + fabsf(leg.y))) {
                                    distance = 0.0f;
                                    heading = member->heading;
                                } else {
                                    const f32 inv = 1.0f / (Length_71004e11c0(leg) + 0.0001f);
                                    goal = node->Pos();
                                    Vector3 way;
                                    if (IsNearZero_71004e11c0(Distance1_71004e11c0(goal, pos))) {
                                        const Vector3& left = self->Node(&current)->Pos();
                                        way = Vector3(goal.x - left.x, goal.y - left.y, goal.z - left.z);
                                    } else {
                                        way = Vector3(goal.x - pos.x, goal.y - pos.y, goal.z - pos.z);
                                    }
                                    leg.x *= inv;
                                    leg.y *= inv;
                                    leg.z *= inv;
                                    distance = Length_71004e11c0(way);
                                    member->half_width = node->room;
                                    if (AngleBetween_71004e11c0(leg, before) > 1.9634955f)
                                        self->OnSharpTurn(member);
                                    heading = Vector3(way.x / distance, way.y / distance, way.z / distance);
                                    member->side = CVector3D{-leg.y, leg.x, 0.0f};
                                }
                            }
                            break;
                        }
                        here = member->next_node;
                    }
                }
                member->distance = distance;
                member->heading = heading;
            }

            UnkSwarmNode_l4e11c0* from;
            {
                UnkSwarmNodeKey_l4e11c0 key = member->node;
                from = self->Node(&key);
            }
            if (from) {
                const Vector3 start = from->Pos();
                CVector3D leg = {goal.x - start.x, goal.y - start.y, goal.z - start.z};
                f32 lateral = member->lateral;
                if (!IsNearZero_71004e11c0(leg.x + leg.y)) {
                    lateral = fabsf(distance * sinf(AngleBetween_71004e11c0(heading, leg)));
                    member->lateral = lateral;
                }
                f32 room;
                if (IsNear_71004e11c0(leg, g_unk_710164779c)) {
                    room = from->room;
                } else {
                    const f32 t = 1.0f - distance / Length_71004e11c0(leg);
                    room = Lerp_71004e11c0(from->room, node->room, t);
                }
                room -= lateral;
                member->size = !(room < 10.0f) ? room : 10.0f;
            }
        }
        if (!self->moving)
            Stop_l4e11c0(self);
    } else {
        fn_710065034c(self, dt);
    }
}
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
