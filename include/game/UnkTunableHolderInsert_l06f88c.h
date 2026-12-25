#pragma once

// Unit 2661 (CCutscene::CTunableCutscene): the 0x30-byte polymorphic holder kept in an engine array, as the
// array's reflected insertions (fn_710106f88c, fn_710106fb74) copy and move it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "game/UnkTU2661.h"
#include "types.h"

struct UnkTunableHolder_l06f88c;
struct UnkTunableHolderVtable_l06f88c {
    void (*dtor)(UnkTunableHolder_l06f88c* self);
};

struct UnkTunableHolderBase_l06f88c {
    const UnkTunableHolderVtable_l06f88c* vtable;
};

// The holder's own members: 35 bytes of plain data, copied without the padding after them.
struct UnkTunableData_l06f88c {
    u64 field_0x0;
    u64 field_0x8;
    u64 field_0x10;
    u64 field_0x18;
    u8 field_0x20[3];

    UnkTunableData_l06f88c(const UnkTunableData_l06f88c& other) = default;
};

// A 0x30-byte element with a virtual destructor (vtable g_unk_7101cac988) and plain data after it.
struct UnkTunableHolder_l06f88c : UnkTunableHolderBase_l06f88c, UnkTunableData_l06f88c {
    UnkTunableHolder_l06f88c(const UnkTunableHolder_l06f88c& other)
        : UnkTunableHolderBase_l06f88c{reinterpret_cast<const UnkTunableHolderVtable_l06f88c*>(g_unk_7101cac988 + 2)},
          UnkTunableData_l06f88c(other) {}
    UnkTunableHolder_l06f88c(UnkTunableHolder_l06f88c&& other)
        : UnkTunableHolderBase_l06f88c{reinterpret_cast<const UnkTunableHolderVtable_l06f88c*>(g_unk_7101cac988 + 2)},
          UnkTunableData_l06f88c(other) {}
    ~UnkTunableHolder_l06f88c() { vtable->dtor(this); }
};
static_assert(sizeof(UnkTunableHolder_l06f88c) == 0x30, "holder size");

using UnkTunableHolders_l06f88c = base::global::CRntVector<UnkTunableHolder_l06f88c>;

// Allocates new_capacity holders and moves the holders over, freeing the old array.
inline UnkTunableHolder_l06f88c* MoveHoldersTo(UnkTunableHolders_l06f88c* v, u32 new_capacity) {
    using Holder = UnkTunableHolder_l06f88c;
    Holder* p = static_cast<Holder*>(v->allocator->Allocate((u64)new_capacity * sizeof(Holder), 8, v->flags));
    if (Holder* src = v->data) {
        Holder* dst = p;
        for (u32 i = 0; i < v->count; ++i, ++dst, ++src) {
            new (dst) Holder(static_cast<Holder&&>(*src));
            src->~Holder();
        }
        v->allocator->Free(v->data);
    }
    return p;
}
