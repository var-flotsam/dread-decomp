// UnkTU2566 (the minimap's unit): rebuilds the map's breakable tiles from the scenario's MINIMAP_TILES property:
// for each tile group a cell with the boxes of its tiles, by kind once broken (or when the group's husks are
// fake), and the bounds of them all.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_aca57c/UnkBufferString.h"
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CBlackboard.h"
#include "game/CBreakableTileGroupComponent.h"
#include "game/CLogicShapeComponent.h"
#include "game/UnkBufferStringPool.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkItemProperties.h"
#include "game/UnkMinimapRect.h"
#include "game/UnkTU2566.h"
#include "game/UnkTU2567.h"
#include "game/UnkTU57.h"
#include "game/UnkTU782.h"
#include "types.h"

using base::global::CRntVector;
using base::global::CStrId;
using unk_static_init::UnkEnumType;

extern UnkPropertyEx<> g_unk_7172711588;  // "MINIMAP_TILES"
extern UnkEnumType g_unk_71727122c0;      // the type of the tile states below
extern const f32 g_unk_710164ba70;        // the tile size

void fn_7100eb7700(void* item, bool shown, bool a, u32 b);

// The text of an id, counting the read.
static inline const base::global::CRntString& TextOf(const CStrId& id) {
    ++id.data->reads;
    return id.data->string;
}

// A tile's name while it is put together, starting from its group's.
struct UnkTileName_le9748c : UnkBufferString<0x80, g_unk_7101a1b750> {
    explicit UnkTileName_le9748c(const base::global::CRntString& group) { CRntString_Assign(Str(), &group); }
};

// A tile box: the tile's name, its box and state (0x20 bytes).
struct UnkTileBox_le9748c {
    CStrId name;
    UnkMinimapRect box;  // 0x8
    u32 state;           // 0x18
};

// The tile boxes under their index in the group.
struct UnkTileBoxes_le9748c {
    UnkTileBox_le9748c* values;
    u32* keys;
    u32 count;
    u32 capacity;
    u32 step;
    u32 flags;
    base::IAllocator* allocator;
};
static_assert(sizeof(UnkTileBoxes_le9748c) == 0x28, "layout");

// The broken tiles of one kind (0x50 bytes): their group's name, boxes and bounds.
struct UnkTileKind_le9748c {
    CStrId name;
    UnkTileBoxes_le9748c tiles;  // 0x8
    u32 kind;                    // 0x30
    f32 color[3];
    UnkMinimapRect bounds;  // 0x40
};
static_assert(sizeof(UnkTileKind_le9748c) == 0x50, "layout");

struct UnkTileKinds_le9748c {
    UnkTileKind_le9748c* values;
    u32* keys;
    u32 count;
    u32 capacity;
    u32 step;
    u32 flags;
    base::IAllocator* allocator;

    UnkTileKind_le9748c* begin() { return values; }
    // Formed as an integer: the original tests the records' size in bytes for emptiness, and compares addresses.
    UnkTileKind_le9748c* end() {
        return reinterpret_cast<UnkTileKind_le9748c*>(reinterpret_cast<u64>(values) +
                                                      count * sizeof(UnkTileKind_le9748c));
    }
};

// A tile group's cell (0x90 bytes).
struct UnkTileCell_le9748c {
    UnkTileKinds_le9748c kinds;
    UnkMinimapRect bounds;      // 0x28
    UnkTileKind_le9748c whole;  // 0x38: the tiles still in place
    bool fake_husks;            // 0x88
};
static_assert(sizeof(UnkTileCell_le9748c) == 0x90, "layout");

// The callees' views of these.
struct UnkGroupTable_b0200;
void fn_7100eb3648(UnkGroupTable_b0200* self);
struct UnkMmCell_b0199;
struct UnkMmCellList_b0199;
UnkMmCell_b0199* fn_7100e97f8c(UnkMmCellList_b0199* self, const CStrId* key);
struct UnkEntryTable_le98090;
struct UnkMmBounds_b0199;
struct UnkMmBoundsList_b0199;
UnkMmBounds_b0199* fn_7100e98228(UnkMmBoundsList_b0199* self, const u32* key);

static inline UnkTileBox_le9748c* AddBox(UnkTileBoxes_le9748c* boxes, const u32& index) {
    return reinterpret_cast<UnkTileBox_le9748c*>(
        fn_7100e98228(reinterpret_cast<UnkMmBoundsList_b0199*>(boxes), &index));
}

// CBreakableTileGroupComponent::SMinimapTileState.
struct UnkTileState_le9748c {
    f32 x;
    f32 y;
    u32 kind;
    u32 state;
};

// CBreakableTileGroupComponent::TMinimapTileStates: each group's tile states by its id.
struct UnkTileStates_le9748c {
    CRntVector<UnkTileState_le9748c>* values;
    CStrId* keys;
    u32 count;
};

