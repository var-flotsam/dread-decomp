// build-flags: debug-info
// CRedenkiSwarmControllerComponent's unit (977): the attack state's step. Every member still flying is moved along the
// node path; one that gets to its end goes into formation (its offsets to its parts are stored), the first one that
// gets to a node before that sends the swarm along the path instead.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/UnkCloneHelpers.h"
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/math/UnkZeroVector3.h"
#include "base/math/Vector3.h"
#include "game/CFlockingSwarmControllerComponent.h"
#include "game/CRedenkiSwarmControllerComponent.h"
#include "game/CSwarmControllerComponent.h"
#include "game/UnkTU1159.h"
#include "game/UnkTU1161.h"
#include "game/UnkVec3Result.h"
#include "game/UnkZeroVec_b0012.h"
#include "types.h"

using base::global::CRntVector;
using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;

struct UnkRedenkiSwarm_b64a4;
struct UnkRedenkiSubLists_ovb0084;
struct UnkRedenkiSlotArray_ovb0084;
struct UnkRedenkiAttack_ovb0084;
struct UnkSwarmList_A5_b65;
void fn_710065b2f0(UnkRedenkiSubLists_ovb0084* self, u32 n);
void fn_710065b578(UnkRedenkiSlotArray_ovb0084* self, u32 n);
void CRedenkiSwarmControllerComponent_EnterState4(UnkRedenkiAttack_ovb0084* self);
void fn_710074c304(UnkSwarmList_A5_b65* self);

struct UnkRedenkiMember_l651168;
struct UnkRedenkiAttackStep_l651168;

// What the sweep along the path's last leg finds.
struct UnkSweepHit_l651168 {
    u32 values[11] = {};
};
struct UnkRedenkiSwarm_l6580e0;
struct UnkProbeContact_l6580e0;
struct Vec2;
bool fn_71006580e0(UnkRedenkiSwarm_l6580e0* self, const Vec2* from, const Vec2* to, f32 a, f32 b,
                   UnkProbeContact_l6580e0* out);

// A node's key: its group and its index in the group.
struct UnkNodeKey_l651168 {
    u32 group;
    u32 index;
};

// A node of the swarm's graph; its position comes from vf_0x18.
struct UnkNode_l651168 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual const Vector3& Position();

    u8 pad_0x8[0xc];
    f32 speed;  // 0x14
};

// A group of nodes, as far as it is counted.
struct UnkNodeGroup_l651168 {
    void** vtable;

    u32 Count() { return reinterpret_cast<u32 (*)(UnkNodeGroup_l651168*)>(vtable[0x28 / 8])(this); }
};

inline Vector3 OnCircle_l651168(f32 radius, f32 angle) {
    return Vector3(radius * cosf(angle), radius * sinf(angle), 0.0f);
}

// A part that circles its member.
struct UnkPart_l651168 {
    u8 pad_0x0[0x44];
    f32 radius;  // 0x44
    f32 angle;   // 0x48

    UnkVec3Result Position() { return GetPositionFromParentAndOffset(reinterpret_cast<UnkStruct_71007455dc*>(this)); }
};

struct UnkRedenkiMember_l651168 {
    u8 pad_0x0[0x20];
    u32 id;       // 0x20
    bool active;  // 0x24
    u8 pad_0x25[0x44 - 0x25];
    f32 speed;                // 0x44
    UnkNodeKey_l651168 node;  // 0x48
    UnkNodeKey_l651168 next;  // 0x50
    u8 pad_0x58[0x5c - 0x58];
    f32 lateral;     // 0x5c
    f32 node_speed;  // 0x60
    f32 distance;    // 0x64
    bool in_formation;    // 0x68
    bool changing_group;  // 0x69
    u8 pad_0x6a[0x6];
    u64 field_0x70;
    u32 field_0x78;
    u8 pad_0x7c[0x88 - 0x7c];
    CVector3D heading;  // 0x88
    CVector3D side;     // 0x94
    u8 pad_0xa0[0xb8 - 0xa0];
    UnkTarget** parts;  // 0xb8
    u32 part_count;           // 0xc0
    u8 pad_0xc4[0x148 - 0xc4];

    UnkTarget* Part(u32 k) { return k < part_count ? parts[k] : nullptr; }
};
static_assert(sizeof(UnkRedenkiMember_l651168) == 0x148, "layout");
static_assert(__builtin_offsetof(UnkRedenkiMember_l651168, parts) == 0xb8, "layout");

