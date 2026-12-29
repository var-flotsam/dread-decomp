#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCloneRecords.h"
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/UnkTU1115.h"
#include "types.h"

// The registry keyed tables: records (or u32 keys) with a bucket array beside them.
struct UnkTable_b0255 {
    void* data;     // 0x0
    void* buckets;  // 0x8
    u32 count;      // 0x10
    u32 field_0x14;
    u32 field_0x18;
    u32 field_0x1c;
    base::IAllocator* allocator;  // 0x20
};

struct UnkRegistry_b0255;

// An object of the registry: an id, a name, the graph ids it knows and the names it answers to.
struct UnkRegObj_b0255 {
    void* vtable;                        // 0x0
    u32 id;                              // 0x8
    u32 field_0xc;                       // 0xc
    base::global::CStrId name;           // 0x10
    base::global::CRntVector<u32> ids;            // 0x18
    base::global::CRntVector<u64> names_storage;  // 0x40, a base::UnkStrIdVec
    UnkRegistry_b0255* registry;         // 0x68

    UnkRegObj_b0255(UnkRegistry_b0255* owner, const base::global::CStrId& name, u32 id, u32 field_0xc)
        : vtable(reinterpret_cast<char*>(g_unk_7101a6b7f8) + 0x10), id(id), field_0xc(field_0xc),
          name(name), ids(0xf), names_storage(0xf), registry(owner) {}

    base::UnkStrIdVec& names() { return *reinterpret_cast<base::UnkStrIdVec*>(&names_storage); }
};
static_assert(__builtin_offsetof(UnkRegObj_b0255, registry) == 0x68, "layout");

// Parallel arrays of objects (as words) and their u32 ids.
// values: 0x0
// keys: 0x8
// count: 0x10
// capacity: 0x14
// step: 0x18
// flags: 0x1c
// allocator: 0x20
using UnkPairVec_b0255 = base::global::CRntSmallDictionary<u32, u64>;

struct UnkRegistry_b0255 {
    void* vtable;                               // 0x0
    base::global::CStrId name;                  // 0x8
    u8 field_0x10;                              // 0x10
    UnkTable_b0255 records;                     // 0x18
    UnkPairVec_b0255 index;                     // 0x40
    base::global::CRntVector<UnkRegObj_b0255*> objects;  // 0x68
    u64 field_0x90;                             // 0x90
    base::global::CRntVector<u32> field_0x98;            // 0x98
    u32 field_0xc0;                             // 0xc0
    u32 field_0xc4;                             // 0xc4
    void* graph;                                // 0xc8
};
static_assert(__builtin_offsetof(UnkRegistry_b0255, graph) == 0xc8, "layout");
