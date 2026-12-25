// CInventoryComponent unit (tools/tu_map.py unit 2710): clears the item amounts, sets every float
// property of a blackboard section as an item amount, and refills the missiles when the stored
// maximum is 15.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflValue.h"
#include "game/CBlackboard.h"
#include "game/CInventoryComponent.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkItemProperties.h"
#include "game/UnkStrIdHandle.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU500.h"
#include "types.h"

using base::global::CStrId;
using base::reflection::CTypedValue;

struct UnkInventory;

// A property name with its value, owned by an iterator that does not point into the arrays.
struct UnkPropPair_l14433c {
    CStrId key;
    CTypedValue value;

    ~UnkPropPair_l14433c() { fn_71000a1c60(&value); }
};

// An iterator over a section's parallel arrays of names and values.
struct UnkPropIter_l14433c {
    union {
        struct {
            CStrId* key;
            CTypedValue* value;
        } ref;
        UnkPropPair_l14433c pair;
    };
    s32 state;  // 0 empty, 1 owns `pair`, 2 refers through `ref`

    UnkPropIter_l14433c(CStrId* key, CTypedValue* value) {
        state = 2;
        ref.key = key;
        ref.value = value;
    }
    ~UnkPropIter_l14433c() {
        if (state == 2) {
        } else if (state == 1) {
            pair.~UnkPropPair_l14433c();
        } else {
            return;
        }
        state = 0;
    }

    const CStrId& Key() const {
        const bool refers = state == 2;
        const CStrId* referred = ref.key;
        return refers ? *referred : pair.key;
    }
    bool operator!=(const UnkPropIter_l14433c& other) const { return ref.key != other.ref.key; }
    void operator++() {
        ++ref.key;
        ++ref.value;
    }
};

// The value stored under the name `it` is at, or the end of the values.
inline CTypedValue* FindProperty_l14433c(UnkPropertyArrays* props, const UnkPropIter_l14433c& it) {
    for (u64 i = 0; i < props->count; ++i) {
        const CStrId& key = it.Key();
        if (props->ids[i] == key)
            return &static_cast<CTypedValue*>(props->values)[i];
    }
    return &static_cast<CTypedValue*>(props->values)[props->count];
}

// The property's value as an f32, or null when it holds none.
static inline const f32* FloatValue_l14433c(CTypedValue* value) {
    if (!fn_710009d50c(value->type, base::reflection::ValueType<f32>()))
        return nullptr;
    if (value->type == nullptr)
        return nullptr;
    return base::reflection::refl_ArgValue<f32>(value);
}

static inline CGameBBPropID& Qid_l14433c(UnkPropertyEx<>& item) {
    CGameBBPropID& qid = ItemQualifiedId(item);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(item), CStrId::Empty());
    return qid;
}

inline void GetF32_l14433c(CBlackboard* blackboard, const CStrId& section, const CGameBBPropID& name, f32* out) {
    if (CBlackboard::CSection* s = fn_7101047270(blackboard, section))
        fn_7100395b34(s, &name, out);
}

// CLEANUP(steering): empty-block: the iterator's destructor keeps the referring case's empty branch apart
void fn_710114433c(void* self, void* section_data) {
    CInventoryComponent_DeleteAndClearItemAmounts(static_cast<UnkObject_7101141558*>(self));
    UnkInventory* inventory = static_cast<UnkInventory*>(self);
    UnkPropertyArrays* props = &static_cast<UnkSectionData*>(section_data)->properties;

    UnkPropIter_l14433c end(props->ids + props->count, static_cast<CTypedValue*>(props->values) + props->count);
    for (UnkPropIter_l14433c it(props->ids, static_cast<CTypedValue*>(props->values)); it != end; ++it) {
        CTypedValue* value = FindProperty_l14433c(props, it);
        if (value == &static_cast<CTypedValue*>(props->values)[props->count])
            continue;
        const f32* amount = FloatValue_l14433c(value);
        if (amount == nullptr)
            continue;
        if (it.Key().data == &g_string_pool->empty)
            continue;
        UnkStrIdHandle id(it.Key());
        fn_7101142a28(inventory, reinterpret_cast<const CGameBBPropID&>(id), false, false, true, *amount, 0.0f);
    }

    if (fn_7100dffc58(g_unk_7101d47310) == 3) {
        CBlackboard* blackboard = &g_unk_7101d47310->field_0x968;
        f32 max = 0.0f;
        GetF32_l14433c(blackboard, *reinterpret_cast<const CStrId*>(&GameManagerIdTable().pad_0x0[0x1bd8]),
                       Qid_l14433c(g_unk_717275a218), &max);
        if (max == 15.0f) {
            fn_7101142a28(inventory, Qid_l14433c(g_unk_717275a218), false, true, true, 30.0f, 0.0f);
            fn_7101142a28(inventory, Qid_l14433c(g_unk_717275a1d8), false, true, true, 30.0f, 0.0f);
        }
    }
}
