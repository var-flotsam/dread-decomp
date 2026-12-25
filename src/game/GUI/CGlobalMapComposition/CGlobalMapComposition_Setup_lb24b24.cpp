// GUI::CGlobalMapComposition's unit (tools/tu_map.py unit 1680): sets the map up. Loads the transport prompt,
// finds the areas' container and the ship's objects in it, and gathers a region for every map area: its
// transports ("TELEPORT_*") and connections ("ItemOrb_*"), each with its glow, all hidden, and the two item
// cubes.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkDestructors.h"
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/GUI/CDisplayObjectContainer.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiHandle.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkTU2564.h"
#include "game/UnkTU2747.h"
#include "types.h"

using base::global::CRntSmallDictionary;
using base::global::CRntString;
using base::global::CRntVector;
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

struct UnkMapRegion_ovb0109;
using UnkMapRegions_ovb0109 = CRntSmallDictionary<base::UnkStrIdMember, UnkMapRegion_ovb0109>;
struct UnkGlobalMapLayout_lb259c8;
struct UnkPopUpComposition_b5ea20;

// The scenario id of a map-name id ("MAP_CAV", ...), or the empty id for any other name.
UnkScenarioId fn_7100b22910(const CStrId& map) {
    UnkScenarioId result;
    const StrIdBase* scenario;
    if (map == CStrId("MAP_CAV", true))
        scenario = &g_unk_71727c7fe8;
    else if (map == CStrId("MAP_MAG", true))
        scenario = &g_unk_71727c7ff0;
    else if (map == CStrId("MAP_LAB", true))
        scenario = &g_unk_71727c7ff8;
    else if (map == CStrId("MAP_AQUA", true))
        scenario = &g_unk_71727c8000;
    else if (map == CStrId("MAP_FOR", true))
        scenario = &g_unk_71727c8008;
    else if (map == CStrId("MAP_QUAR", true))
        scenario = &g_unk_71727c8010;
    else if (map == CStrId("MAP_SANC", true))
        scenario = &g_unk_71727c8018;
    else if (map == CStrId("MAP_SHIP", true))
        scenario = &g_unk_71727c8020;
    else if (map == CStrId("MAP_SKYB", true))
        scenario = &g_unk_71727c8028;
    else
        return result;
    result = *scenario;
    return result;
}

void fn_7100b259c8(UnkGlobalMapLayout_lb259c8* self);
void fn_7100b262f4(UnkMapRegion_ovb0109* self);
void fn_7100b2b538(char* p0, u32 p1);                        // Reserves an area list.
void fn_7100b2b660(UnkMapRegions_ovb0109* self, u32 n);  // Grows the regions.
void fn_7100b5ea20(UnkPopUpComposition_b5ea20* self);

// A string id that moves by taking the other's, which is left the empty one.
struct UnkMovableStrId_lb24b24 : StrIdBase {
    UnkMovableStrId_lb24b24(const CStrId& id) : StrIdBase(id) {
        if (data != &g_string_pool->empty)
            ++data->ref_count;
    }
    UnkMovableStrId_lb24b24(const UnkMovableStrId_lb24b24& other) : StrIdBase(other) {
        if (data != &g_string_pool->empty)
            ++data->ref_count;
    }
    UnkMovableStrId_lb24b24(UnkMovableStrId_lb24b24&& other) : StrIdBase(other) {
        other.data = &g_string_pool->empty;
    }
    ~UnkMovableStrId_lb24b24() { reinterpret_cast<CStrId*>(this)->Reset(); }
    UnkMovableStrId_lb24b24& operator=(const UnkMovableStrId_lb24b24& other) {
        *reinterpret_cast<CStrId*>(this) = reinterpret_cast<const CStrId&>(other);
        return *this;
    }
};

// Something a region has on the map: its name, its sprite and its glow.
struct UnkMapMark_lb24b24 {
    UnkMovableStrId_lb24b24 name;
    UnkGuiDisplayObject* sprite;
    UnkGuiDisplayObject* glow;

    UnkMapMark_lb24b24(UnkMovableStrId_lb24b24 name_, UnkGuiDisplayObject* sprite_, UnkGuiDisplayObject* glow_)
        : name(name_), sprite(sprite_), glow(glow_) {}
    UnkMapMark_lb24b24(const UnkMapMark_lb24b24&) = default;
    UnkMapMark_lb24b24(UnkMapMark_lb24b24&&) = default;
};

