// CFlockingSwarmControllerComponent unit (tools/tu_map.py 1158): spreads the swarm's members along the
// current path, one spacing apart from its first node, setting each member's position, segment and
// direction before handing it to the component. Names and layouts are placeholders.
#include <math.h>

#include "base/math/CVector.h"
#include "types.h"

using base::math::CVector3D;

struct UnkBillboardEntry_be;
void fn_7100745e74(UnkBillboardEntry_be* self, const CVector3D* target, bool keep_items);
char* fn_7100745f10(char* p0, f32 f0);
char* fn_710073912c(char*, char*, u32);

struct UnkPathNodeRef_l739308 {
    u32 path;
    u32 node;

    UnkPathNodeRef_l739308(u32 p, u32 n) : path(p), node(n) {}
};

struct UnkSwarmMember_l739308 {
    u8 pad_0x0[0x20];
    s32 index;  // +0x20
    u8 pad_0x24[0x20];
    f32 radius;  // +0x44
    UnkPathNodeRef_l739308 from;  // +0x48
    UnkPathNodeRef_l739308 to;    // +0x50
    u8 pad_0x58[0x4];
    u32 field_0x5c;
    u8 pad_0x60[0x4];
    f32 remaining;  // +0x64
    u8 pad_0x68[0x1];
    bool field_0x69;
    u8 pad_0x6a[0x6];
    CVector3D velocity;  // +0x70
    u8 pad_0x7c[0xc];
    CVector3D dir;   // +0x88
    CVector3D side;  // +0x94
    u8 pad_0xa0[0xa8];
};
static_assert(sizeof(UnkSwarmMember_l739308) == 0x148, "UnkSwarmMember_l739308 placeholder layout");

struct UnkSwarmMembers_l739308 {
    u8 pad_0x0[0x50];
    UnkSwarmMember_l739308* data;
    u8 pad_0x58[0xb8];
    s32 count;  // +0x110

    UnkSwarmMember_l739308* At(s32 i) {
        if (i >= count)
            return nullptr;
        return data ? &data[i] : nullptr;
    }
};

struct UnkSwarmMembersOwner_l739308 {
    u8 pad_0x0[0x10];
    UnkSwarmMembers_l739308* members;
};

struct UnkPathNode_l739308;
struct UnkPathNodeVtbl_l739308 {
    u8 pad_0x0[0x18];
    const CVector3D* (*vf_0x18)(UnkPathNode_l739308* self);
};
struct UnkPathNode_l739308 {
    UnkPathNodeVtbl_l739308* vtable;
    u8 pad_0x8[0xc];
    f32 radius;  // +0x14

    const CVector3D* Pos() { return vtable->vf_0x18(this); }
};

struct UnkPath_l739308;
struct UnkPathVtbl_l739308 {
    u8 pad_0x0[0x28];
    u32 (*vf_0x28)(UnkPath_l739308* self);
    UnkPathNode_l739308* (*vf_0x30)(UnkPath_l739308* self, u32 i);
};
struct UnkPath_l739308 {
    UnkPathVtbl_l739308* vtable;

    u32 Count() { return vtable->vf_0x28(this); }
    UnkPathNode_l739308* Node(u32 i) { return vtable->vf_0x30(this, i); }
};

struct UnkPathSource_l739308;
struct UnkPathSourceVtbl_l739308 {
    u8 pad_0x0[0x28];
    u32 (*vf_0x28)(UnkPathSource_l739308* self);
};
struct UnkPathSource_l739308 {
    UnkPathSourceVtbl_l739308* vtable;
};

struct UnkSwarmActor_l739308 {
    u8 pad_0x0[0x44];
    f32 x;  // +0x44
    u8 pad_0x48[0xc];
    f32 y;  // +0x54
    u8 pad_0x58[0xc];
    f32 z;  // +0x64
    u8 pad_0x68[0x1c8];
    UnkSwarmMembers_l739308* swarm;  // +0x230
};

struct UnkSwarmSettings_l739308 {
    u8 pad_0x0[0x474];
    f32 max_spacing;  // +0x474
};

struct UnkSwarmController_l739308;
struct UnkSwarmControllerVtbl_l739308 {
    u8 pad_0x0[0x1a8];
    UnkPath_l739308* (*vf_0x1a8)(UnkSwarmController_l739308* self, u32 path);
    u8 pad_0x1b0[0x58];
    f32 (*vf_0x208)(UnkSwarmController_l739308* self);
    u8 pad_0x210[0xc0];
    void (*vf_0x2d0)(UnkSwarmController_l739308* self, UnkSwarmMember_l739308* member);
    u8 pad_0x2d8[0x8];
    u32 (*vf_0x2e0)(UnkSwarmController_l739308* self);
};

