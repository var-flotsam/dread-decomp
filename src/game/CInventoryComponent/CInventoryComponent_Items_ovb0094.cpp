// CInventoryComponent's unit (tools/tu_map.py): the component's constructor (fn_710114112c: a map of
// owned values by id at +0x40 with 11 buckets, an empty id at +0x88 and a list after it), deleting the
// map's values and clearing it (fn_7101141378), its release (fn_71011423c4), reading an item amount from
// a stream (fn_7101144178), applying the blackboard section an id names (fn_7101149354) and writing the
// missile amounts to the blackboard (fn_71011406cc).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "base/global/CRntDictionary.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/global/StrIdInline.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/CAbilityShinespark.h"
#include "game/CBlackboard.h"
#include "game/CComponent.h"
#include "game/CInventoryComponent.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkItemProperties.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU56.h"
#include "game/UnkTUProperty.h"
#include "types.h"
#include "game/UnkTypedValue.h"

using base::UnkStrIdMember;

struct UnkInvValue_ovb0094 {
    u8 unk_0x0[0x10];
};

// The owned values by name.
using UnkInvMap_ovb0094 = base::global::CRntDictionary<base::global::CStrId, UnkInvValue_ovb0094*>;
using UnkInvNode_ovb0094 = UnkInvMap_ovb0094::TNode;

struct UnkInvOwner_ovb0094 {
    u8 unk_0x0[0x40];
    UnkInvMap_ovb0094 map;  // 0x40
};

// Deletes the values of the map at +0x40, then clears it.
void CInventoryComponent_DeleteAndClearItemAmounts(UnkInvOwner_ovb0094* self) {
    for (UnkInvNode_ovb0094* node = self->map.first; node; node = node->next)
        delete node->value;
    self->map.Clear();
}

struct UnkHandleOwner_71010c4230;
struct UnkSpawnGroupKey;

struct UnkInvRelease_ovb0094 {
    u8 unk_0x0[0x98];
    UnkStrIdMember* ids;  // 0x98
    u32 count;            // 0xa0
};

// Unregisters the component from the game manager, runs fn_71010c4230 and releases the ids at +0x98.
void CInventoryComponent_UnregisterAndClearFlags(UnkInvRelease_ovb0094* self) {
    fn_7100de9730(g_unk_7101d47310, reinterpret_cast<UnkSpawnGroupKey*>(&g_unk_7172a092b0), self);
    fn_71010c4230(reinterpret_cast<UnkHandleOwner_71010c4230*>(self));
    if (self->ids) {
        for (u64 i = 0; i < self->count; ++i)
            self->ids[i].~UnkStrIdMember();
    }
    self->count = 0;
}

using base::global::CStrId;

struct UnkStrIdHandle;
void fn_7100ae986c(UnkStrIdHandle* self, const CStrId& id);
struct UnkInventory;

// A qualified id built from a string id (fn_7100ae986c), its id released when it goes.
struct UnkInvItemId_ovb0094 {
    union {
        CGameBBPropID item;
    };

    explicit UnkInvItemId_ovb0094(const CStrId& from) { fn_7100ae986c(reinterpret_cast<UnkStrIdHandle*>(this), from); }
    ~UnkInvItemId_ovb0094() { item.id.~CStrId(); }
};

// Reads an item name, an amount and a flag from the stream ("sfb") and adds the amount of the item.
bool fn_7101144178(UnkInventory* self, void* stream) {
    char name[0x200] = {};
    f32 amount = 0.0f;
    bool flag = false;
    CRntFile_ReadFormat(stream, "sfb", name, &amount, &flag);
    fn_7101142a28(self, UnkInvItemId_ovb0094(CStrId(name, true)).item, flag, true, true, amount, 0.0f);
    return true;
}

void fn_710114433c(void* self, void* section_data);

// A string id built from a CRntString (fn_7100000850).
struct UnkInvRntId_ovb0094 {
    union {
        CStrId id;
    };