struct UnkMemberList_l651168 {
    u8 pad_0x0[0x50];
    UnkRedenkiMember_l651168* members;  // 0x50
    u8 pad_0x58[0x110 - 0x58];
    s32 count;  // 0x110

    UnkRedenkiMember_l651168* At(s64 i) {
        if (i >= count)
            return nullptr;
        return members ? &members[i] : nullptr;
    }
};

struct UnkMemberData_l651168 {
    u8 pad_0x0[0x10];
    UnkMemberList_l651168* list;  // 0x10
};

// The way from a part to its place in the formation.
struct UnkPartSlot_l651168 {
    bool active;
    Vector3 direction;  // 0x4
    Vector3 field_0x10;
    f32 distance;  // 0x1c

    UnkPartSlot_l651168(const UnkPartSlot_l651168& other)
        : active(other.active), direction(other.direction), field_0x10(other.field_0x10), distance(other.distance) {}
};
static_assert(sizeof(UnkPartSlot_l651168) == 0x20, "layout");

// A member's slots, one per part; frees its array.
struct UnkPartSlots_l651168 : CRntVector<UnkPartSlot_l651168> {
    UnkPartSlots_l651168(UnkPartSlots_l651168&&) = default;
    ~UnkPartSlots_l651168() { Free(); }
};

struct UnkRedenkiTuning_l651168 {
    u8 pad_0x0[0x458];
    f32 radius;  // 0x458
};

struct UnkRedenkiAttackStep_l651168 {
    void** vtable;
    u8 pad_0x8[0xe8 - 0x8];
    UnkMemberData_l651168* data;  // 0xe8
    u8 pad_0xf0[0x2c8 - 0xf0];
    u8 path[0x338 - 0x2c8];  // 0x2c8
    u32 field_0x338;
    u8 pad_0x33c[0x4d8 - 0x33c];
    CRntVector<bool> arrived;                // 0x4d8, by the member's id
    CRntVector<UnkPartSlots_l651168> slots;  // 0x500, by the member's id
    bool has_goal;                           // 0x528
    u8 pad_0x529[0x544 - 0x529];
    u32 goal_kind;   // 0x544
    CVector3D goal;  // 0x548
    u8 pad_0x554[0x558 - 0x554];
    f32 wait;  // 0x558
    u8 pad_0x55c[0x4];
    UnkRedenkiTuning_l651168* tuning;  // 0x560

    UnkNodeGroup_l651168* vf_0x1a8(u32 group) {
        return reinterpret_cast<UnkNodeGroup_l651168* (*)(UnkRedenkiAttackStep_l651168*, u32)>(vtable[0x1a8 / 8])(
            this, group);
    }
    // The member makes a sharp turn.
    void vf_0x2c8(UnkRedenkiMember_l651168* member) {
        reinterpret_cast<void (*)(UnkRedenkiAttackStep_l651168*, UnkRedenkiMember_l651168*)>(vtable[0x2c8 / 8])(this,
                                                                                                                member);
    }
    void SetState(u32 state, bool keep) {
        reinterpret_cast<void (*)(UnkRedenkiAttackStep_l651168*, u32, bool)>(vtable[0x2e8 / 8])(this, state, keep);
    }
    UnkRedenkiMember_l651168* Member(s32 i) { return (data ? data->list : nullptr)->At(i); }
};
static_assert(__builtin_offsetof(UnkRedenkiAttackStep_l651168, arrived) == 0x4d8, "layout");
static_assert(__builtin_offsetof(UnkRedenkiAttackStep_l651168, tuning) == 0x560, "layout");

inline UnkNode_l651168* FindNode_l651168(UnkRedenkiAttackStep_l651168* self, UnkNodeKey_l651168* key) {
    return reinterpret_cast<UnkNode_l651168*>(fn_7100749e44(reinterpret_cast<UnkFlockingSwarm_l73f888*>(self),
                                                            reinterpret_cast<UnkSwarmNodeKey_l73f888*>(key)));
}

inline UnkNode_l651168* NodeOf_l651168(UnkRedenkiAttackStep_l651168* self, UnkNodeKey_l651168 key) {
    return FindNode_l651168(self, &key);
}

// Whether v is in [-0.001, 0.001].
inline bool IsNearZero_l651168(f32 v) {
    return v - 0.001f <= 0.0f && v + 0.001f >= 0.0f;
}

