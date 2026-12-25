// Unit 2566 (CMinimapManager): applies the saved broken tiles of the current area's blackboard section to the
// map's regions: names a kind's shape after its region, and moves each listed tile that isn't there yet over from
// the region's own tiles.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "../../game_aca57c/UnkBufferString.h"
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CBlackboard.h"
#include "game/UnkBufferStringPool.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkItemProperties.h"
#include "game/UnkTU2566.h"
#include "game/UnkTU57.h"
#include "types.h"

namespace unk_static_init {
struct UnkEnumType;
}
using base::global::CRntString;
using base::global::CRntVector;
using base::global::CStrId;
using unk_static_init::UnkEnumType;

extern UnkPropertyEx<> g_unk_7172711588;  // MINIMAP_TILES
extern UnkEnumType g_unk_71727122c0;      // its value type

// As src/game/UnkTU2566/UnkTU2566_SetKind_le98090.cpp defines them.
struct UnkValue_le98090 {
    f32 x;
    f32 y;
    f32 z;
};

struct UnkEntry_le98090 {
    u64 field_0x0[6];
    u32 kind;                // 0x30
    UnkValue_le98090 value;  // 0x34
    u64 field_0x40[2];

    UnkEntry_le98090() {
        __builtin_memset(this, 0, sizeof(*this));
        fn_7100ea9dcc(this);
    }
};
static_assert(sizeof(UnkEntry_le98090) == 0x50, "UnkEntry_le98090 layout");

struct UnkEntryTable_le98090 {
    UnkEntry_le98090* values;  // 0x0
    u32* keys;                 // 0x8
    u32 count;                 // 0x10
    u32 capacity;              // 0x14
    u32 step;                  // 0x18

    UnkEntry_le98090* Find(u32 key) {
        for (u64 i = 0; i < count; ++i)
            if (keys[i] == key)
                return &values[i];
        return values + count;
    }
};
// As src/game/UnkTU2566/UnkTU2566_Records_ovo0313.cpp defines them.
struct UnkIdRecordTable_o0313;
struct UnkIdRecord_o0313;
UnkIdRecord_o0313* fn_7100e98348(UnkIdRecordTable_o0313* self, UnkIdRecord_o0313* it);
void fn_7100eb3c08(void* self, u32 capacity);

// A tile of a region: an id, its box and a state.
struct UnkTile_le91414 {
    CStrId id;
    u32 field_0x8;
    u32 field_0xc;
    u32 field_0x10;
    u32 field_0x14;
    u32 state;  // 0x18

    UnkTile_le91414(const UnkTile_le91414& other)
        : id(other.id), field_0x8(other.field_0x8), field_0xc(other.field_0xc), field_0x10(other.field_0x10),
          field_0x14(other.field_0x14), state(other.state) {}
};
static_assert(sizeof(UnkTile_le91414) == 0x20, "UnkTile_le91414 layout");

// Tiles by their number.
struct UnkTileMap_le91414 {
    UnkTile_le91414* values;
    u32* keys;
    u32 count;
    u32 capacity;
    u32 step;
    u32 flags;
    base::IAllocator* allocator;

    UnkTile_le91414* End() { return &values[count]; }
    UnkTile_le91414* Find(u64 key) {
        for (u64 i = 0; i < count; ++i)
            if (keys[i] == key)
                return values + i;
        return values + count;
    }
    // Appends a copy of `tile` under `key`; returns the new last one.
    UnkTile_le91414* Add(u32 key, const UnkTile_le91414& tile) {
        if (count == capacity)
            fn_7100eb3c08(this, step + count);
        keys[count] = key;
        new (&values[count]) UnkTile_le91414(tile);
        u32 n = ++count;
        return n != 0 ? &values[n] - 1 : values;
    }
};

// The tiles of one kind: an UnkEntry_le98090 with its tiles written out.
struct UnkShape_le91414 {
    CStrId name;
    UnkTileMap_le91414 tiles;  // 0x8
};

struct UnkRegion_le91414 {
    UnkEntryTable_le98090 shapes;  // by kind
    u8 unk_0x20[0x20];
    UnkTileMap_le91414 tiles;  // 0x40
    u8 unk_0x68[0x20];
    bool field_0x88;
    u8 unk_0x89[0x7];
};
static_assert(sizeof(UnkRegion_le91414) == 0x90, "UnkRegion_le91414 layout");

struct UnkRegionMap_le91414 {
    UnkRegion_le91414* values;
    CStrId* keys;
    u32 count;

    u64 IndexOf(const CStrId& key) const {
        for (u64 i = 0; i < count; ++i)
            if (keys[i] == key)
                return i;
        return count;
    }
};

struct UnkMinimapOwner_le91414 {
    u8 unk_0x0[0x110];
    CStrId area;  // 0x110
    u8 unk_0x118[0xd643b8 - 0x118];
    UnkRegionMap_le91414 regions;
};
static_assert(__builtin_offsetof(UnkMinimapOwner_le91414, regions) == 0xd643b8, "layout");

