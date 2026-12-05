// CRedenkiSwarmControllerComponent's unit (tools/tu_map.py unit 977): the per-frame update. While the cooldown
// is negative it asks the sub-area manager whether the controller's target is among the objects at its
// position; if so, and the second timer is past its limit, it queues the groups' path points and flags them.
// Names and layouts are placeholders.
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "game/CFlockingSwarmControllerComponent.h"
#include "game/SLogicPathNode.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2577.h"
#include "types.h"

struct UnkRedenkiSwarmController;
struct UnkRedenkiSwarmObj_l6504c0;

void fn_710073ee48(UnkRedenkiSwarmController* self, f32 dt);
bool fn_7100ee2bd8(void* mgr, base::global::CRntVector<void*>* out, const base::math::CVector2D* pos, u32 mask, void* skip);
extern f32 g_unk_7101a5aee8;

struct UnkRedenkiOwnerPos_l6504c0 {
    u8 pad_0x0[0x44];
    f32 x;  // 0x44
    u8 pad_0x48[0xc];
    f32 y;  // 0x54
    u8 pad_0x58[0xc];
    f32 z;  // 0x64
};

struct UnkRedenkiManager_l6504c0 {
    u8 pad_0x0[0x3f0];
    void* target;  // 0x3f0
};

struct UnkRedenkiGroup_l6504c0 {
    u8 pad_0x0[0x24];
    u8 active;  // 0x24
    u8 pad_0x25[0x48 - 0x25];
    s32 area;  // 0x48
    u32 index;  // 0x4c
    s32 endArea;  // 0x50
    u32 endIndex;  // 0x54
    u8 pad_0x58[0x69 - 0x58];
    u8 changed;  // 0x69
    u8 pad_0x6a[0x148 - 0x6a];
};

struct UnkRedenkiGroupSet_l6504c0 {
    u8 pad_0x0[0x50];
    UnkRedenkiGroup_l6504c0* groups;  // 0x50
    u8 pad_0x58[0x110 - 0x58];
    s32 count;  // 0x110
};

struct UnkRedenkiGroupOwner_l6504c0 {
    u8 pad_0x0[0x10];
    UnkRedenkiGroupSet_l6504c0* set;  // 0x10
};

struct UnkRedenkiPathPos_l6504c0 {
    u32 area;
    u32 index;
};
struct UnkRedenkiPoint_l6504c0 {
    u8 pad_0x0[8];
    u32 values[5];
};
struct UnkRedenkiSwarmPoint_l6504c0 {
    const char* vtable;
    u8 pad_0x8[0x10];
    u32 values[5];
};
struct UnkRedenkiNamedLists_l6504c0 {
    u8* data;
    u32 count;
};
struct UnkRedenkiAreaObj_l6504c0 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual u32 vf_0x28();
};
struct UnkRedenkiQueue_l6504c0 {
    u8 pad[0x10];
};
void fn_710065b430(UnkRedenkiNamedLists_l6504c0* self, u32 n);
UnkRedenkiPoint_l6504c0* fn_7100749e44(void* self, UnkRedenkiPathPos_l6504c0* key);
void fn_7101059318(UnkRedenkiQueue_l6504c0* self, UnkRedenkiSwarmPoint_l6504c0* point);
struct UnkRedenkiController_l6504c0 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60();
    virtual void vf_0x68();
    virtual void vf_0x70();
    virtual void vf_0x78();
    virtual void vf_0x80();
    virtual void vf_0x88();
    virtual void vf_0x90();
    virtual void vf_0x98();
    virtual void vf_0xa0();
    virtual void vf_0xa8();
    virtual void vf_0xb0();
    virtual void vf_0xb8();
    virtual void vf_0xc0();
    virtual void vf_0xc8();
    virtual void vf_0xd0();
    virtual void vf_0xd8();
    virtual void vf_0xe0();
    virtual void vf_0xe8();
    virtual void vf_0xf0();
    virtual void vf_0xf8();
    virtual void vf_0x100();
    virtual void vf_0x108();
    virtual void vf_0x110();
    virtual void vf_0x118();
    virtual void vf_0x120();
    virtual void vf_0x128();
    virtual void vf_0x130();
    virtual void vf_0x138();
    virtual void vf_0x140();
    virtual void vf_0x148();
    virtual void vf_0x150();
    virtual void vf_0x158();
    virtual void vf_0x160();
    virtual void vf_0x168();
    virtual void vf_0x170();
    virtual void vf_0x178();
    virtual void vf_0x180();
    virtual void vf_0x188();
    virtual void vf_0x190();
    virtual void vf_0x198();
    virtual void vf_0x1a0();
    virtual void vf_0x1a8();
    virtual void vf_0x1b0();
    virtual void vf_0x1b8();
    virtual void vf_0x1c0();
    virtual void vf_0x1c8();
    virtual void vf_0x1d0();
    virtual void vf_0x1d8();
    virtual void vf_0x1e0();
    virtual void vf_0x1e8();
    virtual void vf_0x1f0();
    virtual void vf_0x1f8();
    virtual void vf_0x200();
    virtual void vf_0x208();
    virtual void vf_0x210();
    virtual void vf_0x218();
    virtual void vf_0x220();
    virtual void vf_0x228();
    virtual void vf_0x230();
    virtual void vf_0x238();
    virtual void vf_0x240();
    virtual void vf_0x248();
    virtual void vf_0x250();
    virtual void vf_0x258();
    virtual void vf_0x260();
    virtual void vf_0x268();
    virtual void vf_0x270();
    virtual void vf_0x278();
    virtual void vf_0x280();
    virtual void vf_0x288();
    virtual void vf_0x290();
    virtual void vf_0x298();
    virtual void vf_0x2a0();
    virtual void vf_0x2a8();
    virtual void vf_0x2b0();
    virtual void vf_0x2b8();
    virtual void vf_0x2c0();
    virtual void vf_0x2c8();
    virtual void vf_0x2d0();
    virtual void vf_0x2d8();
    virtual void vf_0x2e0();
    virtual void vf_0x2e8();
    virtual void vf_0x2f0();
    virtual void vf_0x2f8();
    virtual bool vf_0x300();
    u8 pad_0x8[0x30 - 0x8];
    UnkRedenkiOwnerPos_l6504c0* owner;  // 0x30
    u8 pad_0x38[0x80 - 0x38];
    UnkRedenkiAreaObj_l6504c0* areaObj;  // 0x80
    u8 pad_0x88[0xe8 - 0x88];
    UnkRedenkiGroupOwner_l6504c0* groupOwner;  // 0xe8
    u8 pad_0xf0[0x1a8 - 0xf0];
    UnkRedenkiNamedLists_l6504c0 named;  // 0x1a8
    u8 pad_0x1b4[0x1bc - 0x1b4];
    bool namedGrowable;  // 0x1bc
    u8 pad_0x1bd[0x2c8 - 0x1bd];
    UnkRedenkiQueue_l6504c0 queue;  // 0x2c8
    u8 pad_0x2d8[0x320 - 0x2d8];
    u32 field_0x320;
    u8 pad_0x324[0x395 - 0x324];
    u8 field_0x395;
    u8 pad_0x396[0x568 - 0x396];
    f32 cooldown;  // 0x568
    f32 field_0x56c;
};

