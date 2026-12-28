// CBreakableTileGroupComponent unit: brings the MINIMAP_TILES map (actor name -> the states of its tiles) of the
// current scenario's blackboard section up to date with this group: its entry is replaced by the tiles as they
// are now, or erased when the group shows on no minimap.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCloneHelpers.h"
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CAbilityShinespark.h"
#include "game/CBlackboard.h"
#include "game/CBreakableTileGroup.h"
#include "game/CScenario.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkItemProperties.h"
#include "game/UnkTileStatesMap_ovb0028.h"
#include "game/UnkTUProperty.h"
#include "game/UnkTypedValue.h"
#include "types.h"

using base::global::CStrId;

struct UnkTileGroupComponent_l759db8;

namespace unk_static_init {
struct UnkEnumType;
}
using unk_static_init::UnkEnumType;
extern UnkPropertyEx<> g_unk_7172711588;               // MINIMAP_TILES
extern UnkEnumType g_unk_71727122c0;  // the map's reflected type

f32 fn_7100c9e290(char* p0);
UnkTileElemVector_ovb0028* fn_71007616e8(UnkTileStatesMap_ovb0028* self, UnkTileElemVector_ovb0028* it);
UnkTileElemVector_ovb0028* fn_7100760da8(UnkTileStatesMap_ovb0028* self, const CStrId* key,
                                         const UnkTileElemVector_ovb0028* value);

// One tile as the minimap keeps it (CBreakableTileGroupComponent::SMinimapTileState).
struct UnkMinimapTile_l759440 {
    u32 x;
    u32 y;
    u32 kind;
    u32 state;
};
static_assert(sizeof(UnkMinimapTile_l759440) == sizeof(UnkTileElem_ovb0028), "layout");

// The tiles' states by actor name (CBreakableTileGroupComponent::TActorTileStatesMap), freed on destruction.
struct UnkMinimapTiles_l759440 : base::global::CRntSmallDictionary<CStrId, UnkTileElemVector_ovb0028> {
    UnkMinimapTiles_l759440() : CRntSmallDictionary(0xe) {}
    inline ~UnkMinimapTiles_l759440() {
        if (keys) {
            for (u64 i = 0; i < count; ++i)
                keys[i].Reset();
        }
        if (values) {
            for (u64 i = 0; i < count; ++i)
                values[i].Free();
        }
        count = 0;
        if (keys)
            allocator->Free(keys);
        if (values)
            allocator->Free(values);
    }

    UnkTileStatesMap_ovb0028* Map() { return reinterpret_cast<UnkTileStatesMap_ovb0028*>(this); }

    void Erase(const CStrId& key) {
        UnkTileElemVector_ovb0028* it = Find(key);
        if (it != End())
            fn_71007616e8(Map(), it);
    }
};

struct UnkMinimapTilesTag;
template <>
struct base::reflection::UnkFieldTraits<UnkMinimapTilesTag> {
    static const CType* type() { return reinterpret_cast<const CType*>(&g_unk_71727122c0); }
};

// A tile of the group as fn_7100ca1ea8 gives it.
struct UnkTile_l759440 {
    u8 pad_0x0[0x28];
    u32 x;  // 0x28
    u32 y;  // 0x2c
    u8 pad_0x30[0x38 - 0x30];
    u32 state;  // 0x38
};

struct UnkTileGroup_l759440 {
    u8 pad_0x0[0x40];
    u32 count;  // 0x40
};

struct UnkTileActor_l759440 {
    u8 pad_0x0[0x30];
    CStrId name;  // 0x30
    u8 pad_0x38[0x1b4 - 0x38];
    bool on_minimap;  // 0x1b4
};

struct UnkTileGroupView_l759440 {
    u8 pad_0x0[0x18];
    UnkTileActor_l759440* actor;  // 0x18
    bool enabled;                 // 0x20
    u8 pad_0x21[0xa0 - 0x21];
    UnkTileGroup_l759440* group;  // 0xa0
};

