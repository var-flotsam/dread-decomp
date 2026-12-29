// Unit 2702 (hint CAIComponent): asks for a new path: unless path generation is blocked, resets the
// path state at +0x68, fills a path request from the owner, its movement and the tunables at +0x1610,
// runs it (fn_71010fb43c) and, when it succeeds, refreshes the path flags.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkEmptyDtorElem.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/CCharClassAIComponent.h"
#include "game/CCharacterMovement.h"
#include "game/CEnemyMovement.h"
#include "game/CInputComponent.h"
#include "game/CLifeComponent.h"
#include "game/UnkAIReach.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkEnemyMovement_9a50.h"
#include "game/UnkNavMeshManager.h"
#include "game/UnkTU108.h"
#include "game/UnkTileOutline.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector2D;

struct UnkEnemyMovementFlags;
bool fn_71009745f0(void*);
void fn_71010c9b08(UnkEnemyMovementFlags* self);

// A 4-byte element whose out-of-line destructor is empty.
struct UnkPathKey_l0fab58 {
    u32 value;
    ~UnkPathKey_l0fab58() { fn_71002874dc(this); }
};

// The path state at +0x68 (the object fn_7100119f98 enables, game/UnkTU108.h).
struct UnkPathFields_l0fab58 {
    UnkTileOutline outline;
    u8 pad_0x48[0x8];
    u32 field_0x50;
    u8 pad_0x54[0x1c];
    UnkPathKey_l0fab58* keys;  // 0x70
    u32 key_count;              // 0x78
    u8 pad_0x7c[0x1c];
    u32 field_0x98;

    void Reset() {
        outline.field_0x2c = false;
        outline.field_0x2d = true;
        outline.points.count = 0;
        outline.field_0x28 = 0.0f;
        field_0x50 = 0;
        for (u64 i = 0; i < key_count; ++i)
            keys[i].~UnkPathKey_l0fab58();
        key_count = 0;
        field_0x98 = 0;
        fn_7100119f98(&outline, false);
    }
};
static_assert(__builtin_offsetof(UnkPathFields_l0fab58, field_0x98) == 0x98, "layout");

struct UnkPathMovement_l0fab58 {
    void** vtable;

    void vf_0x288() { reinterpret_cast<void (*)(UnkPathMovement_l0fab58*)>(vtable[0x288 / 8])(this); }
};

struct UnkPathAnimation_l0fab58 {
    void** vtable;
    u8 pad_0x8[0xf1];
    bool field_0xf9;

    void vf_0x260() { reinterpret_cast<void (*)(UnkPathAnimation_l0fab58*)>(vtable[0x260 / 8])(this); }
    void SetField_0xf9() {
        if (field_0xf9 != true) {
            field_0xf9 = true;
            vf_0x260();
        }
    }
};

struct UnkPathNamed_l0fab58 {
    u8 pad_0x0[0x30];
    CStrId name;
};

struct UnkPathGroupRef_l0fab58 {
    u8 pad_0x0[0x30];
    UnkPathNamed_l0fab58* named;
};

struct UnkPathGroupHolder_l0fab58 {
    u8 pad_0x0[0x10];
    UnkPathGroupRef_l0fab58* ref;
};

struct UnkPathLife_l0fab58 {
    u8 pad_0x0[0x48];
    UnkPathGroupHolder_l0fab58* holder;

    UnkPathNamed_l0fab58* Named() {
        if (!holder || !holder->ref)
            fn_710115fe20(reinterpret_cast<UnkLifeHolder*>(this));
        return holder && holder->ref ? holder->ref->named : nullptr;
    }
};

struct UnkPathOwner_l0fab58 {
    u8 pad_0x0[0x30];
    CStrId name;  // 0x30
    Transform xform;  // 0x38
    u8 pad_0x94[0x124];
    UnkPathLife_l0fab58* life;  // 0x1b8
    u8 pad_0x1c0[0x38];
    UnkPathMovement_l0fab58* movement;  // 0x1f8
    u8 pad_0x200[0x18];
    UnkPathAnimation_l0fab58* animation;  // 0x218
    UnkAnimationComponent* character;  // 0x220
};
static_assert(__builtin_offsetof(UnkPathOwner_l0fab58, character) == 0x220, "layout");

