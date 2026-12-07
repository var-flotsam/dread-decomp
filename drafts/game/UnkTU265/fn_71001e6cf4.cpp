// Unit 265 (tools/tu_map.py, no class name): aims two views up and down at the owner's position, then
// collects the entries of two lists whose spheres touch the owner's sphere. Names and layouts are
// placeholders.
#include "base/UnkCloneHelpers.h"
#include "base/global/CRntVector.h"
#include "game/UnkSphere.h"
#include "game/UnkTU244.h"
#include "game/UnkTU308.h"
#include "game/UnkTU54.h"
#include "game/UnkVec3fOps.h"
#include "types.h"

using base::global::CRntVector;

bool fn_7100216c2c(const UnkSphere* a, const UnkSphere* b);

struct UnkVec3_197 {
    f32 x, y, z;
};

struct UnkMatrix44_197 {
    f32 m[16];

    UnkMatrix44_197& operator=(const UnkMatrix44_197& other) {
        for (u32 i = 0; i < 16; ++i)
            m[i] = other.m[i];
        return *this;
    }
};

UnkMatrix44_197 fn_71000797b4(const UnkVec3_197* a, const UnkVec3_197* b, const UnkVec3_197* c);

// The two up vectors of the views (one per view).
__attribute__((visibility("hidden"))) extern UnkVec3_197 g_unk_7101a1ece0[2];

struct UnkOwner_l1e6cf4 {
    u8 pad_0x0[0x24];
    base::math::CVector3D pos;       // 0x24
    u8 pad_0x30[0x4c];
    f32 min_radius;     // 0x7c
    f32 max_radius;     // 0x80

    f32 Radius() const { return min_radius < max_radius ? max_radius : min_radius + 0.001f; }
};

struct UnkSphereNode_l1e6cf4 {
    u8 pad_0x0[0x20];
    UnkSphere sphere;           // 0x20
    u8 pad_0x70[8];
    UnkOwner_l1e6cf4* owner;    // 0x78
};

struct UnkNodeEntry_l1e6cf4 {
    u8 pad_0x0[0x10];
    UnkSphereNode_l1e6cf4* node;  // 0x10
};

struct UnkEntryOwner_l1e6cf4 {
    u8 pad_0x0[0x35c];
    bool active;  // 0x35c
};

struct UnkSphereEntry_l1e6cf4 {
    UnkEntryOwner_l1e6cf4* owner;  // 0x0
    u8 pad_0x8[0x40];
    UnkSphere sphere;              // 0x48
};

struct UnkViewState_l1e6cf4 {
    u8 pad_0x0[0x20];
    UnkMatrix44_197 matrix;  // 0x20
    u8 pad_0x60[0x40];
    base::math::CVector3D eye;            // 0xa0
    f32 eye_w;               // 0xac
    bool valid;              // 0xb0
};

struct UnkView_l1e6cf4 {
    u8 pad_0x0[0x170];
    UnkViewState_l1e6cf4* state;  // 0x170
};

struct UnkScanner_l1e6cf4 {
    u8 pad_0x0[0x10];
    UnkSphereNode_l1e6cf4* node;              // 0x10
    u8 pad_0x18[0x20];
    UnkNodeEntry_l1e6cf4** nodeEntries;       // 0x38
    u32 nodeEntryCount;                       // 0x40
    u8 pad_0x44[4];
    UnkSphereEntry_l1e6cf4** sphereEntries;   // 0x48
    u32 sphereEntryCount;                     // 0x50
    u8 pad_0x54[0x18];
    UnkMatrix44_197 viewMatrix;               // 0x6c
    u8 pad_0xac[0xc];
    f32 field_0xb8;
    f32 radius;                               // 0xbc
    u8 pad_0xc0[0x10];
    UnkView_l1e6cf4* upView;                  // 0xd0
    UnkView_l1e6cf4* downView;                // 0xd8
    CRntVector<UnkNodeEntry_l1e6cf4*> nodesFound;       // 0xe0
    CRntVector<UnkNodeEntry_l1e6cf4*> nodesFound2;      // 0x108
    CRntVector<UnkSphereEntry_l1e6cf4*> spheresFound;   // 0x130
    CRntVector<UnkSphereEntry_l1e6cf4*> spheresFound2;  // 0x158
};
static_assert(__builtin_offsetof(UnkScanner_l1e6cf4, nodesFound) == 0xe0, "layout");
static_assert(__builtin_offsetof(UnkScanner_l1e6cf4, spheresFound2) == 0x158, "layout");

