// GUI::CMapMenuController's unit (1689): rebuilds the list of marker ids from the map's entries of the eight
// teleporter kinds, keeping those not next to the player in the current area, sorted by x.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/UnkCloneRecords.h"
#include "base/UnkCollectionIter.h"
#include "base/core/CAsset.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2564.h"
#include "game/UnkTU2566.h"
#include "types.h"

using base::global::CStrId;

struct UnkMapMenuController_ovb0203;
struct UnkRecordTable_le91018;
struct UnkKeyHolder_le91018;
void* fn_7100e91018(UnkRecordTable_le91018* self, UnkKeyHolder_le91018** keyRef, u32 index);
bool fn_7100eb7edc(char* p0);
void fn_71000ce300(base::UnkStrIdVec* self, const CStrId* value, u32 index);

struct UnkMapMarker_lb3cb50 {
    u8 pad_0x0[8];
    f32 x;  // 0x8
    f32 y;  // 0xc
};

struct UnkMapEntry_lb3cb50 {
    u8 pad_0x0[0x18];
    CStrId type;  // 0x18
    u8 pad_0x20[8];
};
static_assert(sizeof(UnkMapEntry_lb3cb50) == 0x28, "UnkMapEntry layout");

// What an iterator stands at, as the map's own code reads it: a key and an entry, held or referred to.
struct UnkMapEntryAt_lb3cb50 {
    struct Held {
        CStrId key;
        UnkMapEntry_lb3cb50 entry;
    };
    struct Referred {
        const CStrId* key;
        const UnkMapEntry_lb3cb50* entry;
    };
    union {
        Held held;
        Referred referred;
    };
    s32 state;

    const UnkMapEntry_lb3cb50& Entry() const { return state == 2 ? *referred.entry : held.entry; }
};

// An iterator over the map's entries: the entry it stands at, by reference.
struct UnkMapIter_lb3cb50 {
    base::UnkIterValue<UnkMapEntry_lb3cb50, CStrId> current;

    UnkMapIter_lb3cb50(const CStrId* key, UnkMapEntry_lb3cb50* entry) { current.SetRef(key, entry); }

    const UnkMapEntry_lb3cb50& operator*() const {
        return reinterpret_cast<const UnkMapEntryAt_lb3cb50&>(current).Entry();
    }
    UnkMapIter_lb3cb50& operator++() {
        ++current.ref.index;
        ++current.ref.element;
        return *this;
    }
    bool operator!=(const UnkMapIter_lb3cb50& other) const { return current.ref.index != other.current.ref.index; }
};

struct UnkMapResource_lb3cb50 : base::core::CAsset {
    u8 pad_0x58[0x6190 - 0x58];
    UnkMapEntry_lb3cb50* values;  // 0x6190
    CStrId* keys;                 // 0x6198
    u32 count;                    // 0x61a0

    UnkMapIter_lb3cb50 begin() { return UnkMapIter_lb3cb50(keys, values); }
    UnkMapIter_lb3cb50 end() { return UnkMapIter_lb3cb50(keys + count, values + count); }
};
static_assert(__builtin_offsetof(UnkMapResource_lb3cb50, count) == 0x61a0, "UnkMapResource layout");

struct UnkMapState_lb3cb50 {
    u8 pad_0x0[0x68];
    UnkMapResource_lb3cb50* resource;  // 0x68
    u8 pad_0x70[0xa0];
    CStrId area;  // 0x110
};

struct UnkMapPlayer_lb3cb50 {
    u8 pad_0x0[0x38];
    f32 transform[3][4];  // 0x38

    base::math::CVector3D Position() const {
        return base::math::CVector3D{transform[0][3], transform[1][3], transform[2][3]};
    }
};

// The menu's list of markers, as its pointer and count.
struct UnkMapMenu_lb3cb50 {
    u8 pad_0x0[0x8f0];
    CStrId* marker_ids;  // 0x8f0
    u32 marker_count;    // 0x8f8

    void ClearMarkers() {
        for (u32 i = 0; i < marker_count; ++i)
            marker_ids[i].~CStrId();
        marker_count = 0;
    }
};

// The same list as the array that ids are inserted into.
struct UnkMapMenuMarkers_lb3cb50 {
    u8 pad_0x0[0x8f0];
    base::UnkStrIdVec markers;  // 0x8f0
};

inline bool IsMarkerType(const CStrId& type) {
    return type == g_unk_71727c82d8 || type == g_unk_71727c82e0 || type == g_unk_71727c82e8 ||
           type == g_unk_71727c82f0 || type == g_unk_71727c82f8 || type == g_unk_71727c8300 ||
           type == g_unk_71727c8308 || type == g_unk_71727c8310;
}

static inline UnkMapMarker_lb3cb50* MarkerOf(UnkMapState_lb3cb50* map, const CStrId* id) {
    return static_cast<UnkMapMarker_lb3cb50*>(
        fn_7100e91018(reinterpret_cast<UnkRecordTable_le91018*>(map),
                      reinterpret_cast<UnkKeyHolder_le91018**>(const_cast<CStrId*>(id)), 0));
}

void fn_7100b3cb50(UnkMapMenuController_ovb0203* controller) {
    UnkMapMenu_lb3cb50* self = reinterpret_cast<UnkMapMenu_lb3cb50*>(controller);
    self->ClearMarkers();

    UnkMapState_lb3cb50* map = reinterpret_cast<UnkMapState_lb3cb50*>(fn_7100e8d8b0());
    UnkMapResource_lb3cb50* resource = map->resource;
    if (!resource)
        return;
    ++resource->ref_count;

    base::math::CVector2D player_pos;
    {
        UnkMapPlayer_lb3cb50* player = reinterpret_cast<UnkMapPlayer_lb3cb50*>(fn_7100dec788(g_unk_7101d47310));
        const base::math::CVector3D position = player->Position();
        fn_710007b430(&player_pos, &position);
    }

    for (UnkMapIter_lb3cb50 it = resource->begin(); it != resource->end(); ++it) {
        if (!IsMarkerType((*it).type))
            continue;
        UnkMapMarker_lb3cb50* marker = MarkerOf(map, &it.current.Index());
        if (!marker || !fn_7100eb7edc(reinterpret_cast<char*>(marker)))
            continue;
        const bool in_area = map->area == *fn_7100de9bf8(g_unk_7101d47310);
        const f32 dx = marker->x - player_pos.x;
        const f32 dy = marker->y - player_pos.y;
        const f32 distance = sqrtf(dx * dx + dy * dy);
        // Markers next to the player in the area being shown are left out.
        if (in_area && distance < 500.0f)
            continue;
        u32 index = 0;
        for (const CStrId *id = self->marker_ids, *end = id + self->marker_count; id != end; ++id) {
            if (!(MarkerOf(map, id)->x < marker->x))
                break;
            ++index;
        }
        fn_71000ce300(&reinterpret_cast<UnkMapMenuMarkers_lb3cb50*>(controller)->markers, &it.current.Index(),
                      index);
    }

    if (--resource->ref_count == 0)
        fn_710001737c(resource);
}