struct UnkPathTunable_l0fab58 {
    void** vtable;
    u8 pad_0x8[0xe8];
    f32 field_0xf0;
    u8 pad_0xf4[0x4];
    f32 reach_x;  // 0xf8
    f32 reach_y;  // 0xfc
    u8 pad_0x100[0x4];
    u8 field_0x104;
    u8 pad_0x105[0x3];
    f32 field_0x108;
    f32 field_0x10c;
    u32 field_0x110;
    u8 field_0x114;
    u8 pad_0x115[0xf3];
    u32 field_0x208;
    u8 pad_0x20c[0xc];
    u32 field_0x218;
    u8 pad_0x21c[0xc];
    u32 field_0x228;
    u8 pad_0x22c[0x174];
    bool use_smart_links;  // 0x3a0

    bool vf_0xb8() { return reinterpret_cast<bool (*)(UnkPathTunable_l0fab58*)>(vtable[0xb8 / 8])(this); }
};
static_assert(__builtin_offsetof(UnkPathTunable_l0fab58, use_smart_links) == 0x3a0, "layout");

struct UnkSmartLinkKey_l0fab58 {
    u8 pad_0x0[0x30];
    void* key;
};

// The navigation mesh's smart links: values of 0x28 bytes and their keys.
struct UnkSmartLinkMesh_l0fab58 {
    u8 pad_0x0[0x2e8];
    u8 (*values)[0x28];  // 0x2e8
    void** keys;  // 0x2f0
    u32 count;  // 0x2f8

    u8 (*Find(void* const& key))[0x28] {
        for (u32 i = 0; i < count; ++i) {
            if (keys[i] == key)
                return &values[i];
        }
        return End();
    }
    u8 (*End())[0x28] { return &values[count]; }
};

struct UnkPathPair_l0fab58 {
    u64 first;
    u64 second;
};

// The two widths, copied word by word.
struct UnkPathWidths_l0fab58 {
    f32 x;
    f32 y;

    UnkPathWidths_l0fab58() : x(0.0f), y(0.0f) {}
    UnkPathWidths_l0fab58(const UnkPathWidths_l0fab58& o) { CopyWords(&o); }
    void Copy(const UnkAIReach& reach) { CopyWords(&reach); }

private:
    void CopyWords(const void* from) {
        reinterpret_cast<u32*>(this)[0] = static_cast<const u32*>(from)[0];
        reinterpret_cast<u32*>(this)[1] = static_cast<const u32*>(from)[1];
    }
};

// What the search takes (UnkPathRequest_l0fab58, as its caller fills it).
struct UnkPathQuery_l0fab58 {
    CStrId name;
    f32 field_0x8;
    f32 forward_limit;   // 0xc
    f32 backward_limit;  // 0x10
    bool field_0x14;
    u32 layer;        // 0x18
    Transform xform;  // 0x1c
    f32 speed;        // 0x78
    UnkPathWidths_l0fab58 widths;  // 0x7c
    u32 sides;         // 0x84
    f32 field_0x88;
    f32 field_0x8c;
    f32 field_0x90;
    bool field_0x94;
    bool field_0x95;
    f32 field_0x98;
    u8 field_0x9c;
    void* link;   // 0xa0
    void* group;  // 0xa8
    u8 field_0xb0;
    u32 field_0xb4;
    UnkPathPair_l0fab58 field_0xb8;
    u32 field_0xc8;
    u32 field_0xcc;

    UnkPathQuery_l0fab58(const CStrId& name_, f32 a, bool f, bool g, bool b, u32 layer_, const Transform& xform_, f32 speed_,
                         const UnkPathWidths_l0fab58& widths_, u32 sides_, f32 c, f32 d, f32 e, f32 h, u8 i,
                         void* link_, void* group_, u8 j, u32 k, UnkPathPair_l0fab58 l, u32 m, u32 n)
        : name(name_), field_0x8(a), forward_limit(-1.0f), backward_limit(-1.0f), field_0x14(b), layer(layer_),
          xform(xform_), speed(speed_), widths(widths_), sides(sides_), field_0x88(c), field_0x8c(d),
          field_0x90(e), field_0x94(f), field_0x95(g), field_0x98(h), field_0x9c(i), link(link_), group(group_),
          field_0xb0(j), field_0xb4(k), field_0xb8(l), field_0xc8(m), field_0xcc(n) {}
};
static_assert(__builtin_offsetof(UnkPathQuery_l0fab58, link) == 0xa0, "layout");
static_assert(__builtin_offsetof(UnkPathQuery_l0fab58, field_0xcc) == 0xcc, "layout");

