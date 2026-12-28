// Unit 2566 (minimap manager): keeps the icons of the scenario's E.M.M.I. at its place: moves them there, gives
// the two their pictures, box and colour, shows them while the E.M.M.I. is active and inside the map, and draws
// both.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/RefCounted.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/Vector3.h"
#include "game/CAbilityEnergyWave.h"
#include "game/UnkGameManager.h"
#include "game/UnkMinimapManagerView.h"
#include "game/UnkMinimapRect.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2564.h"
#include "game/UnkTU2566.h"
#include "types.h"

using base::global::CStrId;

struct UnkEmmyAIView;
struct UnkMinimapItem_eb8654;

extern CStrId g_unk_71727c8068;
bool fn_710055b444(UnkEmmyAIView* self);
void fn_7100eb8654(UnkMinimapItem_eb8654* item);

struct UnkEmmyEntity_le95f60 {
    u8 pad_0x0[0x30];
    CStrId id;            // 0x30
    f32 transform[4][4];  // 0x38
    u8 pad_0x78[0x130];
    void* field_0x1a8;
    bool field_0x1b0;
    u8 pad_0x1b1[3];
    bool field_0x1b4;

    bool IsActive() const { return field_0x1b4 && (!field_0x1b0 || field_0x1a8); }
    base::math::Vector3 Position() const {
        return base::math::Vector3(transform[0][3], transform[1][3], transform[2][3]);
    }
};
static_assert(__builtin_offsetof(UnkEmmyEntity_le95f60, field_0x1a8) == 0x1a8, "layout");

struct UnkEmmyActor_le95f60 {
    u8 pad_0x0[0x30];
    UnkEmmyEntity_le95f60* entity;  // 0x30
};

struct UnkEmmyEntry_le95f60 : base::RefCounted {
    u8 pad_0xc[4];
    UnkEmmyActor_le95f60* actor;  // 0x10
};

// A counted reference to an entry.
struct UnkEmmyEntryRef_le95f60 {
    UnkEmmyEntry_le95f60* ptr;

    UnkEmmyEntryRef_le95f60(const UnkEmmyEntryRef_le95f60& other) : ptr(nullptr) {
        if (UnkEmmyEntry_le95f60* entry = other.ptr) {
            ++entry->ref_count;
            ptr = entry;
        }
    }
    ~UnkEmmyEntryRef_le95f60() {
        UnkEmmyEntry_le95f60* entry = ptr;
        if (entry && --entry->ref_count == 0)
            entry->Delete();
    }
};

// The scenario's E.M.M.I.: a count and up to two references, in raw storage.
struct UnkEmmyList_le95f60 {
    u32 count;
    alignas(4) u8 storage[2 * sizeof(UnkEmmyEntryRef_le95f60)];

    UnkEmmyEntryRef_le95f60* items() { return reinterpret_cast<UnkEmmyEntryRef_le95f60*>(storage); }
    const UnkEmmyEntryRef_le95f60* items() const { return reinterpret_cast<const UnkEmmyEntryRef_le95f60*>(storage); }

    UnkEmmyList_le95f60(const UnkEmmyList_le95f60& other) {
        for (u64 i = 0; i < other.count; ++i)
            new (items() + i) UnkEmmyEntryRef_le95f60(other.items()[i]);
        count = other.count;
    }
    ~UnkEmmyList_le95f60() {
        u64 n = count;
        if (n == 0)
            return;
        UnkEmmyEntryRef_le95f60* it = items();
        // The original reads the count again here, after the calls made since it was stored.
        asm("" : "+r"(it));
        do {
            it->~UnkEmmyEntryRef_le95f60();
            --n;
            ++it;
        } while (n != 0);
    }

    UnkEmmyActor_le95f60* FirstActor() const {
        if (count == 0)
            return nullptr;
        UnkEmmyEntryRef_le95f60 first(items()[0]);
        return first.ptr ? first.ptr->actor : nullptr;
    }
};

struct UnkEmmyRegistry_le95f60 {
    u8 pad_0x0[8];
    UnkEmmyList_le95f60 list;  // 0x8
};

// A copy of the scenario's list.
static inline UnkEmmyList_le95f60 ScenarioEmmys() {
    return reinterpret_cast<UnkEmmyRegistry_le95f60*>(g_unk_71726af0a8)->list;
}

// The minimap tunable's colour for the ring.
struct UnkMinimapColors_le95f60 {
    u8 pad_0x0[0x18c];
    UnkMinimapVec3 emmy_ring;  // 0x18c
};

inline void Grow(UnkMinimapRect& rect, const UnkMinimapVec2& by) {
    rect.min_x -= by.x;
    rect.min_y -= by.y;
    rect.max_x += by.x;
    rect.max_y += by.y;
}

inline bool Contains(const UnkMinimapRect& rect, const UnkMinimapVec2& point) {
    const bool from_left = point.x >= rect.min_x;
    const bool to_right = point.x <= rect.max_x;
    const bool from_below = point.y >= rect.min_y;
    const bool to_top = point.y <= rect.max_y;
    return from_left & to_right & from_below & to_top;
}

// CLEANUP(steering): barrier: in the list's destructor, keeps its second load of the count
void fn_7100e95f60(UnkMinimapManager_e9336c* self) {
    UnkEmmyList_le95f60 list = ScenarioEmmys();
    UnkEmmyActor_le95f60* emmy = list.FirstActor();
    const bool scenario_shown = self->scenario == *fn_7100de9bf8(g_unk_7101d47310);
    if (!emmy || !scenario_shown)
        return;

    const bool active = fn_710055b444(reinterpret_cast<UnkEmmyAIView*>(emmy)) && emmy->entity->IsActive();
    UnkMinimapRect area = self->bounds;
    Grow(area, UnkMinimapVec2(0.0f, 0.0f));
    UnkMinimapVec2 pos;
    {
        const base::math::Vector3 position = emmy->entity->Position();
        fn_710007b430(reinterpret_cast<base::math::CVector2D*>(&pos),
                      reinterpret_cast<const base::math::CVector3D*>(&position));
    }
    pos.y += -75.0f;
    const bool inside = Contains(area, pos);

    const CStrId& id = emmy->entity->id;
    UnkMinimapIconNode* node = FindOrAddNode(&self->records, &id);
    node->MoveAll(pos);

    UnkMinimapNodeItem* icon = node->Item(0);
    const bool shown = active & inside;
    icon->icon = self->data->icons.FindOrNull(g_unk_71727c8040);
    icon->BoxAroundCenter();
    if (shown)
        fn_7100eb7ff0(icon, 9, true, false);
    else
        fn_7100eb8654(reinterpret_cast<UnkMinimapItem_eb8654*>(icon));
    fn_7100eb7700(icon, shown, true, false);

    UnkMinimapNodeItem* ring = node->Item(2);
    ring->icon = self->data->icons.FindOrNull(g_unk_71727c8068);
    ring->box = icon->box;
    ring->color = reinterpret_cast<const UnkMinimapColors_le95f60&>(g_tunable_minimap_manager).emmy_ring;
    fn_7100eb7700(ring, shown, true, false);
    fn_7100eb7ff0(ring, 10, true, false);
    DrawNodeItem(self, ring);
    DrawNodeItem(self, icon);
}