struct UnkSwarmController_l739308 {
    UnkSwarmControllerVtbl_l739308* vtable;
    u8 pad_0x8[0x28];
    UnkSwarmActor_l739308* actor;  // +0x30
    u8 pad_0x38[0x48];
    UnkPathSource_l739308* field_0x80;
    u8 pad_0x88[0x60];
    UnkSwarmMembersOwner_l739308* field_0xe8;
    u8 pad_0xf0[0x1bc];
    u32 field_0x2ac;
    CVector3D start;  // +0x2b0
    u8 pad_0x2bc[0x6c];
    UnkSwarmSettings_l739308* settings;  // +0x328
    u32 field_0x330;

    u32 CurrentPath() { return vtable->vf_0x2e0(this); }
    UnkPath_l739308* Path(u32 i) { return vtable->vf_0x1a8(this, i); }
    UnkSwarmMembers_l739308* Members() { return field_0xe8 ? field_0xe8->members : nullptr; }
};
static_assert(__builtin_offsetof(UnkSwarmController_l739308, field_0x330) == 0x330, "layout");

void fn_7100739308(UnkSwarmController_l739308* self) {
    UnkSwarmActor_l739308* actor = self->actor;
    self->field_0x330 = 0;
    self->field_0x2ac = 0;
    UnkSwarmMembers_l739308* swarm = actor->swarm;
    CVector3D start = {actor->x, actor->y, actor->z};
    if (self->field_0x80 && self->field_0x80->vtable->vf_0x28(self->field_0x80)) {
        UnkPath_l739308* path = self->Path(self->CurrentPath());
        if (path && path->Count())
            start = *path->Node(0)->Pos();
    }
    self->start = start;

    u32 path_index = self->CurrentPath();
    UnkPath_l739308* path = self->Path(path_index);
    u32 next = path->Count() != 1;
    UnkPathNode_l739308* a = path->Node(0);
    UnkPathNode_l739308* b = path->Node(next);
    const CVector3D* pb = b->Pos();
    const CVector3D* pa = a->Pos();
    f32 dx = pb->x - pa->x;
    f32 dy = pb->y - pa->y;
    f32 dz = pb->z - pa->z;
    CVector3D pos = *a->Pos();
    f32 len = sqrtf(dx * dx + dy * dy + dz * dz);

    f32 spacing = a->radius * 0.75f;
    f32 max_spacing = self->settings->max_spacing;
    if (!(max_spacing < 0.0f)) {
        max_spacing = max_spacing / swarm->count;
        spacing = spacing < max_spacing ? spacing : max_spacing;
    }

    if (swarm->count < 1)
        return;
    dx /= len;
    dy /= len;
    dz /= len;
    u32 node = 0;
    for (s32 i = 0; i < swarm->count; i++) {
        UnkSwarmMember_l739308* member = self->Members()->At(i);
        member->index = i;
        f32 rem = spacing;
        while (rem >= 0.0f) {
            if (len >= rem) {
                pos.x += dx * rem;
                pos.y += dy * rem;
                pos.z += dz * rem;
                fn_7100745e74(reinterpret_cast<UnkBillboardEntry_be*>(member), &pos, true);
                len -= rem;
                member->dir.x = dx;
                member->dir.y = dy;
                member->field_0x69 = false;
                member->from = UnkPathNodeRef_l739308(path_index, node);
                member->to = UnkPathNodeRef_l739308(path_index, next);
                member->dir.z = dz;
                member->remaining = len;
                member->field_0x5c = 0;
                fn_7100745f10(reinterpret_cast<char*>(member), a->radius);
                member->radius = a->radius;
                member->side.x = -dy;
                member->side.y = dx;
                member->side.z = 0.0f;
                break;
            }
            node = next;
            a = b;
            rem -= len;
            next = (next + 1) % path->Count();
            b = path->Node(next);
            pb = b->Pos();
            pa = a->Pos();
            dx = pb->x - pa->x;
            dy = pb->y - pa->y;
            dz = pb->z - pa->z;
            len = sqrtf(dx * dx + dy * dy + dz * dz);
            pos = *a->Pos();
            dx /= len;
            dy /= len;
            dz /= len;
        }
        fn_710073912c(reinterpret_cast<char*>(self), reinterpret_cast<char*>(member), path_index);
        f32 speed = self->vtable->vf_0x208(self);
        member->velocity.x = dx * speed;
        member->velocity.y = dy * speed;
        member->velocity.z = dz * speed;
        self->vtable->vf_0x2d0(self, member);
    }
}
