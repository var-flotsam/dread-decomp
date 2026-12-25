// GUI::CGlobalMapComposition's unit (tools/tu_map.py unit 1680): brings the map's areas up to date. Every map
// area is set up again, the world's area made the current one (the sky base stays hidden with the hyper suit)
// and its region's connections hidden; the "C_*" connections show when the world has them. Last it hides the
// two item cubes.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CInventoryComponent.h"
#include "game/GUI/CGlobalMapComposition.h"
#include "game/UnkActor.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkItemProperties.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2564.h"
#include "game/UnkTU57.h"
#include "types.h"

using base::global::CRntSmallDictionary;
using base::global::CRntString;
using base::global::CStrId;
using base::global::StrIdBase;
using base::global::StringPoolEntry;

// The id the lookup returns: starts as the pool's empty entry (making the pool if there is none yet)
// and is released and assigned like a CStrId.
struct UnkScenarioId {
    StringPoolEntry* data;

    UnkScenarioId() {
        data = nullptr;
        if (!g_string_pool)
            base::global::EnsureStringPool();
        data = &g_string_pool->empty;
    }
    ~UnkScenarioId() { reinterpret_cast<CStrId*>(this)->Reset(); }
    UnkScenarioId& operator=(const StrIdBase& id) {
        *reinterpret_cast<CStrId*>(this) = static_cast<const CStrId&>(id);
        return *this;
    }
};

UnkScenarioId fn_7100b22910(const CStrId& map);

struct UnkGlobalMapArea_b21f20;
void fn_7100b21f20(UnkGlobalMapArea_b21f20* self);
struct UnkMapMarker_lb26470;
void fn_7100b22750(UnkMapMarker_lb26470* marker);
bool fn_7100e9b7d4(void* /* self */, const CStrId* key);

// A child of a container: its map name and, for a map area, its scenario's.
struct UnkMapChild_lb26ba8 : UnkGuiDisplayObject {
    u8 pad_0x198[0x290 - 0x198];
    CStrId scenario;  // 0x290
};
static_assert(__builtin_offsetof(UnkMapChild_lb26ba8, scenario) == 0x290, "UnkMapChild_lb26ba8 layout");

struct UnkMapChildLink_lb26ba8 {
    UnkMapChild_lb26ba8* child;
    UnkMapChildLink_lb26ba8* next;
};

struct UnkMapContainer_lb26ba8 : UnkGuiDisplayObjectContainer {
    u8 pad_0x198[0x1d0 - 0x198];
    UnkMapChildLink_lb26ba8* children;  // 0x1d0
};
static_assert(__builtin_offsetof(UnkMapContainer_lb26ba8, children) == 0x1d0, "UnkMapContainer_lb26ba8 layout");

// A connection of a region: its animation's name and the two objects that play it.
struct UnkMapConnection_lb26ba8 {
    CStrId name;
    UnkGuiDisplayObject* first;
    UnkGuiDisplayObject* second;
};

// A region: its area list, its connections and its marker on the map.
struct UnkMapRegion_lb26ba8 {
    u8 areas[0x28];
    base::global::CRntVector<UnkMapConnection_lb26ba8> connections;  // 0x28
    void* marker;                                                    // 0x50
};
static_assert(sizeof(UnkMapRegion_lb26ba8) == 0x58, "UnkMapRegion_lb26ba8 size");

using UnkMapRegions_lb26ba8 = CRntSmallDictionary<CStrId, UnkMapRegion_lb26ba8>;

// Whether the regions have this key.
static inline bool Contains(UnkMapRegions_lb26ba8& regions, const CStrId& key) {
    return regions.Find(key) != regions.End();
}

struct UnkMapComposition_lb26ba8 {
    u8 pad_0x0[0x5b0];
    UnkMapRegions_lb26ba8 regions;  // 0x5b0
    u8 pad_0x5d8[0x8];
    UnkMapContainer_lb26ba8* areas;  // 0x5e0
    UnkMapChild_lb26ba8* current;    // 0x5e8
    u8 pad_0x5f0[0x10];
    UnkGuiDisplayObject* item_cube_a;  // 0x600
    UnkGuiDisplayObject* item_cube_b;  // 0x608

    // The region of this scenario, or null.
    UnkMapRegion_lb26ba8* Region(UnkScenarioId scenario) {
        const CStrId& key = reinterpret_cast<const CStrId&>(scenario);
        if (!Contains(regions, key))
            return nullptr;
        return regions.Find(key);
    }
};
static_assert(__builtin_offsetof(UnkMapComposition_lb26ba8, areas) == 0x5e0, "UnkMapComposition_lb26ba8 layout");
static_assert(__builtin_offsetof(UnkMapComposition_lb26ba8, item_cube_a) == 0x600, "UnkMapComposition_lb26ba8 layout");

