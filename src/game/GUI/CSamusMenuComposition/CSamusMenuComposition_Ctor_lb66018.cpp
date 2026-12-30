// GUI::CSamusMenuComposition's unit (1714): the constructor. After the container's constructor it builds the
// members and fills the two dictionaries: the item buttons of each inventory category, and the colour of each
// category's list.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntDictionary.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/CVector4D.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkItemProperties.h"
#include "types.h"

using base::global::CRntDictionary;
using base::global::CRntVector;
using base::global::CStrId;
using base::math::UnkVector4D;

extern UnkPropertyEx<> g_unk_7172759f98;  // ITEM_NONE

extern void* g_unk_7101a9e6b8[];  // the class vtable

u32 fn_7100b6fd00(void* self, void* args);

// An item's button in a category.
struct UnkMenuItem_b66018 {
    CStrId button_name;
    CStrId animation;    // 0x8: the button's animation when the player has the item; the default one if empty
    CGameBBPropID item;  // 0x10

    UnkMenuItem_b66018(CStrId button_name, CGameBBPropID item, CStrId animation);  // fn_7100b6cf00
};
static_assert(sizeof(UnkMenuItem_b66018) == 0x20, "layout");

// A category's items.
struct UnkMenuItems_b66018 : CRntVector<UnkMenuItem_b66018> {
    UnkMenuItems_b66018() : CRntVector(0xf) {}
};

// The push of an item, out of line.
void fn_7100b6cd4c(UnkMenuItems_b66018* self, const UnkMenuItem_b66018& item);

// A colour, assigned out of line (fn_710007b518).
struct UnkMenuColor_b66018 : UnkVector4D {
    UnkMenuColor_b66018() {}
    UnkMenuColor_b66018(const UnkMenuColor_b66018& other) = default;
    using UnkVector4D::UnkVector4D;
    UnkMenuColor_b66018& operator=(const UnkMenuColor_b66018& other) asm("fn_710007b518");
};

// The mode a list's colour is applied with, and the colour's slot.
struct UnkMenuColorSlot_b66018 {
    u32 mode;
    u32 slot;
};

// The colour of a category's list.
struct UnkMenuColors_b66018 {
    UnkMenuColorSlot_b66018 slot;
    UnkMenuColor_b66018 color;

    UnkMenuColors_b66018() : slot() {}
    UnkMenuColors_b66018(UnkMenuColorSlot_b66018 slot, UnkMenuColor_b66018 color) {
        this->slot = slot;
        this->color = color;
    }
};
static_assert(sizeof(UnkMenuColors_b66018) == 0x18, "layout");

struct UnkMenuEntryList_b0101;
// The destructor of a category's name and items, out of line.
void fn_7100b6fd18(UnkMenuEntryList_b0101* self);

// A dictionary by name whose buckets are made at once.
template <class V>
struct UnkMenuDictionary_b66018 : CRntDictionary<CStrId, V> {
    using TNode = typename CRntDictionary<CStrId, V>::TNode;

    inline UnkMenuDictionary_b66018() : CRntDictionary<CStrId, V>(0xe) { this->ResizeBuckets(11); }

    // Adds a node for key with a default value.
    TNode* Add(const CStrId& key) {
        TNode** bucket = nullptr;
        if (this->buckets.count != 0) {
            u32 index = key.Hash() % this->buckets.capacity;
            bucket = this->buckets.data + index;
        }
        TNode* old = *bucket;
        auto* node = static_cast<TNode*>(this->allocator->Allocate(sizeof(TNode), 8, this->flags));
        if (node)
            new (node) TNode{key, V(), nullptr, nullptr, nullptr};
        node->bucket_next = old;
        *bucket = node;
        if (!this->first)
            this->first = node;
        else if (this->last) {
            node->Prev() = this->last;
            this->last->Next() = node;
        }
        this->last = node;
        ++this->count;
        return node;
    }

    // Destroys and frees every node; the buckets stay, emptied.
    void Clear() {
        if (this->count == 0)
            return;
        for (TNode* node = this->first; node;) {
            TNode* next = node->next;
            fn_7100b6fd18(reinterpret_cast<UnkMenuEntryList_b0101*>(node));
            this->allocator->Free(node);
            node = next;
        }
        __builtin_memset(this->buckets.data, 0, (u64)this->buckets.capacity * sizeof(TNode*));
        this->count = 0;
        this->last = nullptr;
        this->first = nullptr;
    }

