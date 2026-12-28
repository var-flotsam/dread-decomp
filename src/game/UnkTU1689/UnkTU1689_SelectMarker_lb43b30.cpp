// The map menu's unit (tools/tu_map.py unit 1689, hint GUI::CMapMenuController): changes the marker under the cursor:
// takes the old one's highlight off, highlights the new one and writes its description, or that of the icon kind
// shown when there is none, then refreshes the menu's buttons.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/core/CAsset.h"
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/GUI/CAmiiboComposition.h"
#include "game/UnkGameManager.h"
#include "game/UnkMapMenuController.h"
#include "game/UnkTU0.h"
#include "game/UnkTU1689.h"
#include "game/UnkTU2566.h"
#include "game/UnkTU2567.h"
#include "game/UnkTU2733.h"
#include "game/UnkTU57.h"
#include "game/sound/SGUISoundEventsSelector.h"
#include "types.h"

using base::global::CRntString;
using base::global::CRntVector;
using base::global::CStrId;

namespace base {
struct UnkStrIdVec;
}
struct UnkEnumType;
struct UnkMapMenuTeleport_lb44344;
struct UnkMinimapIds;
struct UnkMinimapItem_eb7cb8;

CStrId fn_7100e68f44(const CStrId* kind, base::UnkStrIdVec* kinds);  // the menu's icon for a kind, and its kinds
void fn_7100eb7cb8(UnkMinimapItem_eb7cb8* item, bool a, bool b);     // highlights a map item, or stops it
bool CMinimapManager_ContainsIdInD642c8List(UnkMinimapIds* self, const u64* id);
void UpdateMapMenuTeleportButtonLabels(UnkMapMenuTeleport_lb44344* self);

extern UnkEnumType g_unk_71729f0220;
extern CStrId g_unk_7172763d80 __attribute__((visibility("hidden")));  // the text of a kind not known yet
extern u8 g_unk_7172763d58 __attribute__((visibility("hidden")));      // bit 0: no sound for the next change

// An icon's definition.
struct UnkMapIcon_lb43b30 {
    CStrId kind;
    u8 pad_0x8[0x10];
    CStrId description;  // 0x18
    CRntString name;     // 0x20
    u8 pad_0x50[0x78];
};
static_assert(sizeof(UnkMapIcon_lb43b30) == 0xc8, "layout");

struct UnkMapIcons_lb43b30 {
    UnkMapIcon_lb43b30* values;
    CStrId* kinds;
    u32 count;

    UnkMapIcon_lb43b30* End() { return &values[count]; }
    UnkMapIcon_lb43b30* Find(const CStrId& kind) {
        for (u64 i = 0; i < count; ++i)
            if (kinds[i].data == kind.data)
                return &values[i];
        return End();
    }
    UnkMapIcon_lb43b30* FindOrNull(const CStrId& kind) {
        UnkMapIcon_lb43b30* icon = Find(kind);
        return icon == End() ? nullptr : icon;
    }
};

// A list of icon kinds.
struct UnkMapKinds_lb43b30 : CRntVector<CStrId> {
    UnkMapKinds_lb43b30() : CRntVector<CStrId>(0xf) {}
    ~UnkMapKinds_lb43b30() { Free(); }

    base::UnkStrIdVec* List() { return reinterpret_cast<base::UnkStrIdVec*>(this); }
};

// The map's definition: an asset that holds the icons.
struct UnkMapDef_lb43b30 {
    u8 pad_0x0[0x54];
    s32 ref_count;  // 0x54
    u8 pad_0x58[0x50];
    UnkMapIcons_lb43b30 icons;  // 0xa8
};

// A counted reference to the map's definition.
struct UnkMapDefRef_lb43b30 {
    UnkMapDef_lb43b30* def;

    explicit UnkMapDefRef_lb43b30(UnkMapDef_lb43b30* def_) : def(def_) {
        if (def)
            ++def->ref_count;
    }
    ~UnkMapDefRef_lb43b30() {
        if (def && --def->ref_count == 0)
            fn_710001737c(reinterpret_cast<base::core::CAsset*>(def));
    }
};