template <class A, class B>
inline f32 Distance1_l651168(const A& a, const B& b) {
    return fabsf(a.x - b.x) + fabsf(a.y - b.y) + fabsf(a.z - b.z);
}

inline bool IsNear_l651168(const CVector3D& a, const CVector3D& b) {
    return fabsf(a.x - b.x) < 0.01f && fabsf(a.y - b.y) < 0.01f && fabsf(a.z - b.z) < 0.01f;
}

template <class A, class B>
inline f32 Dot_l651168(const A& a, const B& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

template <class T>
inline f32 Length_l651168(const T& v) {
    return sqrtf(v.x * v.x + v.y * v.y + v.z * v.z);
}

template <class A, class B>
inline f32 AngleBetween_l651168(const A& a, const B& b) {
    f32 cos_angle = Dot_l651168(a, b) / (Length_l651168(a) * Length_l651168(b));
    if (cos_angle >= 1.0f)
        return 0.0f;
    if (cos_angle <= -1.0f)
        return 3.14159265f;
    return acosf(cos_angle);
}

template <class A, class B>
inline Vector3 Sum_l651168(const A& a, const B& b) {
    return Vector3(a.x + b.x, a.y + b.y, a.z + b.z);
}

template <class A, class B>
inline Vector3 Difference_l651168(const A& a, const B& b) {
    return Vector3(a.x - b.x, a.y - b.y, a.z - b.z);
}

inline f32 Lerp_l651168(f32 a, f32 b, f32 t) {
    if (t >= 1.0f)
        return b;
    if (t < 0.0f)
        return a;
    return a * (1.0f - t) + b * t;
}

// Whether two nodes stand at one place in the plane.
inline bool IsSamePlace_l651168(UnkNode_l651168* a, UnkNode_l651168* b) {
    CVector2D at;
    fn_710007b430(&at, reinterpret_cast<const CVector3D*>(&a->Position()));
    CVector2D other;
    fn_710007b430(&other, reinterpret_cast<const CVector3D*>(&b->Position()));
    return fabsf(at.x - other.x) + fabsf(at.y - other.y) < 0.001f;
}

inline Vector3 Unit_l651168(const Vector3& v) {
    const f32 inv = 1.0f / (Length_l651168(v) + 0.0001f);
    Vector3 unit = v;
    unit.x *= inv;
    unit.y *= inv;
    unit.z *= inv;
    return unit;
}

inline Vector3 Scaled_l651168(const Vector3& v, f32 k) {
    return Vector3(v.x * k, v.y * k, v.z * k);
}

// Whether the way on from the path's last node, in the direction of the last leg, is found by the sweep.
static bool SweepPastEnd_l651168(UnkRedenkiAttackStep_l651168* self, UnkRedenkiMember_l651168* member,
                                 UnkNodeKey_l651168* key) {
    UnkNode_l651168* node = FindNode_l651168(self, key);
    UnkNode_l651168* last = NodeOf_l651168(self, member->node);
    const Vector3& from = node->Position();
    const Vector3& start = last->Position();
    const Vector3 way = Scaled_l651168(Unit_l651168(Difference_l651168(from, start)), 100.0f);
    const f32 radius = self->tuning->radius;
    const f32 range = radius + radius;
    UnkSweepHit_l651168 hit;
    Vector3 to = Sum_l651168(way, from);
    return fn_71006580e0(reinterpret_cast<UnkRedenkiSwarm_l6580e0*>(self), reinterpret_cast<const Vec2*>(&from),
                         reinterpret_cast<const Vec2*>(&to), range, radius,
                         reinterpret_cast<UnkProbeContact_l6580e0*>(&hit));
}

// Moves the key to the next node of its group. At the group's last node nothing moves: the way has passed it, and it
// has ended when nothing lies beyond (the first member to get there leaves its position as the goal).
static bool Advance_l651168(UnkRedenkiAttackStep_l651168* self, UnkRedenkiMember_l651168* member,
                            UnkNodeKey_l651168* key, bool* passed, bool* ended) {
    UnkNodeGroup_l651168* group = self->vf_0x1a8(key->group);
    if (group && key->index < group->Count() - 1) {
        ++key->index;
        return true;
    }
    *passed = true;
    if (key->index == 0 || SweepPastEnd_l651168(self, member, key)) {
        if (!self->has_goal) {
            UnkVec3Result at = fn_7100745e24(reinterpret_cast<UnkParent_71007455dc*>(member));
            self->goal_kind = 4;
            self->goal.x = at.x;
            self->goal.y = at.y;
            self->goal.z = at.z;
            self->has_goal = true;
        }
        *ended = true;
    }
    return false;
}

// The member's slots, grown to its id.
inline UnkPartSlots_l651168& SlotsOf_l651168(CRntVector<UnkPartSlots_l651168>& slots, u32 id) {
    if (slots.grow_on_access && slots.count <= id) {
        if (slots.capacity <= id && slots.step != 0)
            slots.Reserve((id / slots.step + 1) * slots.step);
        fn_710065b2f0(reinterpret_cast<UnkRedenkiSubLists_ovb0084*>(&slots), id + 1);
    }
    return slots.data[id];
}

inline UnkPartSlot_l651168& SlotAt_l651168(UnkPartSlots_l651168& slots, u32 i) {
    if (slots.grow_on_access && slots.count <= i) {
        if (slots.capacity <= i && slots.step != 0)
            slots.Reserve((i / slots.step + 1) * slots.step);
        fn_710065b578(reinterpret_cast<UnkRedenkiSlotArray_ovb0084*>(&slots), i + 1);
    }
    return slots.data[i];
}

// Turns the member along its way, on to the next node where it has got to one, and sets its speed.
static void Move_l651168(UnkRedenkiAttackStep_l651168* self, UnkRedenkiMember_l651168* member, bool* passed,
                         bool* ended) {
    UnkVec3Result pos = fn_7100745e24(reinterpret_cast<UnkParent_71007455dc*>(member));
    UnkNodeKey_l651168 key = member->next;
    UnkNode_l651168* node = FindNode_l651168(self, &key);
    if (!node)
        return;
    Vector3 goal = node->Position();
    const CVector3D side = member->side;
    Vector3 before(side.y, -side.x, 0.0f);
    CVector3D heading = {goal.x - pos.x, goal.y - pos.y, goal.z - pos.z};
    f32 distance = Length_l651168(heading);
    bool reached;
    if (IsNearZero_l651168(distance)) {
        reached = true;
    } else {
        heading.x /= distance;
        heading.y /= distance;
        heading.z /= distance;
        reached = Dot_l651168(before, heading) < 0.0f;
    }
    if (reached) {
        // On to the next node at another place, or to the path's end.
        UnkNodeKey_l651168 last = member->next;
        bool advanced;
        bool same;
        UnkNode_l651168* from;
        do {
            advanced = Advance_l651168(self, member, &key, passed, ended);
            from = FindNode_l651168(self, &last);
            UnkNode_l651168* to = FindNode_l651168(self, &key);
            if (!from || !to) {
                advanced = false;
                break;
            }
            same = (last.index == key.index && last.group == key.group) || IsSamePlace_l651168(from, to);
        } while (advanced && same);

        if (advanced) {
            fn_71007390d0(reinterpret_cast<UnkController_l6504c0*>(self), reinterpret_cast<UnkMember_l6504c0*>(member),
                          reinterpret_cast<const UnkNodeKey_l6504c0*>(&last));
            member->next = key;
            member->changing_group = member->node.group != key.group;
            node = FindNode_l651168(self, &key);
            const Vector3& next = node->Position();
            Vector3 leg(next.x - goal.x, next.y - goal.y, next.z - goal.z);
            if (IsNearZero_l651168(fabsf(leg.x) + fabsf(leg.y))) {
                distance = 0.0f;
                heading = member->heading;
            } else {
                const f32 inv = 1.0f / (Length_l651168(leg) + 0.0001f);
                goal = node->Position();
                Vector3 way;
                if (IsNearZero_l651168(Distance1_l651168(goal, pos))) {
                    const Vector3& left = FindNode_l651168(self, &last)->Position();
                    way = Vector3(goal.x - left.x, goal.y - left.y, goal.z - left.z);
                } else {
                    way = Vector3(goal.x - pos.x, goal.y - pos.y, goal.z - pos.z);
                }
                leg.x *= inv;
                leg.y *= inv;
                leg.z *= inv;
                distance = Length_l651168(way);
                member->node_speed = node->speed;
                if (AngleBetween_l651168(leg, before) > 1.9634955f)
                    self->vf_0x2c8(member);
                heading = {way.x / distance, way.y / distance, way.z / distance};
                member->side.x = -leg.y;
                member->side.y = leg.x;
                member->side.z = 0.0f;
            }
        }
    }
    member->distance = distance;
    member->heading = heading;

    if (UnkNode_l651168* from = NodeOf_l651168(self, member->node)) {
        const Vector3 start = from->Position();
        CVector3D leg = {goal.x - start.x, goal.y - start.y, goal.z - start.z};
        f32 lateral;
        if (IsNearZero_l651168(leg.x + leg.y)) {
            lateral = member->lateral;
        } else {
            lateral = fabsf(distance * sinf(AngleBetween_l651168(heading, leg)));
            member->lateral = lateral;
        }
        f32 speed;
        if (IsNear_l651168(leg, g_unk_710164779c)) {
            speed = from->speed;
        } else {
            const f32 t = 1.0f - distance / Length_l651168(leg);
            speed = Lerp_l651168(from->speed, node->speed, t);
        }
        speed -= lateral;
        member->speed = !(speed < 10.0f) ? speed : 10.0f;
    }
}

void fn_7100651168(UnkRedenkiSwarm_b64a4* swarm, f32 dt) {
    // This function's view of the controller.
    UnkRedenkiAttackStep_l651168* self = reinterpret_cast<UnkRedenkiAttackStep_l651168*>(swarm);
    const s32 count = self->data->list->count;
    bool all = true;
    for (s32 i = 0; i < count; ++i) {
        UnkRedenkiMember_l651168* member = self->Member(i);
        if (!member->active)
            continue;
        const u32 id = member->id;
        if (self->arrived.GrowAt(id))
            continue;
        bool ended = false;
        if (member->active) {
            self->field_0x338 |= 1;
            bool passed = false;
            Move_l651168(self, member, &passed, &ended);
            if (passed) {
                if (!ended) {
                    // At a node that is no end: the swarm goes on along the path.
                    const f32 radius = self->tuning->radius;
                    UnkSwarmPath_b0012* path = reinterpret_cast<UnkSwarmPath_b0012*>(self->path);
                    const f32 range = radius + radius;
                    f32 speed = 800.0f;
                    UnkZeroVec_b0012 offset;
                    UnkNodeKey_l651168 to_key = member->next;
                    const Vector3& to = FindNode_l651168(self, &to_key)->Position();
                    UnkNodeKey_l651168 from_key = member->node;
                    const Vector3& from = FindNode_l651168(self, &from_key)->Position();
                    UnkVec3Result dir(to.x - from.x, to.y - from.y, to.z - from.z);
                    bool arrived;
                    fn_7100656f3c(reinterpret_cast<UnkDaivoSwarm_b0012*>(self), path, &dir, range, radius,
                                  &speed, &arrived, &offset);
                    if (arrived) {
                        CRedenkiSwarmControllerComponent_EnterState4(reinterpret_cast<UnkRedenkiAttack_ovb0084*>(self));
                    } else {
                        self->SetState(3, true);
                        for (s32 k = 0; k < count; ++k) {
                            UnkRedenkiMember_l651168* other = self->Member(k);
                            other->in_formation = false;
                            other->field_0x70 = 0;
                            other->field_0x78 = 0;
                            fn_710074c304(reinterpret_cast<UnkSwarmList_A5_b65*>(self));
                        }
                    }
                    return;
                }
                self->arrived.GrowAt(id) = true;
                member->in_formation = true;
                UnkPartSlots_l651168& slots = SlotsOf_l651168(self->slots, id);
                for (u32 k = 0; k < member->part_count; ++k) {
                    UnkPartSlot_l651168& slot = SlotAt_l651168(slots, k);
                    slot.active = false;
                    UnkPart_l651168* part = reinterpret_cast<UnkPart_l651168*>(member->Part(k));
                    Vector3 place = Sum_l651168(OnCircle_l651168(part->radius, part->angle),
                                                fn_7100745e24(reinterpret_cast<UnkParent_71007455dc*>(member)));
                    Vector3 way = Difference_l651168(place, part->Position());
                    const f32 length = Length_l651168(way);
                    const f32 inv = 1.0f / length;
                    slot.direction = Vector3(way.x * inv, way.y * inv, way.z * inv);
                    slot.distance = length;
                }
            }
        }
        if (!ended)
            all = false;
    }

    if (all) {
        if (self->wait > 0.0f)
            self->wait -= dt;
        else
            self->SetState(0, false);
    }
}
