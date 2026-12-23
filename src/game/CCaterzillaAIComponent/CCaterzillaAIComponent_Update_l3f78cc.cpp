// CCaterzillaAIComponent's unit (tools/tu_map.py unit 602): the update. After the base update, unless the
// owner's +0x1b8 is in state 2: sends the pending request, runs the state-1 step, advances the spawn point's
// timer and, once it has run out, asks the spawn point (or its chain) for a free segment in front of the
// owner; when one is found the component is marked busy, told the result (fn_71003f7488) and the found
// link's actor's mode is started. Names and layouts are placeholders.
#include "base/CountedRef.h"
#include "base/ErasedValueVector.h"
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "game/CEnemyMovement.h"
#include "game/CGameLink.h"
#include "game/UnkBehaviorTree.h"
#include "game/UnkEntry_b41a1.h"
#include "game/UnkTU341.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct CActor;
struct UnkCaterzillaActor_ovb0054;
struct UnkCaterzillaMode_ovb0054;
struct UnkCaterzillaSpawn3_ovb0054;
struct UnkCaterzillaAI_l3f7034;
struct UnkCaterzillaAI_l3f7488;
struct UnkSlidleSend_b56;

// A 3D vector projected on the plane; handed to functions by value.
struct UnkPlanar_l3f78cc : CVector2D {
    explicit UnkPlanar_l3f78cc(const CVector3D& v) { fn_710007b430(this, &v); }
    UnkPlanar_l3f78cc(const UnkPlanar_l3f78cc& other) {
        x = other.x;
        y = other.y;
    }
};

struct UnkCaterzillaSpawn_l3f78cc;

void fn_7100246a94(void*, const void*);  // copy of a 0x28-byte array
void fn_71003f7034(UnkCaterzillaAI_l3f7034* self, bool first, bool second);
void fn_71003f7488(UnkCaterzillaAI_l3f7488* self, bool flag, f32 time);
void fn_71003f7e80(char* p0);
UnkCaterzillaMode_ovb0054* fn_71003f7fa0(UnkCaterzillaActor_ovb0054* actor);
bool CCaterzillaSpawnPointComponent_IsHomeLandmarkNotInLineWithDir(UnkCaterzillaSpawn3_ovb0054* self, const CVector2D* pos, u32 index, const CVector2D* dir);
bool fn_7100a16c50(UnkCaterzillaSpawn_l3f78cc* self, UnkPlanar_l3f78cc pos, UnkPlanar_l3f78cc front,
                   UnkPlanar_l3f78cc up, f32* value);
s32 fn_7100a17190(UnkCaterzillaSpawn_l3f78cc* self, UnkPlanar_l3f78cc offset, UnkPlanar_l3f78cc front,
                  UnkPlanar_l3f78cc up, f32* value);
void fn_7100a1d23c(UnkSlidleSend_b56* self);

// A copy of a spawn point's links (fn_7100246a94), freed when it goes.
struct UnkCaterzillaLinksCopy_l3f78cc {
    UnkEntry_b41a1* data;
    u32 count;
    u32 capacity;
    u8 pad_0x10[0x10];
    base::IAllocator* allocator;  // 0x20

    explicit UnkCaterzillaLinksCopy_l3f78cc(const void* other) { fn_7100246a94(this, other); }
    ~UnkCaterzillaLinksCopy_l3f78cc() {
        if (data) {
            for (u32 i = 0; i < count; ++i)
                data[i].~UnkEntry_b41a1();
            count = 0;
            allocator->Free(data);
            capacity = 0;
        }
    }

    CGameLink<CActor>* At(u32 index) {
        return reinterpret_cast<CGameLink<CActor>*>(
            fn_7100247340(reinterpret_cast<UnkCaterzillaLinks_ovb0054*>(this), index));
    }
};
static_assert(sizeof(UnkCaterzillaLinksCopy_l3f78cc) == 0x28, "links layout");

struct UnkCaterzillaSpawn_l3f78cc {
    u8 pad_0x0[0x3b8];
    s32 field_0x3b8;
    u8 pad_0x3bc[0x3d1 - 0x3bc];
    bool field_0x3d1;
    u8 pad_0x3d2[0x420 - 0x3d2];
    UnkCaterzillaSpawn_l3f78cc* next;  // 0x420
    u8 pad_0x428[0x438 - 0x428];
    u8 links[0x28];  // 0x438
    bool field_0x460;
};
static_assert(__builtin_offsetof(UnkCaterzillaSpawn_l3f78cc, field_0x460) == 0x460, "spawn layout");

