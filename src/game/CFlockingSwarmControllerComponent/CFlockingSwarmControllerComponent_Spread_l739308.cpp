// CFlockingSwarmControllerComponent unit (tools/tu_map.py 1158): spreads the swarm's members along the
// current path, one spacing apart from its first node, setting each member's position, segment and
// direction before handing it to the component.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVector.h"
#include "base/math/Vector3.h"
#include "game/CFlockingSwarmControllerComponent.h"
#include "game/GetPositionPlusParentTranslationAndOffset.h"
#include "types.h"

using base::math::CVector3D;
using base::math::Vector3;

struct UnkBillboardEntry_be;
struct UnkFlockingSwarm_l73f888;
struct UnkSwarmMember_l73f888;
void fn_7100745f10(UnkSwarmMember_l73f888* member, f32 value);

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
    Vector3 velocity;  // +0x70
    u8 pad_0x7c[0xc];
    Vector3 dir;   // +0x88
    Vector3 side;  // +0x94
    u8 pad_0xa0[0xa8];
};
static_assert(sizeof(UnkSwarmMember_l739308) == 0x148, "UnkSwarmMember_l739308 placeholder layout");

struct UnkSwarmMembers_l739308 {
    u8 pad_0x0[0x50];
    UnkSwarmMember_l739308* data;
    u8 pad_0x58[0xb8];
    s32 count;  // +0x110

    // Member i, or null when there is none.
    UnkSwarmMember_l739308* At(s64 i) {
        if (i < count && data)
            return &data[i];
        return nullptr;
    }
};

struct UnkSwarmMembersOwner_l739308 {
    u8 pad_0x0[0x10];
    UnkSwarmMembers_l739308* members;
};

struct UnkPathNode_l739308;
struct UnkPathNodeVtbl_l739308 {
    u8 pad_0x0[0x18];
    const Vector3* (*vf_0x18)(UnkPathNode_l739308* self);
};
struct UnkPathNode_l739308 {
    UnkPathNodeVtbl_l739308* vtable;
    u8 pad_0x8[0xc];
    f32 radius;  // +0x14

    const Vector3* Pos() { return vtable->vf_0x18(this); }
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
    Vector3 start;  // +0x2b0
    u8 pad_0x2bc[0x6c];
    UnkSwarmSettings_l739308* settings;  // +0x328
    u32 field_0x330;

    u32 CurrentPath() { return vtable->vf_0x2e0(this); }
    UnkPath_l739308* Path(u32 i) { return vtable->vf_0x1a8(this, i); }
    UnkSwarmMembers_l739308* Members() { return field_0xe8 ? field_0xe8->members : nullptr; }
};
static_assert(__builtin_offsetof(UnkSwarmController_l739308, field_0x330) == 0x330, "layout");

static inline f32 Length_l739308(const Vector3& v) {
    return sqrtf(v.x * v.x + v.y * v.y + v.z * v.z);
}

static inline void Divide_l739308(Vector3& v, f32 by) {
    v.x /= by;
    v.y /= by;
    v.z /= by;
}

// Puts a member at `pos`, on the segment from node `node` to node `next`.
static inline void Place_l739308(UnkSwarmMember_l739308* member, u32 path_index, u32 node, u32 next, const Vector3& dir, f32 left, const UnkPathNode_l739308* a, const Vector3& pos) {
    fn_7100745e74(reinterpret_cast<UnkBillboardEntry_be*>(member),
                  reinterpret_cast<const CVector3D*>(&pos), true);
    member->from = UnkPathNodeRef_l739308(path_index, node);
    member->to = UnkPathNodeRef_l739308(path_index, next);
    member->field_0x69 = false;
    member->dir.x = dir.x;
    member->dir.y = dir.y;
    member->dir.z = dir.z;
    member->remaining = left;
    member->field_0x5c = 0;
    fn_7100745f10(reinterpret_cast<UnkSwarmMember_l73f888*>(member), a->radius);
    member->radius = a->radius;
    member->side.x = -dir.y;
    member->side.y = dir.x;
    member->side.z = 0.0f;
}

// The distance between members: three quarters of the node's radius, or less when they share a set length.
static inline f32 Spacing_l739308(f32 radius, f32 max_spacing, s32 count) {
    f32 spacing = radius * 0.75f;
    if (!(max_spacing < 0.0f)) {
        f32 most = max_spacing / count;
        spacing = spacing < most ? spacing : most;
    }
    return spacing;
}

void fn_7100739308(UnkSwarmController_l739308* self) {
    self->field_0x330 = 0;
    self->field_0x2ac = 0;
    UnkSwarmActor_l739308* actor = self->actor;
    UnkSwarmMembers_l739308* swarm = actor->swarm;
    Vector3 start(actor->x, actor->y, actor->z);
    if (self->field_0x80 && self->field_0x80->vtable->vf_0x28(self->field_0x80)) {
        UnkPath_l739308* path = self->Path(self->CurrentPath());
        if (path && path->Count())
            start = *path->Node(0)->Pos();
    }
    self->start = start;

    u32 path_index = self->CurrentPath();
    UnkPath_l739308* path = self->Path(path_index);
    u32 node = 0;
    u32 next = path->Count() == 1 ? 0 : 1;
    UnkPathNode_l739308* a = path->Node(0);
    UnkPathNode_l739308* b = path->Node(next);
    const Vector3* to = b->Pos();
    const Vector3* from = a->Pos();
    Vector3 dir;
    dir.x = to->x - from->x;
    dir.y = to->y - from->y;
    dir.z = to->z - from->z;
    Vector3 pos = *a->Pos();
    f32 left = Length_l739308(dir);
    f32 spacing = Spacing_l739308(a->radius, self->settings->max_spacing, swarm->count);
    Divide_l739308(dir, left);

    for (s32 i = 0; i < swarm->count; ++i) {
        UnkSwarmMember_l739308* member = self->Members()->At(i);
        member->index = i;
        f32 step = spacing;
        while (step >= 0.0f) {
            if (left >= step) {
                Vector3 delta(dir.x * step, dir.y * step, dir.z * step);
                pos.x += delta.x;
                pos.y += delta.y;
                pos.z += delta.z;
                left -= step;
                Place_l739308(member, path_index, node, next, dir, left, a, pos);
                break;
            }
            step -= left;
            node = next;
            a = b;
            next = (next + 1) % path->Count();
            b = path->Node(next);
            to = b->Pos();
            from = a->Pos();
            dir.x = to->x - from->x;
            dir.y = to->y - from->y;
            dir.z = to->z - from->z;
            left = Length_l739308(dir);
            pos = *a->Pos();
            Divide_l739308(dir, left);
        }
        fn_710073912c(reinterpret_cast<UnkFlockingSwarm_l73f888*>(self),
                      reinterpret_cast<UnkSwarmMember_l73f888*>(member), path_index);
        f32 speed = self->vtable->vf_0x208(self);
        member->velocity.x = dir.x * speed;
        member->velocity.y = dir.y * speed;
        member->velocity.z = dir.z * speed;
        self->vtable->vf_0x2d0(self, member);
    }
}
