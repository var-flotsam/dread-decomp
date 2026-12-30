// GUI::CSamusMenuComposition's unit (1714): the event handler. On event kind 2 the menu is filled in from the
// player: the life, missile and power bomb counters, the energy fragments, Samus's portrait for the suit she
// wears, and the item buttons of each category, the one just acquired being picked out.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <stdio.h>

#include "base/BlockFreeList.h"
#include "base/UnkNodeOwner.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CBossAIComponent.h"
#include "game/CInventoryComponent.h"
#include "game/GUI/CAmiiboComposition.h"
#include "game/GUI/CDisplayObjectContainer.h"
#include "game/GUI/CLabel.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiEvent_b49.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkGuiSprite.h"
#include "game/UnkItemProperties.h"
#include "game/UnkModeFlags.h"
#include "game/UnkPlayer.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2747.h"
#include "game/UnkTU57.h"
#include "game/sound/SGUISoundEventsSelector.h"
#include "reflected/GUI/CPowerDescriptionButton.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;

__attribute__((visibility("hidden"))) extern CStrId g_unk_7172765d08;
extern UnkPropertyEx<> g_unk_7172759f98;  // ITEM_NONE

extern void* g_unk_7101a9e928[];  // the string list's vtable
extern char unk_7101a9e948[];     // its base's vtable

struct UnkStrListOwner_A6_b63;
void fn_7100b6f3c0(UnkStrListOwner_A6_b63* self);
struct UnkStrList_b6f;
void fn_7100b6f1a8(const char* text, const char* separator, UnkStrList_b6f* out);

struct UnkNamePart_lb6d740 {
    CRntString string;
    UnkNamePart_lb6d740* next;  // 0x30
    UnkNamePart_lb6d740* prev;  // 0x38
};

// The base part of a list of strings.
struct UnkNamePartsBase_lb6d740 {
    void** vtable;
    u32 count;
    UnkNamePart_lb6d740* head;  // 0x10
    UnkNamePart_lb6d740* tail;
    u32 flags;                    // 0x20
    base::IAllocator* allocator;  // 0x28
    base::IAllocator* pool_parent;

    UnkNamePartsBase_lb6d740() {
        vtable = reinterpret_cast<void**>(unk_7101a9e948 + 0x10);
        count = 0;
        head = nullptr;
        tail = nullptr;
        flags = 0x10;
        allocator = GetDefaultAllocator();
        pool_parent = nullptr;
    }
};

// The parts of a dotted name: a list of strings over a block pool.
struct UnkNameParts_lb6d740 : UnkNamePartsBase_lb6d740 {
    void* pool_vtable;                 // 0x38
    base::IAllocator* pool_allocator;  // 0x40
    BlockFreeList free_list;           // 0x48
    u32 used_blocks;                   // 0x70
    bool ignore_frees;                 // 0x74

    UnkNameParts_lb6d740() {
        vtable = g_unk_7101a9e928 + 2;
        pool_vtable = g_block_pool_vtable + 0x10;
        pool_allocator = nullptr;
        BlockFreeList_Construct(&free_list);
        used_blocks = 0;
        ignore_frees = false;
    }
    ~UnkNameParts_lb6d740() { fn_7100b6f3c0(reinterpret_cast<UnkStrListOwner_A6_b63*>(this)); }

    // The part at `n`, walking from the nearer end; null past the end.
    const CRntString* At(u32 n) const {
        if (n >= count)
            return nullptr;
        if (n < count / 2) {
            const UnkNamePart_lb6d740* node = head;
            for (u32 i = 0; i < n; ++i)
                node = node->next;
            return &node->string;
        }
        u32 left = count;
        const UnkNamePart_lb6d740* node = tail;
        while (--left != n)
            node = node->prev;
        return &node->string;
    }
};
static_assert(sizeof(UnkNameParts_lb6d740) == 0x78, "layout");