struct UnkCaterzillaOwnerState_l3f78cc {
    u8 pad_0x0[0x70];
    s32 state;
};

// The movement's sub-object (+0x8e8 of the movement when it is of kind 1).
struct UnkCaterzillaMovement_l3f78cc {
    u8 pad_0x0[0x8c];
    UnkPlanar_l3f78cc offset;  // 0x8c
    u8 pad_0x94[0xa8 - 0x94];
    u8 field_0xa8;
};

struct UnkCaterzillaMover_l3f78cc {
    u8 pad_0x0[0x8e8];
    UnkCaterzillaMovement_l3f78cc movement;  // 0x8e8
};

struct UnkCaterzillaOwner_l3f78cc {
    u8 pad_0x0[0x38];
    base::math::Matrix44 xform;  // 0x38
    u8 pad_0x78[0x1b8 - 0x78];
    UnkCaterzillaOwnerState_l3f78cc* field_0x1b8;
    u8 pad_0x1c0[0x218 - 0x1c0];
    UnkCaterzillaMover_l3f78cc* field_0x218;

    CVector3D Position() const { return CVector3D{xform.m[3], xform.m[7], xform.m[11]}; }
    CVector3D Front() const {
        const base::math::Matrix44& m = fn_710002614c(&xform);
        return CVector3D{m.m[2], m.m[6], m.m[10]};
    }
    CVector3D Up() const {
        const base::math::Matrix44& m = fn_710002614c(&xform);
        return CVector3D{m.m[1], m.m[5], m.m[9]};
    }
};

struct UnkCaterzillaAI_l3f78cc {
    u8 pad_0x0[0x30];
    UnkCaterzillaOwner_l3f78cc* owner;  // 0x30
    u8 pad_0x38[0x146d8 - 0x38];
    s32 field_0x146d8;
    u8 pad_0x146dc[0x146f0 - 0x146dc];
    UnkCaterzillaSpawn_l3f78cc* spawn;  // 0x146f0
    bool busy;                          // 0x146f8
    u8 pad_0x146f9[0x14710 - 0x146f9];
    f32 delay;  // 0x14710
    f32 timer;  // 0x14714
    u8 ready;  // 0x14718
    u8 pad_0x14719[0x1471d - 0x14719];
    bool field_0x1471d;
    u8 pad_0x1471e[0x14720 - 0x1471e];
    f32 field_0x14720;

    UnkCaterzillaMovement_l3f78cc* Movement() const {
        UnkCaterzillaMover_l3f78cc* mover = owner->field_0x218;
        return fn_71010cc3a4(mover) == 1 ? &mover->movement : nullptr;
    }
};
static_assert(__builtin_offsetof(UnkCaterzillaAI_l3f78cc, field_0x14720) == 0x14720, "AI layout");

// A copy of a link (CGameLink<CActor>'s layout): an empty link given the other's handle, state and callbacks.
struct UnkLinkCopy_l3f78cc {
    void** vtable;
    ErasedValueVector callbacks;  // 0x8
    u32 state;                    // 0x30
    base::CountedRef handle;      // 0x38