// A list of them; its reserve is out of line.
using UnkMapMarks_lb24b24 = CRntVector<UnkMapMark_lb24b24>;
template <>
inline void UnkMapMarks_lb24b24::Reserve(u32 n) {
    fn_7100b2b538(reinterpret_cast<char*>(this), n);
}

static inline UnkMapMark_lb24b24& Last(UnkMapMarks_lb24b24& marks) {
    return marks.end()[-1];
}

// A region: its transports, its connections and its area.
struct UnkMapRegion_lb24b24 {
    UnkMapMarks_lb24b24 transports;
    UnkMapMarks_lb24b24 connections;
    UnkGuiDisplayObject* area;

    explicit UnkMapRegion_lb24b24(UnkGuiDisplayObject* area_) : transports(0xf), connections(0xf), area(area_) {}
    UnkMapRegion_lb24b24(const UnkMapRegion_lb24b24& other) = default;
    ~UnkMapRegion_lb24b24() { fn_7100b262f4(reinterpret_cast<UnkMapRegion_ovb0109*>(this)); }
};
static_assert(sizeof(UnkMapRegion_lb24b24) == 0x58, "UnkMapRegion_lb24b24 size");

// The regions by their scenario's id.
struct UnkMapRegions_lb24b24 : CRntSmallDictionary<CStrId, UnkMapRegion_lb24b24> {
    void Add(const CStrId& key, const UnkMapRegion_lb24b24& region) {
        if (count == capacity)
            fn_7100b2b660(reinterpret_cast<UnkMapRegions_ovb0109*>(this), step + count);
        new (&keys[count]) CStrId(key);
        new (&values[count]) UnkMapRegion_lb24b24(region);
        ++count;
    }
};

struct UnkMapChildLink_lb24b24 {
    UnkGuiDisplayObject* child;
    UnkMapChildLink_lb24b24* next;
};

struct UnkMapContainer_lb24b24 : UnkGuiDisplayObjectContainer {
    u8 pad_0x198[0x1d0 - 0x198];
    UnkMapChildLink_lb24b24* children;  // 0x1d0
};
static_assert(__builtin_offsetof(UnkMapContainer_lb24b24, children) == 0x1d0, "UnkMapContainer_lb24b24 layout");

struct UnkMapComposition_lb24b24 : UnkGuiDisplayObjectContainer {
    u8 pad_0x198[0x230 - 0x198];
    UnkGuiDisplayObject* transport_prompt;  // 0x230
    u8 pad_0x238[0x5b0 - 0x238];
    UnkMapRegions_lb24b24 regions;       // 0x5b0
    UnkGuiDisplayObject* samus_ship;     // 0x5d8
    UnkMapContainer_lb24b24* areas;      // 0x5e0
    u8 pad_0x5e8[0x10];
    UnkGuiDisplayObject* ship_to_sky_base;  // 0x5f8
    UnkGuiDisplayObject* item_cube;         // 0x600
    UnkGuiDisplayObject* item_cube_glow;    // 0x608
};
static_assert(__builtin_offsetof(UnkMapComposition_lb24b24, transport_prompt) == 0x230, "layout");
static_assert(__builtin_offsetof(UnkMapComposition_lb24b24, areas) == 0x5e0, "layout");
static_assert(__builtin_offsetof(UnkMapComposition_lb24b24, item_cube_glow) == 0x608, "layout");

// `object` if its class derives from the one `GetClass` returns, else null.
template <const base::reflection::CClass* (*GetClass)()>
static inline UnkGuiDisplayObject* CastTo(UnkGuiDisplayObject* object) {
    if (!object)
        return nullptr;
    const base::reflection::CClass* type = object->GetClass();
    return fn_710009d50c(type, GetClass()) ? object : nullptr;
}

template <const base::reflection::CClass* (*GetClass)()>
static inline UnkGuiDisplayObject* Load(const char* name) {
    return CastTo<GetClass>(fn_71011b69d8(g_unk_717271e8f8, CRntString(name)).Get());
}

