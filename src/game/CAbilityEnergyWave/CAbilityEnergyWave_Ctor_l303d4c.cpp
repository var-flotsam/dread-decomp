// CAbilityEnergyWave unit: the energy wave's constructor. Builds the CAbility part, then four empty string
// ids, cleared state, three handle pairs and three sets of lists.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CAbility.h"
#include "game/CAbilityEnergyWave.h"
#include "types.h"

#include <new>

using base::global::CRntVector;
using base::global::CStrId;

struct UnkGhostAuraBase_b0040;

// Three lists and a flag.
struct UnkListSet_l303d4c {
    CRntVector<void**> slots;
    CRntVector<void*> field_0x28;
    CRntVector<void*> field_0x50;
    bool field_0x78;

    UnkListSet_l303d4c() : slots(0xf), field_0x28(0xf), field_0x50(0xf), field_0x78(false) {}
};
static_assert(sizeof(UnkListSet_l303d4c) == 0x80, "UnkListSet_l303d4c layout");

// A target handle: none yet.
struct UnkHandle_l303d4c {
    u64 field_0x0;
    s64 id;
};

struct UnkEnergyWave_l303d4c {
    void** vtable;
    u8 pad_0x8[0xd6];
    u8 field_0xde;
    u8 pad_0xdf[0x390 - 0xdf];
    CStrId field_0x390;
    CStrId field_0x398;
    CStrId field_0x3a0;
    CStrId gun_id;  // 0x3a8
    u64 field_0x3b0;
    u64 field_0x3b8;
    u64 field_0x3c0;
    f32 field_0x3c8;
    u8 pad_0x3cc[0x4];
    u64 field_0x3d0;
    f32 field_0x3d8;
    bool field_0x3dc;
    UnkHandle_l303d4c handles[3];  // 0x3e0
    UnkListSet_l303d4c set_a;  // 0x410
    UnkListSet_l303d4c set_b;  // 0x490
    UnkListSet_l303d4c set_c;  // 0x510
};
static_assert(__builtin_offsetof(UnkEnergyWave_l303d4c, field_0x390) == 0x390, "layout");
static_assert(__builtin_offsetof(UnkEnergyWave_l303d4c, handles) == 0x3e0, "layout");
static_assert(__builtin_offsetof(UnkEnergyWave_l303d4c, set_a) == 0x410, "layout");
static_assert(sizeof(UnkEnergyWave_l303d4c) == 0x590, "layout");

// An empty id, creating the pool first when there is none.
static inline void MakeEmpty(CStrId* id) {
    id->data = nullptr;
    if (!g_string_pool)
        base::global::EnsureStringPool();
    id->data = &g_string_pool->empty;
}

void fn_7100303d4c(UnkEnergyWave_l303d4c* self) {
    fn_71002f8414(reinterpret_cast<UnkGhostAuraBase_b0040*>(self));
    self->vtable = &g_unk_7101a22898[2];
    MakeEmpty(&self->field_0x390);
    MakeEmpty(&self->field_0x398);
    MakeEmpty(&self->field_0x3a0);
    MakeEmpty(&self->gun_id);
    self->field_0x3b0 = 0;
    self->field_0x3b8 = 0;
    self->field_0x3c0 = 0;
    self->field_0x3c8 = -1.0f;
    self->field_0x3d0 = 0;
    self->field_0x3d8 = 1.0f;
    self->field_0x3dc = false;
    for (int i = 0; i < 3; ++i) {
        self->handles[i].field_0x0 = 0;
        self->handles[i].id = -1;
    }
    new (&self->set_a) UnkListSet_l303d4c();
    new (&self->set_b) UnkListSet_l303d4c();
    new (&self->set_c) UnkListSet_l303d4c();
    self->field_0xde = 0;
}
