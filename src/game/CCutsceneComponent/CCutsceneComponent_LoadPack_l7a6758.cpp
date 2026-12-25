// CCutsceneComponent's unit: when the component holds no pack yet, asks the pack manager for the one at its
// path, adopts it (and its path), then sizes the component's list and clears every per-place flag array that
// is still empty.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntVector.h"
#include "game/CCutsceneComponent.h"
#include "game/CFlockingSwarmControllerComponent.h"
#include "game/UnkPackRef_b0163.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2730.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CRntVector;

struct UnkPack_l7a6758 : UnkPackRefTarget_b0163 {
    u8 pad_0x10[0x120];
    u32 count;  // 0x130
    u8 pad_0x134[0x1dc];
    CFilePathStrId path;  // 0x310
};
static_assert(__builtin_offsetof(UnkPack_l7a6758, count) == 0x130, "layout");
static_assert(__builtin_offsetof(UnkPack_l7a6758, path) == 0x310, "layout");

struct UnkPlaceFlags_l7a6758 {
    u8 pad_0x0[8];
    CRntVector<u8> flags;  // 0x8
};

struct UnkCutscene_l7a6758 {
    u8 pad_0x0[0x58];
    CRntVector<UnkRec12_l738164> places;  // 0x58
    u8 pad_0x80[0x50];
    CRntVector<UnkElem_0x88> entries;  // 0xd0
    u8 pad_0xf8[0x58];
    CFilePathStrId path;  // 0x150
    u8 pad_0x158[0xa8];
    UnkPack_l7a6758* pack;  // 0x200
};
static_assert(__builtin_offsetof(UnkCutscene_l7a6758, entries) == 0xd0, "layout");
static_assert(__builtin_offsetof(UnkCutscene_l7a6758, path) == 0x150, "layout");
static_assert(__builtin_offsetof(UnkCutscene_l7a6758, pack) == 0x200, "layout");

static inline void Release(UnkPackRefTarget_b0163* p) {
    __atomic_fetch_sub(&p->ref_count, 1, __ATOMIC_SEQ_CST);
    if (__atomic_load_n(&p->ref_count, __ATOMIC_SEQ_CST) == 0)
        reinterpret_cast<void (*)(UnkPackRefTarget_b0163*)>(p->vtable[0x10 / 8])(p);
}

// Moves the flags to a new array of new_capacity, freeing the old one.
static inline void Reallocate(CRntVector<u8>& v, u32 new_capacity) {
    u8* p = static_cast<u8*>(v.allocator->Allocate(new_capacity, 8, v.flags));
    if (v.data) {
        __builtin_memcpy(p, v.data, v.count);
        v.allocator->Free(v.data);
    }
    v.data = p;
    v.capacity = new_capacity;
}

// Sets the flag array to n entries, zeroing new ones.
static void SetCount(CRntVector<u8>& v, u32 n) {
    if (v.count < n) {
        if (v.capacity < n)
            Reallocate(v, n);
        __builtin_memset(v.data + v.count, 0, n - v.count);
    } else if (v.count <= n) {
        return;
    }
    v.count = n;
}

// The flag at index, growing the array to reach it.
static u8& FlagAt(CRntVector<u8>& v, u32 index) {
    if (v.grow_on_access && v.count <= index) {
        u32 cap = v.capacity;
        if (cap <= index && v.step != 0) {
            u32 grown = (index / v.step + 1) * v.step;
            if (cap < grown) {
                Reallocate(v, grown);
                cap = grown;
            }
        }
        u32 n = index + 1;
        if (cap < n)
            Reallocate(v, n);
        __builtin_memset(v.data + v.count, 0, n - v.count);
        v.count = n;
    }
    return v.data[index];
}

void fn_71007a6758(UnkCutsceneComponent_b49a3* object) {
    UnkCutscene_l7a6758* self = reinterpret_cast<UnkCutscene_l7a6758*>(object);
    if (self->pack)
        return;
    u32 found;
    {
        void* manager = g_unk_7101d47330;
        CFilePathStrId path = self->path;
        found = fn_710119882c(manager, &path);
    }
    if (found)
        return;

    {
        UnkPackRef_b0163 ref = fn_7101199f08(static_cast<UnkPackManager_b0163*>(g_unk_7101d47330), self->path);
        UnkPack_l7a6758* found_pack = static_cast<UnkPack_l7a6758*>(ref.ptr);
        if (self->pack != found_pack) {
            if (found_pack)
                __atomic_fetch_add(&found_pack->ref_count, 1, __ATOMIC_SEQ_CST);
            if (self->pack)
                Release(self->pack);
            self->pack = found_pack;
        }
    }

    UnkPack_l7a6758* pack = self->pack;
    if (!pack)
        return;
    self->path = pack->path;
    u32 n = self->pack->count;
    fn_7100738164(&self->places, n);

    for (u32 i = 0; i < self->entries.count; ++i) {
        UnkPlaceFlags_l7a6758* e = reinterpret_cast<UnkPlaceFlags_l7a6758*>(&fn_71007a6b58(&self->entries, i));
        if (e->flags.count != 0)
            continue;
        e = reinterpret_cast<UnkPlaceFlags_l7a6758*>(&fn_71007a6b58(&self->entries, i));
        SetCount(e->flags, n);
        for (u32 j = 0; j < n; ++j) {
            e = reinterpret_cast<UnkPlaceFlags_l7a6758*>(&fn_71007a6b58(&self->entries, i));
            FlagAt(e->flags, j) = 0;
        }
    }
}
