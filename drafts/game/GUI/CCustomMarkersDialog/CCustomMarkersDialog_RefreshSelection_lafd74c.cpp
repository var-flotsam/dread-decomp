// GUI::CCustomMarkersDialog's unit (tools/tu_map.py unit 1660): clears the selected marker, applies the
// current profile's entry (fn_7100afd628) to the map menu and, with nothing selected, takes the map
// menu's own id.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/core/CAsset.h"
#include "base/global/CStrId.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU2564.h"
#include "types.h"

using base::global::CStrId;

struct UnkMapMenuController_b3d16c;
struct UnkMapMenuController_b47a3;
struct UnkMarkersDialog_lafda88;

void* fn_7100afd628();
void fn_7100b3d16c(UnkMapMenuController_b3d16c* self, const CStrId* id, u32 arg);
void* fn_7100b41fac(UnkMapMenuController_b47a3* self);

struct UnkMarkerItem_lafd74c {
    u8 data[0xc8];
};

// A counted table of items keyed by a 64-bit id.
struct UnkMarkerTable_lafd74c {
    base::core::CAsset base;
    u8 pad_0x58[0xa8 - 0x58];
    UnkMarkerItem_lafd74c* items;  // 0xa8
    u64* keys;                     // 0xb0
    u32 count;                     // 0xb8

    UnkMarkerItem_lafd74c* End() { return &items[count]; }
    UnkMarkerItem_lafd74c* Find(const CStrId& id) {
        for (u32 i = 0; i < count; ++i) {
            if (keys[i] == reinterpret_cast<const u64&>(id))
                return &items[i];
        }
        return End();
    }
    UnkMarkerItem_lafd74c* Get(const CStrId& id) {
        UnkMarkerItem_lafd74c* item = Find(id);
        return item == End() ? nullptr : item;
    }
};

// A counted reference to the table.
struct UnkMarkerTableRef_lafd74c {
    UnkMarkerTable_lafd74c* ptr;

    explicit UnkMarkerTableRef_lafd74c(UnkMarkerTable_lafd74c* table) : ptr(table) {
        if (ptr)
            ++ptr->base.ref_count;
    }
    ~UnkMarkerTableRef_lafd74c() {
        if (ptr && --ptr->base.ref_count == 0)
            fn_710001737c(&ptr->base);
    }
};

struct UnkMarkerMapMenu_lafd74c {
    u8 pad_0x0[0x4a8];
    CStrId field_0x4a8;
    u32 field_0x4b0;
};

struct UnkMarkerMapMenuSlot_lafd74c {
    u8 pad_0x0[0x10];
    UnkMarkerMapMenu_lafd74c* field_0x10;
};

struct UnkMarkerState_lafd74c {
    UnkMarkerMapMenuSlot_lafd74c* field_0x0;
    u8 pad_0x8[0x290 - 0x8];
    CStrId field_0x290;
    u32 field_0x298;
};

struct UnkMarkerWorld_lafd74c {
    u8 pad_0x0[0x60];
    UnkMarkerTable_lafd74c* field_0x60;
    u8 pad_0x68[0xd63f40 - 0x68];
    UnkMarkerState_lafd74c field_0xd63f40;
};

struct UnkMarkerEntry_lafd74c {
    u32 field_0x0;
    s32 field_0x4;
    CStrId field_0x8;
};

struct __attribute__((packed, aligned(4))) UnkMarkerShown_lafd74c {
    u32 field_0x0;
    UnkMarkerItem_lafd74c* field_0x4;
};

struct UnkMarkersSelection_lafd74c {
    u8 pad_0x0[0x288];
    CStrId field_0x288;
    u32 field_0x290;
    s32 field_0x294;
    u8 pad_0x298[0x29d - 0x298];
    bool field_0x29d;
};

void fn_7100afd74c(UnkMarkersDialog_lafda88* dialog) {
    auto* self = reinterpret_cast<UnkMarkersSelection_lafd74c*>(dialog);
    self->field_0x29d = false;
    self->field_0x288.Reset();

    auto* world = static_cast<UnkMarkerWorld_lafd74c*>(g_unk_7101d47310->field_0x2228);
    UnkMarkerState_lafd74c* state = &world->field_0xd63f40;
    UnkMarkerMapMenu_lafd74c* menu = state->field_0x0 ? state->field_0x0->field_0x10 : nullptr;

    self->field_0x294 = -1;
    if (auto* entry = static_cast<UnkMarkerEntry_lafd74c*>(fn_7100afd628())) {
        state->field_0x290 = entry->field_0x8;
        state->field_0x298 = 0;
        self->field_0x294 = entry->field_0x4;
        fn_7100b3d16c(reinterpret_cast<UnkMapMenuController_b3d16c*>(menu), &entry->field_0x8, 0);
    }

    const base::global::StringPoolEntry* empty = &g_string_pool->empty;
    CStrId id(menu->field_0x4a8);
    if ((empty != id.data) & (self->field_0x294 == -1)) {
        const base::global::StringPoolEntry* none = GameManagerIdTable().field_0x1f00.data;
        UnkMarkerItem_lafd74c* item;
        {
            UnkMarkerTableRef_lafd74c table(world->field_0x60);
            item = table.ptr->Get(g_unk_71727c8040);
        }
        if (id.data != none) {
            auto* shown = static_cast<UnkMarkerShown_lafd74c*>(
                fn_7100b41fac(reinterpret_cast<UnkMapMenuController_b47a3*>(menu)));
            if (shown->field_0x4 != item) {
                self->field_0x288 = id;
                self->field_0x290 = menu->field_0x4b0;
            }
        }
    }
}
