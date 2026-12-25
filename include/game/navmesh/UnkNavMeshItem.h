#pragma once

// A navigation-mesh item of unit 372 (tools/tu_map.py), as src/game/navmesh/UnkNavMeshItem.cpp builds
// it and src/game/UnkTU372/UnkTU372_Move_l2b3114.cpp moves it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkLinkList;

// An entry of the item's list (0x18 bytes): a key, a weak reference to what it names and a value.
struct UnkNavMeshItemEntry {
    base::global::CStrId key;
    WeakHandle* handle;
    u32 value;

    UnkNavMeshItemEntry(const UnkNavMeshItemEntry& other) : key(other.key) {
        handle = nullptr;
        AssignRef(&handle, other.handle);
        value = other.value;
    }
};
static_assert(sizeof(UnkNavMeshItemEntry) == 0x18, "UnkNavMeshItemEntry layout");

struct UnkNavMeshItemElem {
    u8 unk_0x0[8];
};

struct UnkNavMeshItem {
    u64 field_0x0;
    base::global::CStrId field_0x8;
    s32 field_0x10;
    u8 pad_0x14[4];
    u8 field_0x18[0xb0];  // built by fn_710002f4e4
    base::global::CRntVector<UnkNavMeshItemElem> field_0xc8;
    base::global::CRntVector<UnkNavMeshItemElem> field_0xf0;
    u32 field_0x118;
    u32 field_0x11c;
    u32 field_0x120;
    u32 count;  // +0x124
    UnkNavMeshItemEntry entries[8];  // +0x128
    u16 field_0x1e8;
    u8 field_0x1ea;
    u8 pad_0x1eb;
    u16 field_0x1ec;
    u8 field_0x1ee;
    u8 pad_0x1ef;
    UnkLinkList* field_0x1f0;
    UnkNavMeshItem* field_0x1f8;  // the callback's object
    u32 (*field_0x200)(UnkNavMeshItem* self, void* event);
};
static_assert(__builtin_offsetof(UnkNavMeshItem, field_0x1e8) == 0x1e8, "UnkNavMeshItem placeholder layout");
static_assert(__builtin_offsetof(UnkNavMeshItem, field_0x200) == 0x200, "UnkNavMeshItem placeholder layout");

u32 fn_71002b44fc(UnkNavMeshItem* self, void* event);
