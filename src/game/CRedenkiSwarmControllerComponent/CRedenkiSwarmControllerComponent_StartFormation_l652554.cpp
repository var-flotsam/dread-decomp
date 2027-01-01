// CRedenkiSwarmControllerComponent's unit (tools/tu_map.py unit 977): starts the swarm's formation: finds where
// it goes, sends every active member to the place of it that suits it best, and makes the member at the first
// place the leader. False when no member is active or no place is found.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/math/UnkZeroVector3.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CDizzeanSwarmControllerComponent.h"
#include "game/CFlockingSwarmControllerComponent.h"
#include "game/CRedenkiSwarmControllerComponent.h"
#include "game/CSwarmControllerComponent.h"
#include "game/GetPositionPlusParentTranslationAndOffset.h"
#include "game/SLogicPathNode.h"
#include "game/UnkTU1159.h"
#include "game/UnkTU1161.h"
#include "game/UnkTU2560.h"
#include "game/UnkTU83.h"
#include "game/UnkVec3.h"
#include "game/UnkVec3Result.h"
#include "types.h"

using base::global::CRntVector;
using base::math::CVector3D;
using base::math::Vector3;
using base::reflection::CClass;

struct UnkBillboardEntry_be;
struct UnkObj_710072a110;
struct UnkRedenkiController_l654cd0;
struct UnkRedenkiGroup_l654cd0;
struct UnkRedenkiSwarm_l652f9c;
struct UnkSwarmArea_l6533f0;
struct UnkSwarmController;
struct UnkSwarmList_A5_b65;

struct UnkFormation_l652554;
struct UnkMember_l652554;

extern char g_unk_710164a410[];

CRntVector<UnkObj_710072a110*> fn_7100739f10(UnkSwarmUpdate_b65a4* update);
void fn_710074c304(UnkSwarmList_A5_b65* self);
CRntVector<u32> fn_71006539fc(void* self, const CRntVector<UnkParent_71007455dc*>& members,
                              const CRntVector<CVector3D>& targets,
                              f32 (*evaluate)(const UnkVec3Result&, const CVector3D&));
f32 fn_710065b01c(const UnkVec3& a, const UnkVec3& b) __attribute__((visibility("hidden")));

// A node's key: its group and its index in the group.
struct UnkNodeKey_l652554 {
    u32 group;
    u32 index;
};

// Finds where the formation starts, its direction, its scale and its number of rows.
bool fn_7100652f9c(UnkRedenkiSwarm_l652f9c* self, UnkParent_71007455dc* target, u32 count, Vector3* pos, Vector3* dir,
                   f32* scale, u32* steps);
// The places of `count` members from `start` on; `last` is the index of the last row's first place.
CRntVector<Vector3> fn_71006533f0(UnkSwarmArea_l6533f0* self, u32 count, const Vector3* start, const Vector3* dir,
                                  f32 scale, u32 steps, u32* last);
void fn_7100654cd0(UnkRedenkiController_l654cd0* self, UnkRedenkiGroup_l654cd0* member, const CVector3D* facing);

struct UnkMember_l652554 {
    u8 pad_0x0[0x24];
    bool active;  // 0x24
    u8 pad_0x25[0x44 - 0x25];
    f32 speed;                // 0x44
    UnkNodeKey_l652554 node;  // 0x48
    UnkNodeKey_l652554 next;  // 0x50
    u8 pad_0x58[0x64 - 0x58];
    f32 distance;  // 0x64
    u8 pad_0x68;
    bool changing_group;  // 0x69
    u8 pad_0x6a[0x70 - 0x6a];
    Vector3 field_0x70;
    u8 pad_0x7c[0x88 - 0x7c];
    Vector3 heading;  // 0x88
    Vector3 side;     // 0x94
    u8 pad_0xa0[0xb8 - 0xa0];
    UnkTarget** parts;  // 0xb8
    u32 part_count;     // 0xc0
    u8 pad_0xc4[0x148 - 0xc4];

    void SetNext(UnkNodeKey_l652554 key) { next = key; }
};
static_assert(sizeof(UnkMember_l652554) == 0x148, "UnkMember_l652554 layout");

struct UnkKeyHolder_l652554 {
    u8 pad_0x0[0x30];
    u64 field_0x30;
};

struct UnkBillboard_l652554 {
    void** vtable;
    u8 pad_0x8[0xd0 - 0x8];
    UnkKeyHolder_l652554* field_0xd0;
};

struct UnkMemberList_l652554 {
    u8 pad_0x0[0x50];
    UnkMember_l652554* members;  // 0x50
    u8 pad_0x58[0x110 - 0x58];
    s32 count;  // 0x110

    bool IsActive(s64 i) {
        if (i >= count || !members)
            return false;
        return members[i].active;
    }
};