static inline void CallVf78(UnkGuiDisplayObject* object, s32 a, bool b) {
    void** vtable = *reinterpret_cast<void***>(object);
    reinterpret_cast<void (*)(UnkGuiDisplayObject*, s32, bool)>(vtable[0x78 / 8])(object, a, b);
}

// Whether the id's text contains `str` (an empty id's does not); reading it counts a read of the id.
static inline bool NameHas(const UnkMovableStrId_lb24b24& id, const char* str) {
    ++id.data->reads;
    if (id.data == &g_string_pool->empty)
        return false;
    return CRntString_Contains(&id.data->String(), str);
}

void fn_7100b24b24(UnkMapComposition_lb24b24* self) {
    fn_71011d9b3c(reinterpret_cast<UnkPanel_71011dfeb0*>(self));
    fn_71011cf2a4(self, true);
    fn_71011cf364(self, 0);

    if (!self->transport_prompt) {
        if (UnkGuiDisplayObject* prompt = Load<fn_7100b5e368>("TransportPromptComposition")) {
            fn_71011cdce8(prompt, false);
            fn_71011cdc30(prompt, false);
            fn_71011cf2a4(prompt, false);
            fn_71011cf364(prompt, -1);
            CallVf78(prompt, -2000, true);
            fn_71011cde44(prompt, 2);
            self->transport_prompt = prompt;
            fn_7100b5ea20(reinterpret_cast<UnkPopUpComposition_b5ea20*>(prompt));
        }
    }

    if (!self->areas) {
        self->areas = static_cast<UnkMapContainer_lb24b24*>(
            CastTo<fn_71011d7b84>(fn_71011d94d4(self, CStrId("AreasComposition", true))));
        if (!self->samus_ship)
            self->samus_ship = CastTo<fn_71011d7b84>(fn_71011d94d4(self->areas, CStrId("SamusShip", true)));
        if (!self->ship_to_sky_base)
            self->ship_to_sky_base = CastTo<fn_71011d7b84>(fn_71011d94d4(self->areas, CStrId("C_SHIP-SKYB-15", true)));
        fn_7100b259c8(reinterpret_cast<UnkGlobalMapLayout_lb259c8*>(self));
    }

    for (UnkMapChildLink_lb24b24* link = self->areas->children; link; link = link->next) {
        CStrId map = link->child->field_0x130;
        if (auto* area = static_cast<UnkMapContainer_lb24b24*>(CastTo<fn_7100b21170>(link->child))) {
            UnkScenarioId scenario = fn_7100b22910(map);
            UnkMapRegion_lb24b24 region(area);
            for (UnkMapChildLink_lb24b24* mark = area->children; mark; mark = mark->next) {
                UnkMovableStrId_lb24b24 name = mark->child->field_0x130;
                if (NameHas(name, "TELEPORT_")) {
                    UnkGuiDisplayObject* sprite = CastTo<fn_71011f6890>(mark->child);
                    if (!sprite)
                        continue;
                    fn_71011cdc30(sprite, false);
                    // The glow comes first and adds the mark; the sprite completes it.
                    if (NameHas(name, "_glow")) {
                        region.transports.EmplaceBack(UnkMapMark_lb24b24(name, nullptr, sprite));
                    } else {
                        Last(region.transports).name = name;
                        Last(region.transports).sprite = sprite;
                    }
                }
                if (NameHas(name, "ItemOrb_")) {
                    UnkGuiDisplayObject* sprite = CastTo<fn_71011f6890>(mark->child);
                    if (!sprite)
                        continue;
                    fn_71011cdc30(sprite, false);
                    if (NameHas(name, "_glow")) {
                        region.connections.EmplaceBack(UnkMapMark_lb24b24(name, nullptr, sprite));
                    } else {
                        Last(region.connections).name = name;
                        Last(region.connections).sprite = sprite;
                    }
                }
                if (NameHas(name, "ItemCube_")) {
                    if (UnkGuiDisplayObject* sprite = CastTo<fn_71011f6890>(mark->child)) {
                        fn_71011cdc30(sprite, false);
                        if (NameHas(name, "_glow"))
                            self->item_cube_glow = sprite;
                        else
                            self->item_cube = sprite;
                    }
                }
            }
            self->regions.Add(reinterpret_cast<const CStrId&>(scenario), region);
        }
    }
}