void fn_710073ee48(UnkRedenkiSwarmController* self, f32 dt);

void fn_71006504c0(UnkRedenkiController_l6504c0* self, f32 dt) {
    fn_710073ee48(reinterpret_cast<UnkRedenkiSwarmController*>(self), dt);
    if (!(self->cooldown < 0.0f)) {
        self->cooldown = self->cooldown - dt;
        return;
    }

    UnkRedenkiManager_l6504c0* mgr = reinterpret_cast<UnkRedenkiManager_l6504c0*>(g_unk_7101d47360);
    if (!mgr) {
        mgr = static_cast<UnkRedenkiManager_l6504c0*>(AllocateObject(0xae8, 0x3f));
        fn_7100ee1f34(mgr);
        g_unk_7101d47360 = reinterpret_cast<UnkManager*>(mgr);
    }
    void* target = mgr->target;
    if (!target)
        return;

    base::global::CRntVector<void*> found(0xf, 10);
    mgr = reinterpret_cast<UnkRedenkiManager_l6504c0*>(g_unk_7101d47360);
    if (!mgr) {
        mgr = static_cast<UnkRedenkiManager_l6504c0*>(AllocateObject(0xae8, 0x3f));
        fn_7100ee1f34(mgr);
        g_unk_7101d47360 = reinterpret_cast<UnkManager*>(mgr);
    }
    base::math::CVector3D pos;
    pos.x = self->owner->x;
    pos.y = self->owner->y;
    pos.z = self->owner->z;
    base::math::CVector2D pos2d;
    fn_710007b430(&pos2d, &pos);
    if (!fn_7100ee2bd8(mgr, &found, &pos2d, 4, nullptr))
        return;
    bool hit = false;
    for (u32 i = 0; i < found.count; i++) {
        if (found.data[i] == target) {
            hit = true;
            break;
        }
    }
    if (!hit || !(self->field_0x56c > g_unk_7101a5aee8) || !self->vf_0x300())
        return;

    UnkRedenkiGroupSet_l6504c0* set = self->groupOwner->set;
    s32 n = set->count;
    bool anyActive = false;
    for (s32 i = 0; i < n; i++) {
        if (i < set->count && set->groups && set->groups[i].active) {
            anyActive = true;
            break;
        }
    }
    if (anyActive) {
        u32 area = self->field_0x320;
        UnkRedenkiPathPos_l6504c0 key = {area, 0};
        u32 members = self->areaObj->vf_0x28();
        UnkRedenkiNamedLists_l6504c0* lists = &self->named;
        if (self->namedGrowable && self->named.count <= area) {
            fn_710065b430(lists, area + 1);
            self->named.count = area + 1;
        }
        UnkRedenkiPoint_l6504c0* point = fn_7100749e44(self, &key);
        UnkRedenkiSwarmPoint_l6504c0 queued;
        queued.vtable = reinterpret_cast<const char*>(g_unk_7101cac8f0) + 0x10;
        queued.values[0] = point->values[0];
        queued.values[1] = point->values[1];
        queued.values[2] = point->values[2];
        queued.values[3] = point->values[3];
        queued.values[4] = point->values[4];
        fn_7101059318(&self->queue, &queued);
        self->field_0x395 = 1;
        for (s32 g = 0; g < n; g++) {
            UnkRedenkiGroup_l6504c0* group = &set->groups[g];
            if (g < set->count && group->area == (s32)area) {
                group->endArea = area;
                group->endIndex = members;
                group->changed = 1;
            }
        }
    }
    fn_710073f7bc(reinterpret_cast<UnkRedenkiSwarmController*>(self), 2);
}
