// Unit 1689 (GUI::CMapMenuController's): walks the markers the map data keeps under each area and, for every
// teleporter marker among them, adds the marker of its other end to the area it leads to.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/UnkMapData.h"
#include "game/UnkTU2564.h"
#include "game/UnkTU2566.h"
#include "types.h"

using base::global::CRntSmallDictionary;
using base::global::CRntVector;
using base::global::CStrId;
using base::global::StrIdBase;

void fn_7100b42cf0(const CStrId* area, CStrId* id, const CStrId* marker);

struct UnkMarker_lb422a8 {
    CStrId id;
    f32 x;
    f32 y;
};

using UnkMarkers_lb422a8 = CRntVector<UnkMarker_lb422a8>;
using UnkAreaMarkers_lb422a8 = CRntSmallDictionary<CStrId, UnkMarkers_lb422a8>;

struct UnkIdWordList;
void fn_7100b480a0(UnkIdWordList* self);  // destroys an area and its markers

// A position in the dictionary: kind 2 points at an area and its markers, kind 1 holds a pair of its own.
struct UnkAreaMarkersIter_lb422a8 {
    struct Own {
        CStrId area;
        UnkMarkers_lb422a8 markers;
        ~Own();
    };
    struct At {
        CStrId* area;
        UnkMarkers_lb422a8* markers;
    };
    union {
        Own own;
        At at;
    };
    s32 kind;

    UnkAreaMarkersIter_lb422a8(CStrId* area, UnkMarkers_lb422a8* markers) {
        kind = 2;
        at.area = area;
        at.markers = markers;
    }
    ~UnkAreaMarkersIter_lb422a8() {
        switch (kind) {
        case 1:
            fn_7100b480a0(reinterpret_cast<UnkIdWordList*>(&own));
            [[fallthrough]];
        case 2:
            kind = 0;
        }
    }

    // The area's id, without a reference of its own.
    StrIdBase Area() const {
        if (kind == 2)
            return *at.area;
        return own.area;
    }
    UnkMarkers_lb422a8& Markers() { return kind == 2 ? *at.markers : own.markers; }
    bool operator!=(const CStrId* end) const { return at.area != end; }
    void operator++() {
        ++at.area;
        ++at.markers;
    }
};

// What follows the part of the map data that game/UnkMapData.h lays out.
struct UnkMapDataRest_lb422a8 {
    u8 pad_0x0[0xd642a0 - sizeof(UnkMapData)];
    UnkAreaMarkers_lb422a8 area_markers;  // 0xd642a0 of the map data
};

static inline bool SameId(const StrIdBase& a, const StrIdBase& b) {
    return a.data == b.data;
}

static inline void AddMarker(const StrIdBase& area, CStrId& id, const CStrId& marker) {
    fn_7100b42cf0(static_cast<const CStrId*>(&area), &id, &marker);
}

void fn_7100b422a8() {
    CStrId from_magma("LE_Teleport_FromMagma", true);
    CStrId from_cave("LE_Teleport_FromCave", true);
    CStrId baselab_to_magma("teleport_baselab_000", true);
    CStrId magma_to_baselab("teleport_magma_000", true);
    CStrId baselab_to_cave("teleport_baselab_000", true);
    CStrId cave_to_baselab("teleport_cave_000", true);
    CStrId forest_to_aqua("teleporter_forest_000", true);
    CStrId aqua_to_forest("teleporter_aqua_000", true);
    CStrId magma_to_cave("teleporter_magma_000", true);
    CStrId cave_to_magma("teleporter_cave_000", true);
    CStrId teleporter("teleporter_000", true);
    CStrId secret("LE_Teleport_Secret", true);
    CStrId forest_to_magma("teleporter_forest_000", true);
    CStrId magma_to_forest("teleporter_magma_000", true);

    UnkAreaMarkers_lb422a8& areas = reinterpret_cast<UnkMapDataRest_lb422a8*>(fn_7100e8d8b0() + 1)->area_markers;
    for (UnkAreaMarkersIter_lb422a8 it(areas.keys, areas.values); it != areas.keys + areas.count; ++it) {
        if (SameId(it.Area(), g_unk_71727c7fe8)) {
            for (UnkMarker_lb422a8& marker : it.Markers()) {
                if (SameId(marker.id, g_unk_71727c82d8))
                    AddMarker(g_unk_71727c7ff0, from_cave, g_unk_71727c82d8);
                if (SameId(marker.id, g_unk_71727c82e8))
                    AddMarker(g_unk_71727c7ff8, cave_to_baselab, g_unk_71727c82e8);
                if (SameId(marker.id, g_unk_71727c82f8))
                    AddMarker(g_unk_71727c7ff0, cave_to_magma, g_unk_71727c82f8);
            }
        } else if (SameId(it.Area(), g_unk_71727c7ff0)) {
            for (UnkMarker_lb422a8& marker : it.Markers()) {
                if (SameId(marker.id, g_unk_71727c82d8))
                    AddMarker(g_unk_71727c7fe8, from_magma, g_unk_71727c82d8);
                if (SameId(marker.id, g_unk_71727c82e0))
                    AddMarker(g_unk_71727c7ff8, magma_to_baselab, g_unk_71727c82e0);
                if (SameId(marker.id, g_unk_71727c82f8))
                    AddMarker(g_unk_71727c7fe8, magma_to_cave, g_unk_71727c82f8);
                if (SameId(marker.id, g_unk_71727c8308))
                    AddMarker(g_unk_71727c8008, magma_to_forest, g_unk_71727c8308);
            }
        } else if (SameId(it.Area(), g_unk_71727c7ff8)) {
            for (UnkMarker_lb422a8& marker : it.Markers()) {
                if (SameId(marker.id, g_unk_71727c82e0))
                    AddMarker(g_unk_71727c7ff0, baselab_to_magma, g_unk_71727c82e0);
                if (SameId(marker.id, g_unk_71727c82e8))
                    AddMarker(g_unk_71727c7fe8, baselab_to_cave, g_unk_71727c82e8);
            }
        } else if (SameId(it.Area(), g_unk_71727c8000)) {
            for (UnkMarker_lb422a8& marker : it.Markers()) {
                if (SameId(marker.id, g_unk_71727c82f0))
                    AddMarker(g_unk_71727c8008, aqua_to_forest, g_unk_71727c82f0);
                if (SameId(marker.id, g_unk_71727c8300))
                    AddMarker(g_unk_71727c8018, teleporter, g_unk_71727c8300);
            }
        } else if (SameId(it.Area(), g_unk_71727c8008)) {
            for (UnkMarker_lb422a8& marker : it.Markers()) {
                if (SameId(marker.id, g_unk_71727c82f0))
                    AddMarker(g_unk_71727c8000, forest_to_aqua, g_unk_71727c82f0);
                if (SameId(marker.id, g_unk_71727c8308))
                    AddMarker(g_unk_71727c7ff0, forest_to_magma, g_unk_71727c8308);
            }
        } else if (SameId(it.Area(), g_unk_71727c8018)) {
            for (UnkMarker_lb422a8& marker : it.Markers()) {
                if (SameId(marker.id, g_unk_71727c8300))
                    AddMarker(g_unk_71727c8000, secret, g_unk_71727c8300);
            }
        }
    }
}