// An iterator over them: it refers to an id and its tiles (state 2) or holds a copy (state 1).
struct UnkTileStatesIter_le9748c {
    struct Entry {
        CStrId id;
        CRntVector<UnkTileState_le9748c> tiles;

        ~Entry() { tiles.Free(); }
    };
    union {
        Entry value;
        struct {
            CStrId* id;
            CRntVector<UnkTileState_le9748c>* tiles;
        } ref;
    };
    u32 state;

    UnkTileStatesIter_le9748c(CStrId* id, CRntVector<UnkTileState_le9748c>* tiles) {
        state = 2;
        ref.id = id;
        ref.tiles = tiles;
    }
    ~UnkTileStatesIter_le9748c() {
        if (state == 1) {
            value.~Entry();
        } else if (state != 2) {
            return;
        }
        state = 0;
    }
    CStrId& Id() { return state == 2 ? *ref.id : value.id; }
    CRntVector<UnkTileState_le9748c>& Tiles() { return state == 2 ? *ref.tiles : value.tiles; }
    void operator++() {
        ++ref.id;
        ++ref.tiles;
    }
};

struct UnkSectionValues_le9748c {
    base::reflection::UnkReflValue* values;
    CStrId* ids;
    u32 count;

    base::reflection::UnkReflValue* Find(const CStrId& id) {
        for (u64 i = 0; i < count; ++i)
            if (ids[i].data == id.data)
                return &values[i];
        return &values[count];
    }
};

// A record of the pooled set at +0xd64210: up to four parts, built in order as they are asked for.
struct UnkTileRecordPart_le9748c {
    u8 data[0x578];
};
struct UnkTileRecord_le9748c {
    base::global::StringPoolEntry* key;
    u32 part_count;
    UnkTileRecordPart_le9748c parts[4];  // 0xc
    u8 pad_0x15ec[0xc];
    UnkTileRecord_le9748c* next;  // 0x15f8
};
static_assert(__builtin_offsetof(UnkTileRecord_le9748c, next) == 0x15f8, "layout");

struct UnkTileRecords_le9748c {
    void* buckets;
    u32 bucket_count;  // 0x8
    u32 modulus;       // 0xc

    // The part at `index` of the record under `id`, or null.
    UnkTileRecordPart_le9748c* Part(const CStrId& id, u32 index) {
        if (bucket_count) {
            const u32 bucket = id.data->Hash() % modulus;
            if (bucket < bucket_count) {
                UnkTileRecord_le9748c* record = *reinterpret_cast<UnkTileRecord_le9748c**>(
                    fn_7100eb3814(reinterpret_cast<UnkRecordBuckets*>(this), bucket));
                for (; record; record = record->next) {
                    if (record->key != id.data)
                        continue;
                    if (index + 1 > record->part_count) {
                        for (u32 i = record->part_count; i < index + 1; ++i)
                            fn_7100eb7680(&record->parts[i]);
                        record->part_count = index + 1;
                    }
                    return &record->parts[index];
                }
            }
        }
        return nullptr;
    }
};

// This function's own view of the owner.
struct UnkMinimapOwner_le9748c {
    u8 pad_0x0[0x110];
    CStrId area;  // 0x110
    u8 pad_0x118[0xd64210 - 0x118];
    UnkTileRecords_le9748c records;  // 0xd64210
    u8 pad_0xd64220[0xd643b8 - 0xd64220];
    u8 cells[0x28];  // 0xd643b8
};
static_assert(__builtin_offsetof(UnkMinimapOwner_le9748c, records) == 0xd64210, "layout");
static_assert(__builtin_offsetof(UnkMinimapOwner_le9748c, cells) == 0xd643b8, "layout");

static inline f32 Min(f32 a, f32 b) { return a < b ? a : b; }
static inline f32 Max(f32 a, f32 b) { return a > b ? a : b; }

// Grows a rectangle to take in another one.
static inline void TakeIn(UnkMinimapRect& bounds, const UnkMinimapRect& box) {
    const f32 min_x = Min(bounds.min_x, box.min_x);
    const f32 min_y = Min(bounds.min_y, box.min_y);
    bounds.min_x = min_x;
    bounds.min_y = min_y;
    bounds.max_x = Max(bounds.max_x, box.max_x);
    bounds.max_y = Max(bounds.max_y, box.max_y);
}

// The same, for the bounds of a kind: each corner is worked out whole before it is stored.
static inline void TakeInBounds(UnkMinimapRect& bounds, const UnkMinimapRect& other) {
    const f32 min_x = Min(bounds.min_x, other.min_x);
    const f32 min_y = Min(bounds.min_y, other.min_y);
    bounds.min_x = min_x;
    bounds.min_y = min_y;
    const f32 max_x = Max(bounds.max_x, other.max_x);
    const f32 max_y = Max(bounds.max_y, other.max_y);
    bounds.max_x = max_x;
    bounds.max_y = max_y;
}