// Copies where and how large `src` is, keeping this sphere's own offset.
inline void CopyPlacement(UnkSphere& dst, const UnkSphere& src) {
    dst.radius = src.radius;
    dst.pos.x = src.pos.x;
    dst.pos.y = src.pos.y;
    dst.pos.z = src.pos.z;
    dst.field_0x24 = src.field_0x24;
    dst.field_0x28 = src.field_0x28;
    dst.field_0x2c = src.field_0x2c;
    dst.base_radius = src.base_radius;
    dst.radius_fixed = src.radius_fixed;
    dst.cell[0] = src.cell[0];
    dst.cell[1] = src.cell[1];
    dst.cell[2] = src.cell[2];
    dst.field_0x4c = src.field_0x4c;
    dst.field_0x4d = src.field_0x4d;
}

bool fn_71001e6cf4(UnkScanner_l1e6cf4* self) {
    base::math::CVector3D pos;
    pos = self->node->owner->pos;
    UnkSphere bounds;
    fn_710021685c(&bounds);
    CopyPlacement(bounds, self->node->sphere);
    fn_710021693c(&bounds, self->node->owner->Radius());

    {
        base::math::CVector3D target = pos + base::math::CVector3D(0.0f, 0.0f, 100.0f);
        UnkView_l1e6cf4* view = self->upView;
        fn_71001ba980(reinterpret_cast<UnkXformTarget*>(view), &pos);
        fn_71001ba864(reinterpret_cast<UnkXformTarget*>(view), &target);
        UnkViewState_l1e6cf4* state = view->state;
        state->valid = false;
        state->eye = pos;
        state->eye_w = 1.0f;
        UnkMatrix44_197 m = fn_71000797b4(reinterpret_cast<const UnkVec3_197*>(&pos),
                                          reinterpret_cast<const UnkVec3_197*>(&target),
                                          &g_unk_7101a1ece0[0]);
        state->matrix = m;
        self->viewMatrix = m;
        fn_7100077bbc(reinterpret_cast<UnkMat4f*>(&self->viewMatrix));
    }
    {
        base::math::CVector3D target = pos + base::math::CVector3D(0.0f, 0.0f, -100.0f);
        UnkView_l1e6cf4* view = self->downView;
        fn_71001ba980(reinterpret_cast<UnkXformTarget*>(view), &pos);
        fn_71001ba864(reinterpret_cast<UnkXformTarget*>(view), &target);
        UnkViewState_l1e6cf4* state = view->state;
        state->valid = false;
        state->eye = pos;
        state->eye_w = 1.0f;
        UnkMatrix44_197 m = fn_71000797b4(reinterpret_cast<const UnkVec3_197*>(&pos),
                                          reinterpret_cast<const UnkVec3_197*>(&target),
                                          &g_unk_7101a1ece0[1]);
        state->matrix = m;
        self->viewMatrix = m;
        fn_7100077bbc(reinterpret_cast<UnkMat4f*>(&self->viewMatrix));
    }

    u32 nodeCount = self->nodeEntryCount;
    for (u32 i = 0; i < nodeCount; ++i) {
        UnkNodeEntry_l1e6cf4* entry = self->nodeEntries[i];
        UnkSphere sphere;
        fn_710021685c(&sphere);
        CopyPlacement(sphere, entry->node->sphere);
        if (fn_7100216ca4(&bounds, &sphere) || fn_7100216c2c(&bounds, &sphere)) {
            self->nodesFound.PushBack(entry);
            self->nodesFound2.PushBack(entry);
        }
        fn_7100216934(reinterpret_cast<char*>(&sphere));
    }

    u32 sphereCount = self->sphereEntryCount;
    for (u32 i = 0; i < sphereCount; ++i) {
        UnkSphereEntry_l1e6cf4* entry = self->sphereEntries[i];
        if (entry == nullptr || !entry->owner->active)
            continue;
        if (!fn_7100216ca4(&bounds, &entry->sphere) && !fn_7100216c2c(&bounds, &entry->sphere))
            continue;
        self->spheresFound.PushBack(entry);
        self->spheresFound2.PushBack(entry);
    }

    self->field_0xb8 = 5.0f;
    self->radius = self->node->owner->Radius();
    fn_7100216934(reinterpret_cast<char*>(&bounds));
    return true;
}