// The world, as this function reads it.
struct UnkMapWorld_lb26ba8 {
    u8 pad_0x0[0x110];
    CStrId scenario;  // 0x110
};

static inline CGameBBPropID& Qid(UnkPropertyEx<>& item) {
    CGameBBPropID& qid = ItemQualifiedId(item);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(item), CStrId::Empty());
    return qid;
}

static inline CStrId CurrentScenario() {
    return static_cast<UnkMapWorld_lb26ba8*>(g_unk_7101d47310->field_0x2228)->scenario;
}

static inline CStrId ScenarioOf(const UnkMapChild_lb26ba8* area) {
    return area->scenario;
}

// `object` if its class derives from the one `GetClass` returns, else null.
template <const base::reflection::CClass* (*GetClass)()>
static inline UnkMapChild_lb26ba8* CastTo(UnkMapChild_lb26ba8* object) {
    if (!object)
        return nullptr;
    const base::reflection::CClass* type = object->GetClass();
    return fn_710009d50c(type, GetClass()) ? object : nullptr;
}

// Whether the id's text contains `str` (an empty id's does not); reading it counts a read of the id.
static inline bool NameHas(const CStrId& id, const char* str) {
    ++id.data->reads;
    if (id.data == &g_string_pool->empty)
        return false;
    return CRntString_Contains(&id.data->String(), str);
}

// The id's text, counted as read.
static inline const CRntString& TextOf(const CStrId& id) {
    ++id.data->reads;
    return id.data->String();
}

// Plays an event of a display object's animation (vtable slot 0x1e8).
static inline void PlayEvent(UnkGuiDisplayObject* object, const char* event, bool flag) {
    (*reinterpret_cast<void (***)(UnkGuiDisplayObject*, const char*, bool)>(object))[0x1e8 / 8](object, event, flag);
}

void fn_7100b26ba8(UnkGlobalMapComposition_b2b868* composition) {
    auto* self = reinterpret_cast<UnkMapComposition_lb26ba8*>(composition);
    UnkInventory* inventory = reinterpret_cast<UnkActor*>(fn_7100dec788(g_unk_7101d47310))->field_0x270;
    bool hyper_suit = inventory ? fn_71011428bc(inventory, Qid(g_unk_717275a418)) : false;
    CStrId scenario = CurrentScenario();

    self->current = nullptr;
    for (UnkMapChildLink_lb26ba8* link = self->areas->children; link; link = link->next) {
        if (UnkMapChild_lb26ba8* area = CastTo<fn_7100b21170>(link->child)) {
            fn_7100b21f20(reinterpret_cast<UnkGlobalMapArea_b21f20*>(area));
            fn_7100b22750(reinterpret_cast<UnkMapMarker_lb26470*>(area));
            if (hyper_suit && static_cast<const CStrId&>(g_unk_71727c8028) == ScenarioOf(area)) {
                fn_71011cdc30(area, false);
            } else if (ScenarioOf(area) == scenario) {
                fn_71011cdc30(area, true);
                fn_7100b26470(composition, area, true);
            }
            if (UnkMapRegion_lb26ba8* region = self->Region(fn_7100b22910(area->field_0x130))) {
                for (u64 i = 0; i < region->connections.count; ++i) {
                    UnkMapConnection_lb26ba8& connection = region->connections.data[i];
                    CRntString hide(TextOf(connection.name));
                    CRntString_AppendCString(&hide, "_Hide");
                    PlayEvent(connection.first, hide.data, false);
                    PlayEvent(connection.second, hide.data, false);
                }
            }
        } else if (NameHas(link->child->field_0x130, "C_")) {
            UnkMapChild_lb26ba8* connection = CastTo<fn_71011d7b84>(link->child);
            const CStrId& name = connection->field_0x130;
            bool known = fn_7100e9b7d4(g_unk_7101d47310->field_0x2228, &name);
            bool to_sky_base = hyper_suit && NameHas(name, "SKYB");
            fn_71011cdc30(connection, known && !to_sky_base);
            PlayEvent(connection, "Connections_Default", false);
        }
    }

    fn_71011cdc30(self->item_cube_a, false);
    PlayEvent(self->item_cube_a, "ItemCube_OpCamo_Hide", false);
    fn_71011cdc30(self->item_cube_b, false);
    PlayEvent(self->item_cube_b, "ItemCube_OpCamo_Hide", false);
}