struct UnkMinimap_lb43b30 {
    u8 pad_0x0[0x60];
    UnkMapDef_lb43b30* def;  // 0x60

    bool IsUnknown(const CStrId& kind) {
        return CMinimapManager_ContainsIdInD642c8List(reinterpret_cast<UnkMinimapIds*>(this),
                                                      reinterpret_cast<const u64*>(&kind));
    }
    UnkMapDefRef_lb43b30 Def() const { return UnkMapDefRef_lb43b30(def); }
};

// One item of a marker, four-byte aligned.
struct __attribute__((packed, aligned(4))) UnkMapItem_lb43b30 {
    UnkMapIcon_lb43b30* icon;
    u8 pad_0x8[0x570];

    void Highlight(bool on) { fn_7100eb7cb8(reinterpret_cast<UnkMinimapItem_eb7cb8*>(this), on, false); }
};
static_assert(sizeof(UnkMapItem_lb43b30) == 0x578, "layout");

// A marker's items, built up to `count` so far, and the id of its state.
struct UnkMapMarker_lb43b30 {
    u32 count;
    alignas(4) u8 storage[4 * sizeof(UnkMapItem_lb43b30)];  // 0x4
    CStrId state;                                           // 0x15e8

    UnkMapItem_lb43b30* items() { return reinterpret_cast<UnkMapItem_lb43b30*>(storage); }

    // The item at `index`, built first with those before it.
    UnkMapItem_lb43b30& At(u32 index) {
        const u32 needed = index + 1;
        if (needed > count) {
            for (u32 i = count; i < needed; ++i)
                fn_7100eb7680(&items()[i]);
            count = needed;
        }
        return items()[index];
    }
};
static_assert(__builtin_offsetof(UnkMapMarker_lb43b30, state) == 0x15e8, "layout");

struct UnkMenuEntry_lb43b30 {
    u8 pad_0x0[0x10];
    s32 entry;  // 0x10
};

struct UnkMapMenu_lb43b30 {
    u8 pad_0x0[0x4a8];
    CStrId marker;       // 0x4a8: the marker under the cursor
    u32 item;            // 0x4b0: which of its items
    bool field_0x4b4;    // 0x4b4
    u8 pad_0x4b5[0x13];
    f32 closing;         // 0x4c8
    u8 pad_0x4cc[0x4];
    CRntString text;     // 0x4d0: the description shown
    u8 pad_0x500[0x3b8];
    CRntVector<CStrId> shown_kinds;  // 0x8b8
    CStrId shown_name;               // 0x8e0
    u8 pad_0x8e8;
    bool teleporting;  // 0x8e9
    u8 pad_0x8ea[0x3e];
    UnkMenuEntry_lb43b30* pending;  // 0x928
    u8 pad_0x930[0x8c];
    s32 entry;  // 0x9bc

    void ClearMarker() {
        marker.Reset();
        item = 0;
    }
    void SetText(const CRntString& to) { CRntString_Assign(&text, &to); }
    s32 Entry() const {
        if (entry != 0x7fffffff)
            return entry;
        return pending ? pending->entry : 0x7fffffff;
    }
};
static_assert(__builtin_offsetof(UnkMapMenu_lb43b30, text) == 0x4d0, "layout");
static_assert(__builtin_offsetof(UnkMapMenu_lb43b30, shown_name) == 0x8e0, "layout");
static_assert(__builtin_offsetof(UnkMapMenu_lb43b30, entry) == 0x9bc, "layout");

// An id's text, counting the read.
inline const CRntString& IdText(const CStrId& id) {
    ++id.data->reads;
    return id.data->string;
}

inline bool IsEmpty(const CStrId& id) {
    return id.data == &g_string_pool->empty;
}

inline UnkMapMarker_lb43b30* FindMarker(UnkMinimap_lb43b30* map, CStrId* id) {
    return static_cast<UnkMapMarker_lb43b30*>(fn_7100e94428(map, id));
}