    V& operator[](const CStrId& key) { return this->FindNode(key)->value; }
};

// A callback bound to its owner.
struct UnkMenuCallback_b66018 {
    void* field_0x0;
    void* owner;
    u32 (*function)(void*, void*);

    UnkMenuCallback_b66018(void* owner, u32 (*function)(void*, void*))
        : field_0x0(nullptr), owner(owner), function(function) {}
};

struct UnkSamusMenuComposition_b66018 {
    void** vtable;
    u8 pad_0x8[0x228];
    CStrId acquired_item;  // 0x230: the item the menu was opened for
    CStrId field_0x238;
    UnkMenuDictionary_b66018<UnkMenuItems_b66018> categories;  // 0x240
    UnkMenuDictionary_b66018<UnkMenuColors_b66018> colors;     // 0x288
    CStrId focused_name;                                       // 0x2d0
    void* form_sprite;                                         // 0x2d8
    UnkMenuCallback_b66018 callback;                           // 0x2e0
    bool field_0x2f8;
    void* focused_list;     // 0x300
    f32 description_timer;  // 0x308
    void* field_0x310;
    void* field_0x318;
    void* field_0x320;
    void* field_0x328;
    void* field_0x330;
};
static_assert(__builtin_offsetof(UnkSamusMenuComposition_b66018, field_0x330) == 0x330, "layout");

// An item's qualified id, built on first use.
static inline const CGameBBPropID& ItemId(UnkPropertyEx<>& item) {
    CGameBBPropID& qid = ItemQualifiedId(item);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(item), CStrId::Empty());
    return qid;
}