    explicit UnkLinkCopy_l3f78cc(const CGameLink<CActor>& other) {
        callbacks.data = nullptr;
        callbacks.count = 0;
        callbacks.capacity = 0;
        callbacks.step = 10;
        callbacks.grow_on_access = true;
        callbacks.flags = 0xf;
        Clear(GetDefaultAllocator());
        handle.Set(other.handle.ptr);
        state = other.state;
        fn_710023b29c(&callbacks, &other.callbacks);
    }
    void Clear(base::IAllocator* allocator) {
        state = 0;
        callbacks.allocator = allocator;
        vtable = g_unk_7101a20950 + 2;
        handle.ptr = nullptr;
    }
    ~UnkLinkCopy_l3f78cc() {
        vtable = g_unk_7101a20950 + 2;
        if (base::RefCounted* p = handle.ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
        vtable = g_unk_7101a20998 + 2;
        if (callbacks.data) {
            for (u64 i = 0; i < callbacks.count; ++i) {
                ErasedValue& v = callbacks.data[i];
                if (v.type) {
                    v.type->m_destroy(&v);
                    v.type = nullptr;
                }
            }
            callbacks.count = 0;
            callbacks.allocator->Free(callbacks.data);
            callbacks.capacity = 0;
        }
    }

    CActor* Target() const {
        CGameLinkHandle<CActor>* h = static_cast<CGameLinkHandle<CActor>*>(handle.ptr);
        return h ? h->target : nullptr;
    }
};
static_assert(sizeof(UnkLinkCopy_l3f78cc) == sizeof(CGameLink<CActor>), "link layout");

// Whether the spawn point's home landmark is out of line with `dir`. The whole result word is tested here.
static inline u32 HomeLandmarkOutOfLine_l3f78cc(UnkCaterzillaSpawn_l3f78cc* spawn, UnkPlanar_l3f78cc pos,
                                                u32 index, UnkPlanar_l3f78cc dir) {
    auto check = reinterpret_cast<u32 (*)(UnkCaterzillaSpawn_l3f78cc*, const CVector2D*, u32, const CVector2D*)>(
        CCaterzillaSpawnPointComponent_IsHomeLandmarkNotInLineWithDir);
    return check(spawn, &pos, index, &dir);
}

void fn_71003f78cc(UnkCaterzillaAI_l3f78cc* self, f32 dt) {
    fn_7100369c44(reinterpret_cast<UnkSelf_7100369c44*>(self), dt);
    if (self->owner->field_0x1b8->state == 2)
        return;

    if (self->field_0x1471d) {
        UnkCaterzillaSpawn_l3f78cc* spawn = self->spawn;
        self->field_0x1471d = false;
        if (spawn)
            fn_71003f7034(reinterpret_cast<UnkCaterzillaAI_l3f7034*>(self), spawn->field_0x460,
                          spawn->field_0x3b8 == 0);
    }
    if (self->field_0x146d8 == 1)
        fn_71003f7e80(reinterpret_cast<char*>(self));
    if (self->spawn && self->spawn->field_0x3d1) {
        self->timer += dt;
        if (self->timer >= self->delay)
            self->ready = true;
    }

    UnkCaterzillaMovement_l3f78cc* movement = self->Movement();
    bool locked = fn_71010cc3a4(self->owner->field_0x218) == 1 && self->Movement()->field_0xa8;
    if (!movement)
        return;
    UnkCaterzillaSpawn_l3f78cc* spawn = self->spawn;
    if (!spawn || self->busy || !self->ready || locked)
        return;

    f32 value = self->field_0x14720;
    if (spawn->next || spawn->field_0x3d1) {
        if (fn_7100a16c50(spawn, UnkPlanar_l3f78cc(self->owner->Position()), UnkPlanar_l3f78cc(self->owner->Front()),
                          UnkPlanar_l3f78cc(self->owner->Up()), &value)) {
            self->busy = true;
            UnkCaterzillaSpawn_l3f78cc* current = self->spawn;
            if (current->next)
                fn_71003f7488(reinterpret_cast<UnkCaterzillaAI_l3f7488*>(self), current->next->field_0x3b8 == 0, value);
            else
                fn_71003f7488(reinterpret_cast<UnkCaterzillaAI_l3f7488*>(self), current->field_0x3b8 == 0, value);
        }
        return;
    }

    s32 index = fn_7100a17190(spawn, movement->offset, UnkPlanar_l3f78cc(self->owner->Front()),
                              UnkPlanar_l3f78cc(self->owner->Up()), &value);
    if (index == -1)
        return;
    self->busy = true;
    u32 blocked = HomeLandmarkOutOfLine_l3f78cc(self->spawn, UnkPlanar_l3f78cc(self->owner->Position()), index,
                                                UnkPlanar_l3f78cc(self->owner->Front()));
    fn_71003f7488(reinterpret_cast<UnkCaterzillaAI_l3f7488*>(self), blocked == 0, value);

    UnkLinkCopy_l3f78cc link(*UnkCaterzillaLinksCopy_l3f78cc(self->spawn->links).At(index));
    if (link.state == 1) {
        {
            UnkRefPtr ref = fn_710023b580(&link.callbacks);
            fn_7100234f78(&link.handle, reinterpret_cast<const base::CountedRef*>(&ref));
        }
        link.state = 2;
    }
    if (UnkCaterzillaMode_ovb0054* mode = fn_71003f7fa0(reinterpret_cast<UnkCaterzillaActor_ovb0054*>(link.Target())))
        fn_7100a1d23c(reinterpret_cast<UnkSlidleSend_b56*>(mode));
}