inline UnkLanguage* GetLanguage() {
    UnkLanguage* language = g_unk_7101d47358;
    if (!language) {
        language = static_cast<UnkLanguage*>(AllocateObject(0x2068, 0x3f));
        fn_710119c020(language);
        g_unk_7101d47358 = language;
    }
    return language;
}

inline s32 LanguageIndex(UnkLanguage* language) {
    return reinterpret_cast<const s32*>(language)[0x2060 / 4];
}

// Writes the marker's description, with its state when it has one.
static inline void Describe(UnkMapMenu_lb43b30* self, UnkMinimap_lb43b30* map, UnkMapMarker_lb43b30* marker,
                            UnkMapItem_lb43b30& item) {
    self->SetText(map->IsUnknown(item.icon->kind) ? IdText(g_unk_7172763d80) : IdText(item.icon->description));
    if (IsEmpty(marker->state))
        return;
    if (marker->state.data->Key() == 0x4293c63b1458c385) {
        UnkMapKinds_lb43b30 kinds;
        const CStrId name = fn_7100e68f44(&item.icon->kind, kinds.List());
        if (!IsEmpty(name))
            self->SetText(IdText(fn_7100e68f44(&item.icon->kind, kinds.List())));
    }
    CRntString_AppendCString(&self->text, "# #MAP_STATE_BEGIN#");
    CRntString_Append(&self->text, &IdText(marker->state));
    const CRntString* icon_name = &item.icon->name;
    if (CRntString_Contains(icon_name, fn_710119bdac(LanguageIndex(GetLanguage()))))
        CRntString_AppendCString(&self->text, "_FEMALE");
    if (fn_710119c9f4(GetLanguage()) != 14)
        CRntString_AppendCString(&self->text, "##MAP_STATE_END");
}

void fn_7100b43b30(UnkMapMenuController* menu, const CStrId* id, u32 item_index) {
    auto* self = reinterpret_cast<UnkMapMenu_lb43b30*>(menu);
    auto* map = static_cast<UnkMinimap_lb43b30*>(g_unk_7101d47310->field_0x2228);
    if (self->marker.data == id->data && self->item == item_index)
        return;

    self->SetText(g_empty_rnt_string);
    if (!IsEmpty(self->marker)) {
        if (UnkMapMarker_lb43b30* marker = FindMarker(map, &self->marker)) {
            marker->At(self->item).Highlight(false);
            marker->At(2).Highlight(false);
        }
        self->ClearMarker();
    }
    if (self->closing < 0.75f) {
        self->marker = *id;
        if (!IsEmpty(*id))
            self->item = item_index;
        self->SetText(g_empty_rnt_string);
        if (!IsEmpty(self->marker)) {
            UnkMapMarker_lb43b30* marker = FindMarker(map, &self->marker);
            UnkMapItem_lb43b30* item = marker ? &marker->At(self->item) : nullptr;
            if (item && item->icon && !IsEmpty(item->icon->description)) {
                Describe(self, map, marker, *item);
                item->Highlight(true);
                marker->At(2).Highlight(true);
            } else {
                self->ClearMarker();
            }
            if (!(g_unk_7172763d58 & 1))
                fn_7100fc9d78(g_unk_717275c380, reinterpret_cast<UnkStateKey*>(&g_unk_71729f0220), self);
        }
    }

    self->field_0x4b4 = false;
    if ((!self->text.data || !*self->text.data) && self->shown_kinds.count != 0) {
        if (map->IsUnknown(self->shown_kinds.data[0]))
            self->SetText(IdText(g_unk_7172763d80));
        else if (!IsEmpty(self->shown_name))
            self->SetText(IdText(self->shown_name));
        else if (UnkMapIcon_lb43b30* icon = map->Def().def->icons.FindOrNull(self->shown_kinds.data[0]))
            self->SetText(IdText(icon->description));
    }
    if (self->teleporting)
        UpdateMapMenuTeleportButtonLabels(reinterpret_cast<UnkMapMenuTeleport_lb44344*>(self));
    else
        fn_7100b3e5ac(reinterpret_cast<UnkMapMenuControllerClose*>(self), self->Entry(), 0);
}