static inline const CGameBBPropID& TilesQualifiedId() {
    CGameBBPropID& qid = ItemQualifiedId(g_unk_7172711588);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(g_unk_7172711588), CStrId::Empty());
    return qid;
}

// The tile states the section holds under the property, or null.
static inline UnkTileStates_le9748c* TileStates(CBlackboard::CSection* section, const CGameBBPropID& qid) {
    UnkSectionValues_le9748c* values = reinterpret_cast<UnkSectionValues_le9748c*>(&section->data.properties);
    base::reflection::UnkReflValue* v = values->Find(reinterpret_cast<const CStrId&>(qid.id));
    if (v == &values->values[values->count] || !v->type)
        return nullptr;
    void* p = v->by_reference == 1 || v->type->m_size > 8 ? v->data : v;
    const bool ok = fn_710009d50c(v->type, reinterpret_cast<const base::reflection::CType*>(&g_unk_71727122c0));
    return ok ? static_cast<UnkTileStates_le9748c*>(p) : nullptr;
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_7100e9748c(UnkMinimapOwner_le9748c* self) {
    void* cells = self->cells;
    fn_7100eb3648(static_cast<UnkGroupTable_b0200*>(cells));
    fn_7100e97c60(cells, 50);

    CBlackboard* blackboard = &g_unk_7101d47310->field_0x968;
    CStrId section_id = fn_7100dfbda4(g_unk_7101d47310, self->area);
    CBlackboard::CSection* husks = fn_7101047414(blackboard, section_id);
    const CGameBBPropID& qid = TilesQualifiedId();
    CBlackboard::CSection* section = fn_7101047270(blackboard, section_id);
    if (!section)
        return;
    UnkTileStates_le9748c* groups = TileStates(section, qid);
    if (!groups)
        return;
    for (UnkTileStatesIter_le9748c it(groups->keys, groups->values); it.ref.id != groups->keys + groups->count;
         ++it) {
        UnkTileCell_le9748c* cell = reinterpret_cast<UnkTileCell_le9748c*>(
            fn_7100e97f8c(static_cast<UnkMmCellList_b0199*>(cells), &it.Id()));
        if (husks) {
            alignas(8) u8 property[sizeof(base::reflection::PropertyBlackboardIds::Value)];
            fn_71004f1748(reinterpret_cast<base::reflection::PropertyBlackboardIds::Value*>(property),
                          reinterpret_cast<base::reflection::UnkReflRegistryItem*>(&g_unk_7172711560), it.Id());
            CStrId* name = reinterpret_cast<CStrId*>(property);
            fn_710006d11c(husks, name, &cell->fake_husks);
            name->~CStrId();
        }
        for (u32 i = 0; i < it.Tiles().count; ++i) {
            const UnkTileState_le9748c& tile = it.Tiles().data[i];
            const u32 state = tile.state;
            UnkTileName_le9748c text(TextOf(it.Id()));
            CRntString_AppendCString(text.Str(), "_");
            fn_710007f634(&text, tile.kind);
            const CStrId kind_name(*text.Str(), true);
            CRntString_AppendCString(text.Str(), "_");
            fn_710007f688(reinterpret_cast<UnkMissionLogName_ovb0079*>(&text), i);
            const CStrId tile_name(*text.Str(), true);

            const f32 x = tile.x;
            const f32 y = tile.y;
            const UnkMinimapRect box(x, y, x + g_unk_710164ba70, y + g_unk_710164ba70);
            if (state != 0 || cell->fake_husks) {
                UnkTileKind_le9748c* kind = reinterpret_cast<UnkTileKind_le9748c*>(
                    fn_7100e98090(reinterpret_cast<UnkEntryTable_le98090*>(&cell->kinds), tile.kind));
                kind->name = kind_name;
                TakeIn(kind->bounds, box);
                UnkTileBox_le9748c* entry = AddBox(&kind->tiles, i);
                entry->name = tile_name;
                entry->state = state;
                entry->box = box;
            } else {
                TakeIn(cell->bounds, box);
                UnkTileBox_le9748c* entry = AddBox(&cell->whole.tiles, i);
                entry->name = tile_name;
                entry->box = box;
                entry->state = 0;
                if (UnkTileRecordPart_le9748c* part = self->records.Part(tile_name, 0))
                    fn_7100eb7700(part, false, true, false);
            }
        }
        for (UnkTileKind_le9748c& kind : cell->kinds)
            TakeInBounds(cell->bounds, kind.bounds);
    }
}