// NON_MATCHING(minor): order only: one compare two places early among the stores that set up the first dictionary.
void fn_7100b66018(UnkSamusMenuComposition_b66018* self) {
    fn_71011d8d24(self);
    self->vtable = g_unk_7101a9e6b8 + 2;
    new (&self->acquired_item) CStrId(CStrId::Empty());
    new (&self->field_0x238) CStrId(CStrId::Empty());
    new (&self->categories) UnkMenuDictionary_b66018<UnkMenuItems_b66018>();
    new (&self->colors) UnkMenuDictionary_b66018<UnkMenuColors_b66018>();
    new (&self->focused_name) CStrId();
    new (&self->callback) UnkMenuCallback_b66018(self, fn_7100b6fd00);
    self->field_0x2f8 = false;
    self->focused_list = nullptr;
    self->description_timer = -1.0f;
    self->field_0x310 = nullptr;
    self->field_0x318 = nullptr;
    self->field_0x320 = nullptr;
    self->field_0x328 = nullptr;
    self->field_0x330 = nullptr;

    self->categories.Clear();

    self->categories.Add(CStrId("Content.INVCAT_BEAMS", true));
    fn_7100b6cd4c(&self->categories[CStrId("Content.INVCAT_BEAMS", true)],
                  UnkMenuItem_b66018(CStrId("BeamsListComposition.PowerButton", true),
                                     ItemId(g_unk_7172759f98), CStrId()));
    fn_7100b6cd4c(&self->categories[CStrId("Content.INVCAT_BEAMS", true)],
                  UnkMenuItem_b66018(CStrId("BeamsListComposition.PowerButton", true),
                                     ItemId(g_unk_717275a5d8), CStrId("ToWideBeam", true)));
    fn_7100b6cd4c(&self->categories[CStrId("Content.INVCAT_BEAMS", true)],
                  UnkMenuItem_b66018(CStrId("BeamsListComposition.PowerButton", true),
                                     ItemId(g_unk_717275a6d8), CStrId("ToPlasmaBeam", true)));
    fn_7100b6cd4c(&self->categories[CStrId("Content.INVCAT_BEAMS", true)],
                  UnkMenuItem_b66018(CStrId("BeamsListComposition.PowerButton", true),
                                     ItemId(g_unk_717275a658), CStrId("ToWaveBeam", true)));
    fn_7100b6cd4c(&self->categories[CStrId("Content.INVCAT_BEAMS", true)],
                  UnkMenuItem_b66018(CStrId("BeamsListComposition.PowerButton", true),
                                     ItemId(g_unk_717275a718), CStrId("ToHyperBeam", true)));
    fn_7100b6cd4c(&self->categories[CStrId("Content.INVCAT_BEAMS", true)],
                  UnkMenuItem_b66018(CStrId("BeamsListComposition.ChargeButton", true),
                                     ItemId(g_unk_717275a518), CStrId()));
    fn_7100b6cd4c(&self->categories[CStrId("Content.INVCAT_BEAMS", true)],
                  UnkMenuItem_b66018(CStrId("BeamsListComposition.ChargeButton", true),
                                     ItemId(g_unk_717275a558), CStrId("ToDifussionChargeBeam", true)));
    fn_7100b6cd4c(&self->categories[CStrId("Content.INVCAT_BEAMS", true)],
                  UnkMenuItem_b66018(CStrId("BeamsListComposition.GrappleButton", true),
                                     ItemId(g_unk_717275a598), CStrId()));
    self->colors.Add(CStrId("BeamsListComposition", true));
    self->colors[CStrId("BeamsListComposition", true)] =
        UnkMenuColors_b66018({1, 0}, UnkMenuColor_b66018{0.0f, 0.9f, 0.0f, 0.0f});

    self->categories.Add(CStrId("Content.INVCAT_MISSILE", true));
    fn_7100b6cd4c(&self->categories[CStrId("Content.INVCAT_MISSILE", true)],
                  UnkMenuItem_b66018(CStrId("MissileListComposition.MissileButton", true),
                                     ItemId(g_unk_7172759f98), CStrId()));
    fn_7100b6cd4c(&self->categories[CStrId("Content.INVCAT_MISSILE", true)],
                  UnkMenuItem_b66018(CStrId("MissileListComposition.MissileButton", true),
                                     ItemId(g_unk_717275a758), CStrId("ToSuperMissile", true)));
    fn_7100b6cd4c(&self->categories[CStrId("Content.INVCAT_MISSILE", true)],
                  UnkMenuItem_b66018(CStrId("MissileListComposition.MissileButton", true),
                                     ItemId(g_unk_717275a798), CStrId("ToIceMissile", true)));
    fn_7100b6cd4c(&self->categories[CStrId("Content.INVCAT_MISSILE", true)],
                  UnkMenuItem_b66018(CStrId("MissileListComposition.MLockonButton", true),
                                     ItemId(g_unk_717275ab98), CStrId()));
    self->colors.Add(CStrId("MissileListComposition", true));
    self->colors[CStrId("MissileListComposition", true)] =
        UnkMenuColors_b66018({1, 0}, UnkMenuColor_b66018{0.9f, 0.0f, 0.0f, 0.0f});

    self->categories.Add(CStrId("Content.INVCAT_AEION", true));
    fn_7100b6cd4c(&self->categories[CStrId("Content.INVCAT_AEION", true)],
                  UnkMenuItem_b66018(CStrId("AeionListComposition.OpticalButton", true),
                                     ItemId(g_unk_717275aa58), CStrId()));
    fn_7100b6cd4c(&self->categories[CStrId("Content.INVCAT_AEION", true)],
                  UnkMenuItem_b66018(CStrId("AeionListComposition.GhostButton", true),
                                     ItemId(g_unk_717275aad8), CStrId()));
    fn_7100b6cd4c(&self->categories[CStrId("Content.INVCAT_AEION", true)],
                  UnkMenuItem_b66018(CStrId("AeionListComposition.SonarButton", true),
                                     ItemId(g_unk_717275ab58), CStrId()));
    self->colors.Add(CStrId("AeionListComposition", true));
    self->colors[CStrId("AeionListComposition", true)] =
        UnkMenuColors_b66018({1, 1}, UnkMenuColor_b66018{0.9f, 0.0f, 0.0f, 0.0f});

    self->categories.Add(CStrId("Content.INVCAT_SUIT", true));
    fn_7100b6cd4c(&self->categories[CStrId("Content.INVCAT_SUIT", true)],
                  UnkMenuItem_b66018(CStrId("SuitListComposition.PowerSuitButton", true),
                                     ItemId(g_unk_7172759f98), CStrId()));
    fn_7100b6cd4c(&self->categories[CStrId("Content.INVCAT_SUIT", true)],
                  UnkMenuItem_b66018(CStrId("SuitListComposition.PowerSuitButton", true),
                                     ItemId(g_unk_717275a498), CStrId("ToVariaSuit", true)));
    fn_7100b6cd4c(&self->categories[CStrId("Content.INVCAT_SUIT", true)],
                  UnkMenuItem_b66018(CStrId("SuitListComposition.PowerSuitButton", true),
                                     ItemId(g_unk_717275a458), CStrId("ToGravitySuit", true)));
    fn_7100b6cd4c(&self->categories[CStrId("Content.INVCAT_SUIT", true)],
                  UnkMenuItem_b66018(CStrId("SuitListComposition.PowerSuitButton", true),
                                     ItemId(g_unk_717275a418), CStrId("ToHyperSuit", true)));
    self->colors.Add(CStrId("SuitListComposition", true));
    self->colors[CStrId("SuitListComposition", true)] =
        UnkMenuColors_b66018({1, 0}, UnkMenuColor_b66018{0.0f, 0.0f, 0.0f, 0.9f});

    self->categories.Add(CStrId("Content.INVCAT_MORPHBALL", true));
    fn_7100b6cd4c(&self->categories[CStrId("Content.INVCAT_MORPHBALL", true)],
                  UnkMenuItem_b66018(CStrId("BombsListComposition.MorphButton", true),
                                     ItemId(g_unk_717275a8d8), CStrId()));
    fn_7100b6cd4c(&self->categories[CStrId("Content.INVCAT_MORPHBALL", true)],
                  UnkMenuItem_b66018(CStrId("BombsListComposition.BombButton", true),
                                     ItemId(g_unk_717275a4d8), CStrId()));
    fn_7100b6cd4c(&self->categories[CStrId("Content.INVCAT_MORPHBALL", true)],
                  UnkMenuItem_b66018(CStrId("BombsListComposition.LineButton", true),
                                     ItemId(g_unk_717275a7d8), CStrId()));
    fn_7100b6cd4c(&self->categories[CStrId("Content.INVCAT_MORPHBALL", true)],
                  UnkMenuItem_b66018(CStrId("BombsListComposition.PowerBombButton", true),
                                     ItemId(g_unk_717275a818), CStrId()));
    self->colors.Add(CStrId("BombsListComposition", true));
    self->colors[CStrId("BombsListComposition", true)] =
        UnkMenuColors_b66018({2, 0}, UnkMenuColor_b66018{0.9f, 0.0f, 0.0f, 0.0f});

    self->categories.Add(CStrId("Content.INVCAT_MISC", true));
    fn_7100b6cd4c(&self->categories[CStrId("Content.INVCAT_MISC", true)],
                  UnkMenuItem_b66018(CStrId("MiscListComposition.SpiderButton", true),
                                     ItemId(g_unk_717275a9d8), CStrId()));
    fn_7100b6cd4c(&self->categories[CStrId("Content.INVCAT_MISC", true)],
                  UnkMenuItem_b66018(CStrId("MiscListComposition.SpeedButton", true),
                                     ItemId(g_unk_717275aa98), CStrId()));
    fn_7100b6cd4c(&self->categories[CStrId("Content.INVCAT_MISC", true)],
                  UnkMenuItem_b66018(CStrId("MiscListComposition.DoubleButton", true),
                                     ItemId(g_unk_717275a898), CStrId()));
    fn_7100b6cd4c(&self->categories[CStrId("Content.INVCAT_MISC", true)],
                  UnkMenuItem_b66018(CStrId("MiscListComposition.DoubleButton", true),
                                     ItemId(g_unk_717275a958), CStrId("ToSpaceJump", true)));
    fn_7100b6cd4c(&self->categories[CStrId("Content.INVCAT_MISC", true)],
                  UnkMenuItem_b66018(CStrId("MiscListComposition.ScrewButton", true),
                                     ItemId(g_unk_717275a918), CStrId()));
    self->colors.Add(CStrId("MiscListComposition", true));
    self->colors[CStrId("MiscListComposition", true)] =
        UnkMenuColors_b66018({1, 0}, UnkMenuColor_b66018{0.0f, 0.0f, 0.9f, 0.0f});
}