struct UnkPathAI_l0fab58 {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkPathOwner_l0fab58* owner;  // 0x30
    u8 pad_0x38[0x7];
    u8 field_0x3f;
    u8 pad_0x40[0x8];
    u8 field_0x48;
    u8 pad_0x49[0x3];
    s32 field_0x4c;
    u8 field_0x50[0x18];
    UnkPathFields_l0fab58 state;  // 0x68
    u8 pad_0x108[0x1000];
    u64 field_0x1108;
    u8 pad_0x1110[0x28];
    u32 field_0x1138;
    u8 pad_0x113c[0x28c];
    f32 field_0x13c8;
    f32 field_0x13cc;
    bool field_0x13d0;
    bool field_0x13d1;
    u8 pad_0x13d2[0x1be];
    UnkPathPair_l0fab58 field_0x1590;
    u8 pad_0x15a0[0x70];
    UnkPathTunable_l0fab58* tunable;  // 0x1610
    u8 pad_0x1618[0xcc];
    bool repath;  // 0x16e4
    bool blocked;  // 0x16e5
    u8 pad_0x16e6[0x142];
    u8 list_0x1828[0x80];
    u8 list_0x18a8[0x8];

    f32 vf_0x3c8() { return reinterpret_cast<f32 (*)(UnkPathAI_l0fab58*)>(vtable[0x3c8 / 8])(this); }
    f32 vf_0x3d0() { return reinterpret_cast<f32 (*)(UnkPathAI_l0fab58*)>(vtable[0x3d0 / 8])(this); }
    UnkSmartLinkKey_l0fab58* vf_0x3e0() {
        return reinterpret_cast<UnkSmartLinkKey_l0fab58* (*)(UnkPathAI_l0fab58*)>(vtable[0x3e0 / 8])(this);
    }
    void vf_0x748(u8* a, u8* b, s32* c, u8* d) {
        reinterpret_cast<void (*)(UnkPathAI_l0fab58*, u8*, u8*, s32*, u8*)>(vtable[0x748 / 8])(this, a, b, c, d);
    }
    void vf_0x790() { reinterpret_cast<void (*)(UnkPathAI_l0fab58*)>(vtable[0x790 / 8])(this); }
    void vf_0x798() { reinterpret_cast<void (*)(UnkPathAI_l0fab58*)>(vtable[0x798 / 8])(this); }
};
static_assert(__builtin_offsetof(UnkPathAI_l0fab58, field_0x1108) == 0x1108, "layout");
static_assert(__builtin_offsetof(UnkPathAI_l0fab58, field_0x13d1) == 0x13d1, "layout");
static_assert(__builtin_offsetof(UnkPathAI_l0fab58, field_0x1590) == 0x1590, "layout");
static_assert(__builtin_offsetof(UnkPathAI_l0fab58, tunable) == 0x1610, "layout");
static_assert(__builtin_offsetof(UnkPathAI_l0fab58, blocked) == 0x16e5, "layout");
static_assert(__builtin_offsetof(UnkPathAI_l0fab58, list_0x18a8) == 0x18a8, "layout");

struct UnkPathRequest_l0fab58;
struct UnkPathState_l0fab58;
bool fn_71010fb43c(UnkPathRequest_l0fab58* request, UnkPathState_l0fab58* path, u32* forward_end, u32* backward_end,
                   bool* flag);

static inline UnkNavMeshManager* NavMeshManager() {
    UnkNavMeshManager* manager = g_unk_71726a4510;
    if (!manager) {
        manager = static_cast<UnkNavMeshManager*>(AllocateObject(0x62ec8, 0x3f));
        fn_7100ebf278(manager);
        g_unk_71726a4510 = manager;
    }
    return manager;
}

// Whether path generation is blocked for now.
static inline bool PathBlocked(UnkPathAI_l0fab58* self) {
    if (self->blocked)
        return true;
    if (UnkAnimationComponent* character = self->owner->character) {
        if (fn_710117b348(character, fn_7100d0b278()))
            return true;
    }
    UnkPathAnimation_l0fab58* animation = self->owner->animation;
    if (fn_71010cc3a4(animation) == 4)
        return fn_71009745f0(reinterpret_cast<UnkEnemyMovement_9a50*>(animation)->event);
    return false;
}

// Clears the path and tells the listeners at +0x18a8.
static inline void ResetPath(UnkPathAI_l0fab58* self) {
    self->state.Reset();
    self->field_0x1108 = 0;
    fn_7100874460(self->list_0x18a8, reinterpret_cast<UnkWeakTarget**>(&self->owner));
}