static inline const CGameBBPropID& MinimapTilesId() {
    CGameBBPropID& id = ItemQualifiedId(g_unk_7172711588);
    if (id.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&id, ItemSource(g_unk_7172711588), CStrId::Empty());
    return id;
}

// Stores the map under `name` in the section `scenario` names, unless the blackboard is locked.
static inline void Store(CBlackboard* blackboard, const CStrId& scenario, const CGameBBPropID& name,
                         UnkMinimapTiles_l759440* tiles) {
    if (CBlackboard::CSection* section = fn_71010472e0(blackboard, scenario)) {
        if (!blackboard->field_0xe8) {
            UnkTypedValue value;
            value.type = base::reflection::UnkFieldTraits<UnkMinimapTilesTag>::type();
            value.value = tiles;
            fn_7100332c80(section, reinterpret_cast<UnkPropertyName*>(const_cast<CGameBBPropID*>(&name)), &value);
        }
    }
}

// Appends a zeroed tile and returns it.
static inline UnkMinimapTile_l759440& AddTile(UnkTileElemVector_ovb0028& tiles) {
    u32 n = tiles.count + 1;
    tiles.Reserve(n);
    __builtin_memset(&tiles.data[tiles.count], 0, (u64)(n - tiles.count) * sizeof(UnkTileElem_ovb0028));
    tiles.count = n;
    UnkTileElem_ovb0028* end = &tiles.data[n];
    return reinterpret_cast<UnkMinimapTile_l759440&>(n ? end[-1] : *end);
}

static inline void CopyTiles(UnkTileElemVector_ovb0028* dst, const UnkTileElemVector_ovb0028* src) {
    if (dst == src)
        return;
    dst->Clear();
    dst->Reserve(src->capacity);
    __builtin_memcpy(dst->data, src->data, (u64)src->count * sizeof(UnkTileElem_ovb0028));
    dst->count = src->count;
}

void fn_7100759440(UnkTileGroupComponent_l759db8* component) {
    UnkTileGroupView_l759440* self = reinterpret_cast<UnkTileGroupView_l759440*>(component);
    UnkMinimapTiles_l759440 tiles_by_actor;
    UnkGameManager* manager = g_unk_7101d47310;
    CBlackboard* blackboard = &manager->field_0x968;
    CStrId scenario = fn_71011a2fbc(manager->field_0x608);

    {
        const CGameBBPropID& name = MinimapTilesId();
        if (CBlackboard::CSection* section = fn_7101047270(blackboard, scenario))
            base::refl_GetKeyedValue<UnkMinimapTilesTag>(reinterpret_cast<char*>(section),
                                                         reinterpret_cast<const base::UnkStrIdMember*>(&name.id),
                                                         &tiles_by_actor);
    }

    bool shown = self->enabled && self->actor->on_minimap && self->group;
    UnkTileElemVector_ovb0028* it = tiles_by_actor.Find(self->actor->name);
    if (shown) {
        UnkTileElemVector_ovb0028 tiles(0xf);
        for (u32 i = 0; i < self->group->count; ++i) {
            UnkTile_l759440* tile = reinterpret_cast<UnkTile_l759440*>(fn_7100ca1ea8(self->group, i));
            UnkMinimapTile_l759440& out = AddTile(tiles);
            out.kind = fn_7100c9e960(reinterpret_cast<UnkQueryObj*>(tile));
            switch (tile->state) {
            case 0:
            case 1:
                out.state = tile->state;
                break;
            case 2:
                out.state = fn_7100c9e290(reinterpret_cast<char*>(tile)) <= 0.0f ? 2 : 1;
                break;
            }
            out.x = tile->x;
            out.y = tile->y;
        }
        if (it != tiles_by_actor.End())
            CopyTiles(it, &tiles);
        else
            fn_7100760da8(tiles_by_actor.Map(), &self->actor->name, &tiles);
        Store(blackboard, scenario, MinimapTilesId(), &tiles_by_actor);
        tiles.Free();
    } else if (it != tiles_by_actor.End()) {
        tiles_by_actor.Erase(self->actor->name);
        Store(blackboard, scenario, MinimapTilesId(), &tiles_by_actor);
    }
}