struct UnkData_l652554 {
    u8 pad_0x0[0x10];
    UnkMemberList_l652554* list;  // 0x10
};

// The same two as the holders of the billboard the swarm's effects are keyed by.
struct UnkBillboardHolder_l652554 {
    u8 pad_0x0[0x10];
    UnkBillboard_l652554* billboard;  // 0x10
};

struct UnkBillboardOwner_l652554 {
    u8 pad_0x0[0x10];
    UnkBillboardHolder_l652554* holder;  // 0x10

    static UnkBillboard_l652554* Billboard(UnkBillboardOwner_l652554* owner) {
        if (!owner || !owner->holder)
            return nullptr;
        UnkBillboard_l652554* obj = owner->holder->billboard;
        return obj && fn_710009d50c(reinterpret_cast<const CClass* (*)(UnkBillboard_l652554*)>(obj->vtable[0])(obj),
                                    fn_710072be34())
                   ? obj
                   : nullptr;
    }
};

// The path the swarm follows.
struct UnkPath_l652554 {
    void** vtable;

    u32 Group() { return reinterpret_cast<u32 (*)(UnkPath_l652554*)>(vtable[0x28 / 8])(this); }
};

struct UnkPathPoint_l652554 {
    virtual void vf_0x0();
    virtual ~UnkPathPoint_l652554();
    u8 pad_0x8[0x18];
};

struct UnkRoute_l652554 {
    void** vtable;
    CRntVector<UnkPathPoint_l652554> points;
};

struct UnkTuning_l652554 {
    u8 pad_0x0[0x4a8];
    u32 field_0x4a8;
};

struct UnkFormation_l652554 {
    void** vtable;
    u8 pad_0x8[0x80 - 0x8];
    UnkPath_l652554* path;  // 0x80
    u8 pad_0x88[0xe8 - 0x88];
    UnkData_l652554* data;  // 0xe8
    u8 pad_0xf0[0x2c8 - 0xf0];
    UnkRoute_l652554 route;  // 0x2c8
    u8 pad_0x2f8[0x338 - 0x2f8];
    u32 field_0x338;
    u8 pad_0x33c[0x394 - 0x33c];
    bool field_0x394;
    bool field_0x395;
    u8 pad_0x396[0x468 - 0x396];
    u32 field_0x468;
    UnkMember_l652554* leader;  // 0x470
    Vector3 goal;               // 0x478
    u8 pad_0x484[0x4b0 - 0x484];
    Vector3 direction;  // 0x4b0
    Vector3 end;        // 0x4bc
    Vector3 start;      // 0x4c8
    u8 pad_0x4d4[0x55c - 0x4d4];
    u32 field_0x55c;
    UnkTuning_l652554* tuning;  // 0x560
};
static_assert(__builtin_offsetof(UnkFormation_l652554, field_0x338) == 0x338, "UnkFormation_l652554 layout");
static_assert(__builtin_offsetof(UnkFormation_l652554, leader) == 0x470, "UnkFormation_l652554 layout");
static_assert(__builtin_offsetof(UnkFormation_l652554, tuning) == 0x560, "UnkFormation_l652554 layout");

inline const Vector3& Place_l652554(CRntVector<Vector3>& places, u32 index) {
    return *reinterpret_cast<const Vector3*>(fn_71000cc374(&places, index));
}