// The smart link the AI asks for, or null.
static inline void* SmartLink(UnkPathAI_l0fab58* self) {
    if (!self->tunable->use_smart_links)
        return nullptr;
    auto* mesh = reinterpret_cast<UnkSmartLinkMesh_l0fab58*>(NavMeshManager()->navmesh);
    if (!mesh)
        return nullptr;
    UnkSmartLinkKey_l0fab58* key = self->vf_0x3e0();
    if (!key)
        return nullptr;
    auto* found = mesh->Find(key->key);
    return found == mesh->End() ? nullptr : found;
}

// The mesh group the owner's life component names, or null.
static inline void* Group(UnkPathAI_l0fab58* self) {
    if (UnkPathLife_l0fab58* life = self->owner->life) {
        if (UnkPathNamed_l0fab58* named = life->Named())
            return fn_7100ec1344(NavMeshManager(), &named->name);
    }
    return nullptr;
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_71010fab58(UnkPathAI_l0fab58* self) {
    if (!self->owner->movement)
        return;
    if (PathBlocked(self)) {
        self->repath = true;
        return;
    }

    ResetPath(self);

    bool flag = self->tunable->vf_0xb8();
    if (!fn_7100976588(reinterpret_cast<UnkFlagged*>(self->owner->movement)))
        self->owner->movement->vf_0x288();
    UnkPathWidths_l0fab58 widths;
    if (UnkPathMovement_l0fab58* movement = self->owner->movement)
        widths.Copy(fn_7100977b90(movement));
    // A tunable below zero leaves the component's own value.
    if (self->tunable->reach_x >= 0.0f)
        widths.x = self->tunable->reach_x;
    if (self->tunable->reach_y >= 0.0f)
        widths.y = self->tunable->reach_y;
    f32 distance = self->vf_0x3c8();
    UnkPathTunable_l0fab58* tunable = self->tunable;
    if (tunable->field_0x108 >= 0.0f)
        distance = tunable->field_0x108;
    f32 max_distance = tunable->field_0x10c >= 0.0f ? tunable->field_0x10c : distance;
    u32 field_0x110 = tunable->field_0x110;
    if (self->field_0x13c8 < 0.0f) {
        self->field_0x13d0 = true;
        self->field_0x13c8 = distance;
    }
    if (self->field_0x13cc < 0.0f) {
        self->field_0x13d1 = true;
        self->field_0x13cc = distance;
    }

    bool found;
    {
        UnkPathQuery_l0fab58 query(
            self->owner->name, self->tunable->field_0xf0, self->field_0x13d0, self->field_0x13d1, flag,
            fn_7100413fd0(reinterpret_cast<UnkSource_7100286798*>(self->tunable)), self->owner->xform,
            fn_7100977bec(reinterpret_cast<UnkFlagged*>(self->owner->movement)), widths,
            self->tunable->field_0x208, self->field_0x13c8, self->field_0x13cc, max_distance,
            self->vf_0x3d0(), self->tunable->field_0x104, SmartLink(self), Group(self), self->tunable->field_0x114,
            field_0x110, self->field_0x1590, self->tunable->field_0x218, self->tunable->field_0x228);
        u32 forward_end;
        u32 backward_end;
        bool changed = false;
        found = fn_71010fb43c(reinterpret_cast<UnkPathRequest_l0fab58*>(&query),
                                   reinterpret_cast<UnkPathState_l0fab58*>(&self->state), &forward_end, &backward_end,
                                   &changed);
        if (found) {
            self->repath = false;
            self->field_0x1138 = 0;
            u8 old_3f = self->field_0x3f;
            u8 old_48 = self->field_0x48;
            self->field_0x4c = -1;
            self->vf_0x748(&self->field_0x3f, &self->field_0x48, &self->field_0x4c, self->field_0x50);
            if (old_3f != self->field_0x3f)
                self->vf_0x790();
            if (old_48 != self->field_0x48)
                self->vf_0x798();
            if (changed) {
                if (UnkPathAnimation_l0fab58* animation = self->owner->animation)
                    animation->SetField_0xf9();
            }
        } else {
            self->repath = true;
        }
    }
    if (found) {
        if (UnkPathAnimation_l0fab58* animation = self->owner->animation)
            fn_71010c9b08(reinterpret_cast<UnkEnemyMovementFlags*>(animation));
        fn_7100874460(self->list_0x1828, reinterpret_cast<UnkWeakTarget**>(&self->owner));
    }
}
