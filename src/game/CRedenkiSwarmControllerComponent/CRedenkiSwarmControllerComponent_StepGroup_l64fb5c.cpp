// CRedenkiSwarmControllerComponent's unit (tools/tu_map.py, unit 977): one step of a group of swarm members. Each
// member in use moves by the rule of the controller's mode; then the group moves to the middle of its members and
// takes the farthest one's distance from it as its radius.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "game/UnkTU1159.h"
#include "game/UnkTU1161.h"
#include "game/UnkVec3Result.h"
#include "types.h"

using base::math::CVector3D;

struct UnkSwarmMember_l64fb5c {
    u8 pad_0x0[0x28];
    u32 field_0x28;
    CVector3D position;  // 0x2c
    u8 pad_0x38[0x15c - 0x38];
    f32 time;  // 0x15c
    u8 pad_0x160[0x170 - 0x160];
    u8 heading;  // 0x170
    u8 pad_0x171[0x180 - 0x171];
    bool restarted;  // 0x180
    bool darting;    // 0x181
};
static_assert(__builtin_offsetof(UnkSwarmMember_l64fb5c, darting) == 0x181, "UnkSwarmMember_l64fb5c layout");

// One group of swarm members.
struct UnkSwarmGroup_l64fb5c {
    u8 pad_0x0[0xa0];
    CVector3D position;  // 0xa0
    u8 pad_0xac[0xb8 - 0xac];
    UnkSwarmMember_l64fb5c** members;  // 0xb8
    u32 count;                         // 0xc0
    u8 pad_0xc4[0x148 - 0xc4];

    UnkSwarmMember_l64fb5c* Member(u32 i) const { return i < count ? members[i] : nullptr; }
};
static_assert(sizeof(UnkSwarmGroup_l64fb5c) == 0x148, "UnkSwarmGroup_l64fb5c size");

struct UnkSwarm_l64fb5c {
    u8 pad_0x0[0x50];
    UnkSwarmGroup_l64fb5c* groups;  // 0x50
    u8 pad_0x58[0x110 - 0x58];
    s32 count;  // 0x110

    UnkSwarmGroup_l64fb5c* Group(s32 i) const { return i < count ? (groups ? &groups[i] : nullptr) : nullptr; }
};

struct UnkSwarmRef_l64fb5c {
    u8 pad_0x0[0x10];
    UnkSwarm_l64fb5c* swarm;  // 0x10
};

struct UnkSwarmController_l64fb5c {
    u8 pad_0x0[0xe8];
    UnkSwarmRef_l64fb5c* ref;  // 0xe8
    u8 pad_0xf0[0x390 - 0xf0];
    u32 mode;  // 0x390
    u8 pad_0x394[0x530 - 0x394];
    u32 attack_state;  // 0x530

    UnkSwarm_l64fb5c* Swarm() const { return ref ? ref->swarm : nullptr; }
};
static_assert(__builtin_offsetof(UnkSwarmController_l64fb5c, attack_state) == 0x530,
              "UnkSwarmController_l64fb5c layout");

struct UnkTarget;
struct UnkRedenkiFxCtrl_ovb0084;
struct UnkRedenkiDart_ovb0084;
struct UnkSwarmController_l659014;
struct UnkSwarmMember_l659014;
struct UnkSwarmController_l6587bc;
struct UnkSwarmMember_l6587bc;
struct UnkSwarmController_l65a514;
struct UnkSwarmMember_l65a514;
struct UnkSwarmMember_l73f888;

u8 fn_71007452a4(UnkTarget* target);
void fn_7100745f10(UnkSwarmMember_l73f888* member, f32 value);
void fn_71006587bc(UnkSwarmController_l6587bc* self, UnkSwarmMember_l6587bc* member);
struct UnkRedenkiController_l6589cc;
struct UnkRedenkiMember_l6589cc;
void fn_71006589cc(UnkRedenkiController_l6589cc* self, f32 dt, UnkRedenkiMember_l6589cc* member);
void fn_7100659014(UnkSwarmController_l659014* self, UnkSwarmMember_l659014* member);
struct UnkRedenkiSteerCtrl_l65922c;
struct UnkRedenkiMember_l65922c;
struct UnkController_l659a30;
struct UnkMember_l659a30;
void fn_710065922c(UnkRedenkiSteerCtrl_l65922c* self, f32 dt, UnkRedenkiMember_l65922c* member);
void fn_7100659a30(UnkController_l659a30* self, f32 dt, UnkMember_l659a30* member);
void fn_710065a37c(UnkRedenkiFxCtrl_ovb0084* self, UnkRedenkiDart_ovb0084* member);
void fn_710065a514(UnkSwarmController_l65a514* self, UnkSwarmMember_l65a514* member, f32 dt);