// A string id as a string.
struct UnkIdText_lb6d740 {
    alignas(8) u8 storage[sizeof(CRntString)];

    CRntString* Str() { return reinterpret_cast<CRntString*>(storage); }
    explicit UnkIdText_lb6d740(const CStrId& id) {
        CRntString_ConstructFromStrId(Str(), reinterpret_cast<const UnkPooledStrId*>(&id));
    }
    ~UnkIdText_lb6d740() { CRntString_Destroy(Str()); }
};

// The player's life, as the menu shows it.
struct UnkPlayerLife_lb6d740 {
    u8 pad_0x0[0x50];
    f32 max;      // 0x50
    f32 current;  // 0x54
    u8 pad_0x58[0x2c0];
    f32 fragments;        // 0x318
    bool fragments_full;  // 0x31c
};
static_assert(__builtin_offsetof(UnkPlayerLife_lb6d740, fragments_full) == 0x31c, "layout");

// An item's button in a category.
struct UnkMenuItem_lb6d740 {
    CStrId button_name;
    CStrId animation;    // 0x8: the button's animation when the player has the item; the default one if empty
    CGameBBPropID item;  // 0x10
};
static_assert(sizeof(UnkMenuItem_lb6d740) == 0x20, "layout");

struct UnkMenuCategory_lb6d740 {
    CStrId name;  // the path of the category's composition
    UnkMenuItem_lb6d740* items;
    u32 item_count;  // 0x10
    u8 pad_0x14[0x1c];
    UnkMenuCategory_lb6d740* next;  // 0x30

    UnkMenuItem_lb6d740* begin() { return items; }
    UnkMenuItem_lb6d740* end() { return items + item_count; }
};
static_assert(__builtin_offsetof(UnkMenuCategory_lb6d740, next) == 0x30, "layout");

struct UnkMenuList_lb6d740 {
    u8 pad_0x0[0x250];
    CStrId selected_name;  // 0x250
};

struct UnkSamusMenu_lb6d740 {
    u8 pad_0x0[0x190];
    CRntString focus_path;  // 0x190
    u8 pad_0x1c0[0x70];
    CStrId acquired_item;  // 0x230: the item the menu was opened for
    u8 pad_0x238[0x48];
    UnkMenuCategory_lb6d740* categories;  // 0x280
    u8 pad_0x288[0x78];
    UnkMenuList_lb6d740* focused_list;  // 0x300
    f32 description_timer;              // 0x308
    UnkGuiDisplayObject* field_0x310;
    UnkGuiDisplayObject* field_0x318;
    UnkGuiDisplayObject* field_0x320;
    UnkGuiDisplayObject* field_0x328;
    UnkGuiDisplayObject* field_0x330;

    void SetFocusPath(CRntString path) { CRntString_Assign(&focus_path, &path); }
};
static_assert(__builtin_offsetof(UnkSamusMenu_lb6d740, categories) == 0x280, "layout");
static_assert(__builtin_offsetof(UnkSamusMenu_lb6d740, field_0x330) == 0x330, "layout");

// The object if it is of the class, else null.
template <class T, const base::reflection::CClass* (*Class)()>
static inline T* As(UnkGuiDisplayObject* object) {
    return object && fn_710009d50c(object->GetClass(), Class()) ? reinterpret_cast<T*>(object) : nullptr;
}

template <class T, const base::reflection::CClass* (*Class)()>
static inline T* FindChild(UnkGuiDisplayObjectContainer* container, const char* name) {
    return As<T, Class>(fn_71011d94d4(container, CStrId(name, true)));
}

static inline UnkGuiDisplayObject* FindByPath(UnkGuiDisplayObject* object, const CRntString& path) {
    return fn_71011d9508(object, &path.data);
}

// Plays the object's animation of that name (vf_0x1e8).
static inline void PlayAnimation(UnkGuiDisplayObject* object, const char* name) {
    using Function = void (*)(UnkGuiDisplayObject*, const char*, bool);
    (*reinterpret_cast<Function**>(object))[0x1e8 / 8](object, name, false);
}