// CLEANUP(steering): empty barrier: the targets' count kept in a second register through the search
bool fn_7100652554(UnkSwarmController* self_) {
    UnkFormation_l652554* self = reinterpret_cast<UnkFormation_l652554*>(self_);
    CRntVector<UnkObj_710072a110*> active = fn_7100739f10(reinterpret_cast<UnkSwarmUpdate_b65a4*>(self));
    CRntVector<UnkMember_l652554*>& members = reinterpret_cast<CRntVector<UnkMember_l652554*>&>(active);
    bool started = false;
    if (members.count != 0) {
        UnkVec3Result goal = fn_710064fef8(reinterpret_cast<UnkSwarmHold_b66a4*>(self));
        u32 count = members.count;
        UnkMember_l652554* nearest = members[0];
        Vector3 start(0.0f, 0.0f, 0.0f);
        Vector3 dir(0.0f, 0.0f, 0.0f);
        f32 scale;
        u32 steps;
        if (fn_7100652f9c(reinterpret_cast<UnkRedenkiSwarm_l652f9c*>(self),
                          reinterpret_cast<UnkParent_71007455dc*>(nearest), count, &start, &dir, &scale, &steps)) {
            u32 last;
            CRntVector<Vector3> places =
                fn_71006533f0(reinterpret_cast<UnkSwarmArea_l6533f0*>(self), count, &start, &dir, scale, steps, &last);
            Vector3 end = Place_l652554(places, last);

            // The swarm's route: from the last row to the first.
            self->route.points.Clear();
            fn_71010592b0(reinterpret_cast<UnkMinimapPath_CMinimapData*>(&self->route),
                          reinterpret_cast<const CVector3D*>(&end));
            fn_71010592b0(reinterpret_cast<UnkMinimapPath_CMinimapData*>(&self->route),
                          reinterpret_cast<const CVector3D*>(&start));
            self->field_0x395 = true;

            // The place each member takes (the first argument is not used).
            CRntVector<u32> targets(0xf);
            targets = fn_71006539fc(targets.allocator, reinterpret_cast<CRntVector<UnkParent_71007455dc*>&>(members),
                                    reinterpret_cast<const CRntVector<CVector3D>&>(places),
                                    reinterpret_cast<f32 (*)(const UnkVec3Result&, const CVector3D&)>(fn_710065b01c));

            fn_710074c304(reinterpret_cast<UnkSwarmList_A5_b65*>(self));
            for (s32 i = 0; i < self->data->list->count; i++) {
                UnkMemberList_l652554* list = self->data->list;
                if (!list->IsActive(i))
                    continue;
                UnkMember_l652554* member = &list->members[i];
                for (u64 j = 0; j < member->part_count; j++) {
                    UnkTarget* part = member->parts[j];
                    if (fn_7100744e1c(reinterpret_cast<UnkUnit2560Element*>(part)))
                        fn_7100655280(reinterpret_cast<UnkRedenkiController_b55*>(self), part);
                }
            }

            self->field_0x338 = 0;
            self->field_0x394 = false;
            UnkBillboard_l652554* billboard =
                UnkBillboardOwner_l652554::Billboard(reinterpret_cast<UnkBillboardOwner_l652554*>(self->data));
            void* manager = g_unk_71726da048;
            if (!manager) {
                manager = AllocateObject(0xe0, 0x3f);
                fn_7100e1bca4(manager);
                g_unk_71726da048 = manager;
            }
            {
                u64 key = billboard->field_0xd0->field_0x30;
                fn_710074e190(self, fn_7100e1cb50(manager, &key, g_unk_710164a410), 0.5f);
            }

            self->field_0x468 = 0;
            self->goal = reinterpret_cast<const Vector3&>(goal);
            self->direction = dir;
            self->start = start;
            self->end = end;

            const Vector3& first = Place_l652554(places, 0);
            f32 firstX = first.x;
            f32 firstY = first.y;
            f32 firstZ = first.z;

            // The leader is the member at the first place.
            UnkMember_l652554* leader = nullptr;
            for (u32 i = 0; i < targets.count; ++i) {
                if (targets.GrowAt(i) == 0) {
                    leader = members.GrowAt(i);
                    break;
                }
            }

            // The original copies the count before the search and still holds it here.
            asm("" :: "r"(targets.count));
            u32 group = self->path->Group();
            if (members.count != 0) {
                Vector3 side(dir.y, -dir.x, -0.0f);
                for (u32 i = 0; i < members.count; ++i) {
                    UnkMember_l652554* member = members[i];
                    Vector3 place = Place_l652554(places, targets.GrowAt(i));
                    fn_7100745e74(reinterpret_cast<UnkBillboardEntry_be*>(member),
                                  reinterpret_cast<const CVector3D*>(&place), false);
                    member->speed = 40.0f;
                    member->field_0x70 = reinterpret_cast<const Vector3&>(g_unk_710164779c);
                    Vector3 facing;
                    if (member != leader)
                        facing = Vector3(firstX - place.x, firstY - place.y, firstZ - place.z);
                    else
                        facing = leader->heading;
                    fn_7100654cd0(reinterpret_cast<UnkRedenkiController_l654cd0*>(self),
                                  reinterpret_cast<UnkRedenkiGroup_l654cd0*>(member),
                                  reinterpret_cast<const CVector3D*>(&facing));
                    {
                        UnkNodeKey_l652554 key = {group, 0};
                        fn_71007390d0(reinterpret_cast<UnkController_l6504c0*>(self),
                                      reinterpret_cast<UnkMember_l6504c0*>(member),
                                      reinterpret_cast<const UnkNodeKey_l6504c0*>(&key));
                    }
                    member->SetNext({group, 1});
                    member->changing_group = group != member->node.group;
                    {
                        UnkVec3Result pos = fn_7100745e24(reinterpret_cast<UnkParent_71007455dc*>(member));
                        f32 dx = start.x - pos.x;
                        f32 dy = start.y - pos.y;
                        f32 dz = start.z - pos.z;
                        member->distance = sqrtf(dx * dx + dy * dy + dz * dz);
                    }
                    member->side = side;
                }
            }

            self->field_0x55c = self->tuning->field_0x4a8;
            if (leader)
                self->leader = leader;
            targets.Free();
            places.Free();
            started = true;
        }
    }
    members.Free();
    return started;
}