    explicit UnkInvRntId_ovb0094(const base::global::CRntString& str) { CStrId_ConstructFromRntString(&id, str, true); }
    ~UnkInvRntId_ovb0094() { id.~CStrId(); }
};

struct UnkInvSection_ovb0094 {
    u8 unk_0x0[0x88];
    CStrId id;  // 0x88
};

// Sets the id at +0x88 from the string and applies the section it names in the game manager's blackboard.
void fn_7101149354(UnkInvSection_ovb0094* self, const base::global::CRntString& name) {
    UnkInvRntId_ovb0094 id(name);
    self->id = id.id;
    if (self->id.data != base::global::CStrId::Empty().data && fn_7101047208(&g_unk_7101d47310->field_0x968, self->id))
        fn_710114433c(self, &fn_71010472e0(&g_unk_7101d47310->field_0x968, self->id)->data);
}

// The item's qualified id, built on first use (as src/game_s7/fn_7100fc4b34.cpp's).
static inline CGameBBPropID& Qid_ovb0094(UnkPropertyEx<>& item) {
    CGameBBPropID& qid = ItemQualifiedId(item);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(item), base::global::CStrId::Empty());
    return qid;
}

inline void SetF32_ovb0094(CBlackboard* blackboard, const CStrId& section,
                                  CGameBBPropID& name, f32 amount) {
    UnkTypedValue v;
    f32 value = amount;
    if (CBlackboard::CSection* s = fn_71010472e0(blackboard, section)) {
        if (!blackboard->field_0xe8) {
            v.type = base::reflection::ValueType<f32>();
            v.value = &value;
            fn_7100332c80(s, reinterpret_cast<UnkPropertyName*>(&name), &v);
        }
    }
}

struct UnkInvMissiles_ovb0094 {
    u8 unk_0x0[0x24];
    s32 amount;  // 0x24
};

// Writes the missile amount as both the current and the maximum missile count.
void fn_71011406cc(UnkInvMissiles_ovb0094* self) {
    CBlackboard* blackboard = &g_unk_7101d47310->field_0x968;
    SetF32_ovb0094(blackboard, *reinterpret_cast<const CStrId*>(&GameManagerIdTable().pad_0x0[0x1bd8]),
                   Qid_ovb0094(g_unk_717275a218), (f32)self->amount);
    SetF32_ovb0094(blackboard, *reinterpret_cast<const CStrId*>(&GameManagerIdTable().pad_0x0[0x1bd8]),
                   Qid_ovb0094(g_unk_717275a1d8), (f32)self->amount);
}

struct UnkStateObject;

// The component the destructor fn_7101141558 tears down.
struct UnkInvComponent_ovb0094 {
    void** vtable;
    u8 unk_0x8[0x38];
    base::global::CRntDictionary<CStrId, void*> map;  // 0x40
    CStrId id;                           // 0x88
    void* field_0x90;
    void* field_0x98;
    void* field_0xa0;
    u32 field_0xa8;
    u32 field_0xac;
    base::IAllocator* field_0xb0;

};
static_assert(__builtin_offsetof(UnkInvComponent_ovb0094, field_0xb0) == 0xb0, "UnkInvComponent_ovb0094 layout");

void fn_710114112c(UnkInvComponent_ovb0094* self) {
    fn_71010c4148(reinterpret_cast<UnkStateObject*>(self));
    self->vtable = &g_unk_7101cb33c8[2];
    new (&self->map) base::global::CRntDictionary<CStrId, void*>(0xe);
    self->map.ResizeBuckets(11);
    self->id.data = nullptr;
    {
        base::global::StrIdBase empty(base::global::StrIdInline(), nullptr, true);
        self->id.data = empty.data;
    }
    self->field_0x90 = nullptr;
    self->field_0xac = 0xe;
    self->field_0x98 = nullptr;
    self->field_0xa0 = nullptr;
    self->field_0xa8 = 10;
    self->field_0xb0 = GetDefaultAllocator();
}