void fn_710064fb5c(UnkSwarmController_l64fb5c* self, f32 dt, s32 index) {
    UnkSwarmGroup_l64fb5c* group = self->Swarm()->Group(index);
    const u32 count = group->count;
    f32 used = 0.0f;
    CVector3D middle;
    middle.z = 0.0f;
    middle.y = 0.0f;
    middle.x = 0.0f;
    for (u32 i = 0; i < count; ++i) {
        UnkSwarmMember_l64fb5c* member = group->Member(i);
        if (!fn_7100744e1c(reinterpret_cast<UnkUnit2560Element*>(member)))
            continue;
        if (self->mode == 3) {
            fn_7100659014(reinterpret_cast<UnkSwarmController_l659014*>(self),
                          reinterpret_cast<UnkSwarmMember_l659014*>(member));
        } else if (self->mode == 2 && self->attack_state == 1) {
            fn_710065922c(reinterpret_cast<UnkRedenkiSteerCtrl_l65922c*>(self), dt,
                          reinterpret_cast<UnkRedenkiMember_l65922c*>(member));
        } else if (self->mode == 2 && self->attack_state == 4) {
            fn_7100659a30(reinterpret_cast<UnkController_l659a30*>(self), dt,
                          reinterpret_cast<UnkMember_l659a30*>(member));
        } else {
            if (member->field_0x28 != 0)
                continue;
            member->heading = fn_71007452a4(reinterpret_cast<UnkTarget*>(member));
            if (member->darting)
                fn_710065a37c(reinterpret_cast<UnkRedenkiFxCtrl_ovb0084*>(self),
                              reinterpret_cast<UnkRedenkiDart_ovb0084*>(member));
            else if (member->time <= 0.0f)
                fn_71006587bc(reinterpret_cast<UnkSwarmController_l6587bc*>(self),
                              reinterpret_cast<UnkSwarmMember_l6587bc*>(member));
            if (member->restarted)
                fn_710065a514(reinterpret_cast<UnkSwarmController_l65a514*>(self),
                              reinterpret_cast<UnkSwarmMember_l65a514*>(member), dt);
            else
                fn_71006589cc(reinterpret_cast<UnkRedenkiController_l6589cc*>(self), dt,
                              reinterpret_cast<UnkRedenkiMember_l6589cc*>(member));
        }
        member->time -= dt;
        const CVector3D position = member->position;
        middle.x += position.x;
        middle.y += position.y;
        middle.z += position.z;
        used += 1.0f;
    }

    if (used > 0.0f) {
        middle.x /= used;
        middle.y /= used;
        middle.z /= used;
        f32 farthest_sq = 0.0f;
        for (u32 i = 0; i < count; ++i) {
            UnkSwarmMember_l64fb5c* member = group->Member(i);
            if (!fn_7100744e1c(reinterpret_cast<UnkUnit2560Element*>(member)))
                continue;
            const CVector3D position = member->position;
            const f32 distance_sq = base::math::DistanceSq(position, middle);
            farthest_sq = distance_sq > farthest_sq ? distance_sq : farthest_sq;
        }
        const UnkVec3Result offset = fn_7100745e24(reinterpret_cast<UnkParent_71007455dc*>(group));
        const f32 x = middle.x + offset.x;
        const f32 y = middle.y + offset.y;
        const f32 z = middle.z + offset.z;
        group->position.x = x;
        group->position.y = y;
        group->position.z = z;
        fn_7100745f10(reinterpret_cast<UnkSwarmMember_l73f888*>(group), sqrtf(farthest_sq));
    }
}
