// Unit 2573 (no reliable name): applies an attack to an actor, remembers (actor, result) pairs it already hit, and
// starts the explosion effect and notifies the listener for the kind of hit. Names and layouts are placeholders.
#include <math.h>

#include "base/CountedRef.h"
#include "base/global/CRntVector.h"
#include "game/CAbilityEnergyWave.h"
#include "game/UnkTU2523.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkRefEntry_b0258b {
    base::CountedRef handle;
    u32 value;
};

void fn_7100ecf4c8(base::global::CRntVector<UnkRefEntry_b0258b>* self, u32 n);

struct UnkAttackData_b0258e;
struct UnkHitActor_b0258e;
s32 fn_7100ecdf00(UnkAttackData_b0258e* a, UnkHitActor_b0258e* actor, void*, const u32* pos, const u32* dir, u8* out);

struct UnkShotManager_ed64dc;
void CShotManager_StartExplosionEffect(UnkShotManager_ed64dc* self, const void* a, const void* b, const void* c,
                                       u32 type, u32, u32 variant);

struct UnkLife_lece124 {
    u8 pad_0x0[0x70];
    s32 state;  // 0x70
};

struct UnkActor_lece124 {
    u8 pad_0x0[0x1b8];
    UnkLife_lece124* life;  // 0x1b8
    u8 pad_0x1c0[0x80];
    void* field_0x240;
};

struct UnkAttack_lece124;

struct UnkListener_lece124 {
    typedef void (*Notify)(UnkListener_lece124*, u32, const u32*, UnkActor_lece124*, UnkAttack_lece124*);
    Notify Slot(u32 offset) { return (*reinterpret_cast<Notify**>(this))[offset / 8]; }
};

struct UnkListenerLink_lece124 {
    u8 pad_0x0[0x10];
    UnkListener_lece124* listener;  // 0x10
};

struct UnkAttack_lece124 {
    u8 pad_0x0[0x8];
    u32 field_0x8;
    u32 field_0xc;
    u8 pad_0x10[0x10];
    u32 flags;  // 0x20
    u8 pad_0x24[0x18];
    u32 pos[3];  // 0x3c
    u8 pad_0x48[0x20];
    UnkListenerLink_lece124* link;  // 0x68
    u8 pad_0x70[0x48];
    f32 dir_x;  // 0xb8
    f32 dir_y;  // 0xbc
    u8 pad_0xc0[0x60];
    base::global::CRntVector<UnkRefEntry_b0258b> hits;  // 0x120

    void StartExplosion(f32 angle, u32 variant) {
        u32 at[3];
        at[0] = pos[0];
        at[1] = pos[1];
        at[2] = pos[2];
        f32 rot[3] = {0.0f, 0.0f, angle};
        f32 scale[3] = {1.0f, 1.0f, 1.0f};
        CShotManager_StartExplosionEffect(static_cast<UnkShotManager_ed64dc*>(g_unk_71726af0b0), at, rot, scale,
                                          field_0x8, field_0xc, variant);
    }
    UnkListener_lece124* Listener() { return link ? link->listener : nullptr; }
};
static_assert(__builtin_offsetof(UnkAttack_lece124, hits) == 0x120, "layout");

void fn_7100ece654(UnkAttack_lece124* self, UnkActor_lece124* actor, void* arg);

void fn_7100ece124(UnkAttack_lece124* self, UnkActor_lece124* actor, const u32* pos, const u32* dir, void* arg,
                   s32* out) {
    UnkLife_lece124* life;
    u8 fresh = !(actor->field_0x240 && (life = actor->life) && life->state == 2);
    s32 result = fn_7100ecdf00(reinterpret_cast<UnkAttackData_b0258e*>(self),
                               reinterpret_cast<UnkHitActor_b0258e*>(actor), const_cast<u32*>(pos), pos, dir, &fresh);
    if (result == 0xb)
        *out = 1;
    s32 done = *out;
    if (result == 1 || !done)
        fn_7100ece654(self, actor, arg);
    if (!fresh)
        return;

    for (UnkRefEntry_b0258b* e = self->hits.begin(); e != self->hits.end(); ++e) {
        WeakHandle* h = reinterpret_cast<WeakHandle*>(e->handle.ptr);
        if ((h ? reinterpret_cast<UnkActor_lece124*>(h->target) : nullptr) == actor && (s32)e->value == result) {
            fresh = 0;
            break;
        }
    }
    if (!fresh)
        return;

    base::RefCounted* handle =
        reinterpret_cast<base::RefCounted*>(fn_7100d78378(reinterpret_cast<UnkWeakTarget*>(actor)));
    if (handle)
        ++handle->ref_count;
    base::global::CRntVector<UnkRefEntry_b0258b>& hits = self->hits;
    u32 n = hits.count;
    u32 capacity = hits.capacity;
    if (capacity <= n && hits.step != 0)
        capacity = (n / hits.step + 1) * hits.step;
    if ((s32)n >= (s32)capacity)
        for (;;) {
        }
    fn_7100ecf4c8(&hits, capacity);
    UnkRefEntry_b0258b* entry = &hits.data[hits.count];
    entry->handle.ptr = nullptr;
    entry->handle.Set(handle);
    entry->value = result;
    ++hits.count;
    if (handle && --handle->ref_count == 0)
        handle->Delete();

    f32 angle = atan2f(self->dir_y, self->dir_x) + 1.5707964f;
    if (angle < 0.0f)
        angle += 6.2831855f;

    UnkListener_lece124* listener;
    if (result == 1) {
        self->StartExplosion(angle, (self->flags & 0x8000000) ? 2 : self->field_0xc == 1);
        if ((listener = self->Listener()))
            listener->Slot(0x160)(listener, self->flags, self->pos, actor, self);
        return;
    }
    switch (result) {
    case 7:
        self->StartExplosion(angle, (self->flags & 0x8000000) ? 2 : self->field_0xc == 1);
        if ((listener = self->Listener()))
            listener->Slot(0x160)(listener, self->flags, self->pos, actor, self);
        break;
    case 2:
    case 8:
        self->StartExplosion(angle, (self->flags & 0x8000000) ? 2 : 4);
        if ((listener = self->Listener()))
            listener->Slot(0x168)(listener, self->flags, self->pos, actor, self);
        break;
    case 6:
        self->StartExplosion(angle, (self->flags & 0x8000000) ? 2 : 4);
        if ((listener = self->Listener()))
            listener->Slot(0x170)(listener, self->flags, self->pos, actor, self);
        break;
    case 12:
        self->StartExplosion(angle, 3);
        break;
    default:
        self->StartExplosion(angle, (self->flags & 0x8000000) ? 2 : self->field_0xc == 1);
        listener = self->Listener();
        if (result == 0xb) {
            if (listener)
                listener->Slot(0x160)(listener, self->flags, self->pos, actor, nullptr);
        } else {
            if (listener)
                listener->Slot(0x178)(listener, self->flags, self->pos, actor, self);
        }
        break;
    }
}