static inline const char* TextOf(const CRntString& string) { return string.data ? string.data : g_empty_text; }

// The id's text as a path, counting the read.
static inline const char* const* PathOf(const CStrId& id) {
    ++id.data->reads;
    return &id.data->string.data;
}

// An item's qualified id, built on first use.
static inline const CGameBBPropID& ItemId(UnkPropertyEx<>& item) {
    CGameBBPropID& qid = ItemQualifiedId(item);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(item), CStrId::Empty());
    return qid;
}

static inline bool HasItem(UnkInventory* inventory, UnkPropertyEx<>& item) {
    return fn_71011428bc(inventory, ItemId(item));
}

static inline s32 ItemAmount(UnkInventory* inventory, UnkPropertyEx<>& item) {
    return (s32)fn_7101142928(inventory, ItemId(item));
}

static inline void SetLabelText(UnkGuiLabel* label, const char* text) {
    CStrId id(text, true);
    fn_71011ecfbc(label, id);
}

static inline void SetDescription(UnkGuiDisplayObject* button, const char* text) {
    CRntString_AssignCString(
        &As<GUI::CPowerDescriptionButton, GUI::CPowerDescriptionButton::refl_GetClass>(button)->sPowerDescription, text);
}

// CLEANUP(steering): barrier: keeps the list, the count of items shown and the empty text in registers
void fn_7100b6d740(UnkSamusMenu_lb6d740* self, UnkGuiEvent_b49* event) {
    UnkGuiDisplayObjectContainer* menu = reinterpret_cast<UnkGuiDisplayObjectContainer*>(self);
    fn_71011d99e4(menu, event);
    if (event->kind != 2)
        return;

    PlayAnimation(menu, "Ornaments_SamusMenu");
    if (auto* overlay = FindChild<UnkGuiDisplayObjectContainer, fn_71011d7b84>(menu, "CTROverlayComposition"))
        PlayAnimation(overlay, "OnLoop");

    UnkPlayer* player = fn_7100dec788(g_unk_7101d47310);
    UnkInventory* inventory = player ? player->inventory : nullptr;
    const bool has_hyper_beam = HasItem(inventory, g_unk_717275a718);

    if (auto* content = FindChild<UnkGuiDisplayObjectContainer, fn_71011d7b84>(menu, "Content")) {
        if (auto* label = FindChild<UnkGuiLabel, fn_71011e8dfc>(content, "LifeLabel")) {
            if (auto* life = reinterpret_cast<UnkPlayerLife_lb6d740*>(player->field_0x1c0)) {
                char text[64];
                sprintf(text, "%i/%i", (s32)life->current, (s32)life->max);
                SetLabelText(label, text);
            }
        }

        if (auto* label = FindChild<UnkGuiLabel, fn_71011e8dfc>(content, "MissileLabel")) {
            if (HasItem(inventory, g_unk_717275a418)) {
                fn_71011cdce8(label, false);
                if (auto* icon = FindChild<UnkGuiSprite, fn_71011f6890>(content, "MissileIcon"))
                    fn_71011cdce8(icon, false);
            } else {
                const s32 current = ItemAmount(inventory, g_unk_717275a1d8);
                const s32 max = ItemAmount(inventory, g_unk_717275a218);
                char text[64];
                sprintf(text, "%i / %i", current, max);
                SetLabelText(label, text);
            }
        }

        if (auto* label = FindChild<UnkGuiLabel, fn_71011e8dfc>(content, "BombLabel")) {
            if (HasItem(inventory, g_unk_717275a418)) {
                fn_71011cdce8(label, false);
                if (auto* icon = FindChild<UnkGuiSprite, fn_71011f6890>(content, "BombIcon"))
                    fn_71011cdce8(icon, false);
            } else {
                s32 current = 0;
                s32 max = 0;
                if (!has_hyper_beam) {
                    current = ItemAmount(inventory, g_unk_717275a258);
                    max = ItemAmount(inventory, g_unk_717275a298);
                }
                if (max > 0) {
                    char text[64];
                    sprintf(text, "%i / %i", current, max);
                    fn_71011cdc30(label, true);
                    SetLabelText(label, text);
                    if (auto* icon = FindChild<UnkGuiSprite, fn_71011f6890>(content, "BombIcon")) {
                        fn_71011cdc30(icon, true);
                        const bool known = HasItem(inventory, g_unk_717275a818);
                        const CStrId known_image("CZDR-RWK/PBICON", true);
                        const CStrId unknown_image("CZDR-RWK/PBICON_UNKNOWN", true);
                        fn_71011f8bdc(icon, known ? known_image : unknown_image);
                    }
                } else {
                    fn_71011cdc30(label, false);
                    if (auto* icon = FindChild<UnkGuiSprite, fn_71011f6890>(content, "BombIcon"))
                        fn_71011cdc30(icon, false);
                }
            }
        }

        if (auto* sprite = FindChild<UnkGuiSprite, fn_71011f6890>(content, "STATS-ENERGYFRAGMENTS")) {
            if (auto* life = reinterpret_cast<UnkPlayerLife_lb6d740*>(player->field_0x1c0)) {
                CRntString name("SamusEnergyFragments_");
                if (life->fragments_full)
                    CRntString_AppendCString(&name, "FULL");
                else
                    fn_710007f634(&name, (s32)life->fragments);
                PlayAnimation(sprite, TextOf(name));
            }
        }
    }

    bool has_gravity = false;
    bool has_varia = false;
    if (auto* portrait = FindChild<UnkGuiDisplayObjectContainer, fn_71011d7b84>(menu, "PORTRAITCAM_SAMUS")) {
        if (HasItem(inventory, g_unk_717275a418)) {
            PlayAnimation(portrait, "SamusPortrait_Hyper");
            has_gravity = true;
        } else if (HasItem(inventory, g_unk_717275a458)) {
            const CStrId suit = ItemId(g_unk_717275a458).id;
            if (self->acquired_item == suit)
                PlayAnimation(portrait, "SamusPortrait_Varia_to_Gravity");
            else
                PlayAnimation(portrait, "SamusPortrait_Gravity");
            has_gravity = true;
        } else if (HasItem(inventory, g_unk_717275a498)) {
            const CStrId suit = ItemId(g_unk_717275a498).id;
            if (self->acquired_item == suit)
                PlayAnimation(portrait, "SamusPortrait_Power_to_Varia");
            else
                PlayAnimation(portrait, "SamusPortrait_Varia");
            has_varia = true;
        } else {
            PlayAnimation(portrait, "SamusPortrait_Power");
        }
        fn_71011cd5a0(portrait);
    }

    CRntString focus_path("Content.INVCAT_BEAMS.BeamsListComposition");
    CRntString focus_button("PowerButton");
    self->focused_list = nullptr;

    for (UnkMenuCategory_lb6d740* category = self->categories; category; category = category->next) {
        auto* container = As<UnkGuiDisplayObjectContainer, fn_71011d7b84>(FindByPath(menu, category->name.Text()));
        if (!container)
            continue;

        PlayAnimation(container, "OnSelectionLost");
        UnkMenuList_lb6d740* list = nullptr;
        u32 shown = 0;
        for (UnkMenuItem_lb6d740* item = category->begin(); item != category->end(); ++item) {
            auto* button = As<UnkGuiDisplayObject, fn_71011be400>(fn_71011d9508(container, PathOf(item->button_name)));
            if (!button)
                continue;

            if (!list) {
                list = As<UnkMenuList_lb6d740, fn_71011fe904>(button->field_0x120);
                if (!self->focused_list)
                    self->focused_list = list;
            }

            // With the hyper beam there are no missiles, and only the power beam is left.
            if (category->name == CStrId("Content.INVCAT_MISSILE", true) && has_hyper_beam) {
                fn_71011cdce8(button, false);
                continue;
            }
            if (category->name == CStrId("Content.INVCAT_BEAMS", true) && has_hyper_beam &&
                !(item->button_name == CStrId("BeamsListComposition.PowerButton", true))) {
                fn_71011cdce8(button, false);
                continue;
            }

            if (item->item.id == ItemId(g_unk_717275a898).id)
                PlayAnimation(button, "Default");
            if (item->item.id == ItemId(g_unk_7172759f98).id) {
                fn_71011cdce8(button, true);
                ++shown;
                PlayAnimation(button, "Default");
                continue;
            }

            // Keeps the list, the count of items shown and the empty text in registers through the loop.
            asm("" : "+r"(container));
            if (fn_71011428bc(inventory, item->item)) {
                fn_71011cdce8(button, true);
                ++shown;
                if (item->animation.data != &g_string_pool->empty)
                    PlayAnimation(button, item->animation.Text());
                else
                    PlayAnimation(button, "Default");

                if (item->button_name == CStrId("MiscListComposition.DoubleButton", true)) {
                    if (HasItem(inventory, g_unk_717275a958)) {
                        if (has_gravity)
                            SetDescription(button, "#GUI_SAMUSMENU_DESCR_SPACE_JUMP_GRAVITY");
                        else if (has_varia)
                            SetDescription(button, "#GUI_SAMUSMENU_DESCR_SPACE_JUMP_VARIA");
                    } else if (HasItem(inventory, g_unk_717275a898)) {
                        if (has_gravity)
                            SetDescription(button, "#GUI_SAMUSMENU_DESCR_DOUBLE_JUMP_GRAVITY");
                        else if (has_varia)
                            SetDescription(button, "#GUI_SAMUSMENU_DESCR_DOUBLE_JUMP_VARIA");
                    }
                }

                if (self->acquired_item == item->item.id) {
                    self->description_timer = 2.0f;
                    self->focused_list = list;
                    fn_710002fd10(&g_unk_717271e8f8->field_0xca8, &g_unk_7172765d08);
                    UnkNameParts_lb6d740 parts;
                    fn_7100b6f1a8(item->button_name.Text(), ".", reinterpret_cast<UnkStrList_b6f*>(&parts));
                    CRntString_Assign(&focus_path, UnkIdText_lb6d740(category->name).Str());
                    CRntString_AppendCString(&focus_path, ".");
                    CRntString_Append(&focus_path, parts.At(0));
                    CRntString_Assign(&focus_button, parts.At(1));
                    PlayAnimation(button, "RecentlyAcquiredLoop");
                    fn_71011cdc30(self->field_0x310, false);
                    fn_71011cdc30(self->field_0x318, false);
                } else {
                    PlayAnimation(button, "RecentlyAcquiredHide");
                }
            } else if (item->animation.data == &g_string_pool->empty) {
                fn_71011cdce8(button, false);
            }
        }

        if (shown) {
            fn_71011cdce8(container, true);
            PlayAnimation(container, "OnShow");
        } else {
            fn_71011cdce8(container, false);
        }
    }

    self->SetFocusPath(focus_path);
    {
        CStrId name(TextOf(focus_button), true);
        self->focused_list->selected_name.ReleaseAndTake(name);
    }

    const bool hidden = g_unk_71726bc570->field_0xb8;
    if (self->field_0x320)
        fn_71011cdc30(self->field_0x320, !hidden);
    if (self->field_0x328)
        fn_71011cdc30(self->field_0x328, !hidden);
    if (self->field_0x330)
        fn_71011cdc30(self->field_0x330, !hidden);

    fn_7100fc9d78(g_unk_717275c380, &g_unk_71729f0178, self);
}