// A saved tile: its shape's kind and its state.
struct UnkSavedTile_le91414 {
    u64 field_0x0;
    u32 kind;
    u32 state;
};

struct UnkSavedTiles_le91414 : CRntVector<UnkSavedTile_le91414> {
    ~UnkSavedTiles_le91414() { Free(); }
};

// The saved tiles of each region, by its id.
struct UnkSavedRegions_le91414 {
    UnkSavedTiles_le91414* values;
    CStrId* keys;
    u32 count;
};

// An iterator over the saved regions: it refers to an id and its tiles (state 2) or holds a copy (state 1).
struct UnkSavedRegionIter_le91414 {
    struct Value {
        CStrId index;
        UnkSavedTiles_le91414 element;
    };
    union {
        Value value;
        struct {
            CStrId* index;
            UnkSavedTiles_le91414* element;
        } ref;
    };
    s32 state;

    UnkSavedRegionIter_le91414(CStrId* index, UnkSavedTiles_le91414* element) {
        state = 2;
        ref.index = index;
        ref.element = element;
    }
    ~UnkSavedRegionIter_le91414() {
        if (state == 1) {
            value.~Value();
        } else if (state != 2) {
            return;
        }
        state = 0;
    }
    CStrId& Index() { return state == 2 ? *ref.index : value.index; }
    UnkSavedTiles_le91414& Element() { return state == 2 ? *ref.element : value.element; }
    void operator++() {
        ++ref.index;
        ++ref.element;
    }
};

struct UnkSectionValues_le91414 {
    base::reflection::UnkReflValue* values;
    u64* ids;
    u32 count;

    base::reflection::UnkReflValue* Find(const u64& id) {
        for (u64 i = 0; i < count; ++i)
            if (ids[i] == id)
                return &values[i];
        return &values[count];
    }
};

static inline const CGameBBPropID& TilesQualifiedId() {
    CGameBBPropID& qid = ItemQualifiedId(g_unk_7172711588);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(g_unk_7172711588), CStrId::Empty());
    return qid;
}

// The id's text as a string (counted as a read).
static inline const CRntString& TextOf(const CStrId& id) {
    ++id.data->reads;
    return id.data->string;
}

void fn_7100e91414(UnkMinimapOwner_le91414* self) {
    UnkGameManager* manager = g_unk_7101d47310;
    CBlackboard* blackboard = &manager->field_0x968;
    CStrId section_id = fn_7100dfbda4(manager, self->area);
    const CGameBBPropID& qid = TilesQualifiedId();
    CBlackboard::CSection* section = fn_7101047270(blackboard, section_id);
    if (!section)
        return;
    UnkSectionValues_le91414* values = reinterpret_cast<UnkSectionValues_le91414*>(&section->data.properties);
    base::reflection::UnkReflValue* v = values->Find(*reinterpret_cast<const u64*>(&qid.id));
    if (v == &values->values[values->count] || !v->type)
        return;
    void* p = v->by_reference == 1 || v->type->m_size > 8 ? v->data : v;
    bool ok = fn_710009d50c(reinterpret_cast<const base::reflection::CType*>(v->type),
                            reinterpret_cast<const base::reflection::CType*>(&g_unk_71727122c0));
    UnkSavedRegions_le91414* saved = ok ? static_cast<UnkSavedRegions_le91414*>(p) : nullptr;
    if (!saved)
        return;

    for (UnkSavedRegionIter_le91414 it(saved->keys, saved->values); it.ref.index != saved->keys + saved->count; ++it) {
        u64 index = self->regions.IndexOf(it.Index());
        UnkRegion_le91414* regions = self->regions.values;
        UnkEntryTable_le98090& shapes = regions[index].shapes;
        for (u64 i = 0; i < it.Element().count; ++i) {
            UnkRegion_le91414& region = regions[index];
            const CStrId& region_id = it.Index();
            const UnkSavedTile_le91414& tile = it.Element().data[i];
            UnkShape_le91414* shape = fn_7100e98090(&shapes, tile.kind);
            if (shape->name.data == &g_string_pool->empty) {
                const CRntString& region_name = TextOf(region_id);
                UnkBufferString<0x80, g_unk_7101a1b750> name;
                CRntString_Assign(name.Str(), &region_name);
                CRntString_AppendCString(name.Str(), "_");
                fn_710007f634(name.Str(), tile.kind);
                shape->name.ReleaseAndTake(CStrId(*name.Str(), true));
            }
            u32 state = tile.state;
            if (state == 0 && !region.field_0x88)
                continue;
            UnkTile_le91414* target = shape->tiles.Find(i);
            if (target == shape->tiles.End()) {
                UnkTile_le91414* own = region.tiles.Find(i);
                if (own != region.tiles.End()) {
                    target = shape->tiles.Add(i, *own);
                    fn_7100e98348(reinterpret_cast<UnkIdRecordTable_o0313*>(&region.tiles),
                                  reinterpret_cast<UnkIdRecord_o0313*>(own));
                }
            }
            if (target != shape->tiles.End() && state != target->state)
                target->state = state;
        }
    }
}
