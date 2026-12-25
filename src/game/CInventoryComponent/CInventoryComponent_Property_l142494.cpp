// CInventoryComponent's unit (tools/tu_map.py unit 2710): the property handler. Two properties read an item
// name from the stream and write back whether its amount is above zero, or the amount.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s7/UnkPropS7.h"
#include "base/global/CRntDictionary.h"
#include "base/global/CStrId.h"
#include "game/UnkComponent.h"
#include "game/UnkStrIdHandle.h"
#include "types.h"

using namespace unk_prop;

struct UnkInventoryProps_l142494 : UnkBaseComponent {
    base::global::CRntDictionary<CStrId, f32*> amounts;  // 0x40
};

// The amount the map holds for the item, null when it has none.
inline const f32* FindAmount_l142494(const base::global::CRntDictionary<CStrId, f32*>& amounts, const CStrId& item) {
    auto* node = amounts.FindNode(item);
    return node ? node->value : nullptr;
}

// The item's amount, 0 when the inventory has none.
inline f32 AmountOf_l142494(const UnkInventoryProps_l142494* self, UnkStrIdHandle item) {
    const f32* amount = FindAmount_l142494(self->amounts, item.id);
    return amount ? *amount : 0.0f;
}

// Whether the inventory has any of the item.
inline bool HasItem_l142494(const UnkInventoryProps_l142494* self, UnkStrIdHandle item) {
    const f32* amount = FindAmount_l142494(self->amounts, item.id);
    return amount && *amount > 0.0f;
}

inline const CStrId& HasItemKey_l142494() {
    return *reinterpret_cast<const CStrId*>(&GameManagerIdTable().pad_0x1328[0x1338 - 0x1328]);
}

inline const CStrId& ItemAmountKey_l142494() {
    return *reinterpret_cast<const CStrId*>(&GameManagerIdTable().pad_0x11a0[0]);
}

// An item's name as the stream gives it.
struct UnkItemName_l142494 {
    char text[0x80];

    explicit UnkItemName_l142494(UnkProp* p) { CRntFile_ReadFormat(p->stream, "s", text); }
};

// Whether the inventory has any of the item the stream names.
static inline bool HasNamedItem_l142494(const UnkInventoryProps_l142494* self, UnkProp* p) {
    UnkItemName_l142494 name(p);
    CStrId id(name.text, true);
    return HasItem_l142494(self, UnkStrIdHandle(id));
}

// The amount of the item the stream names.
static inline f32 AmountOfNamedItem_l142494(const UnkInventoryProps_l142494* self, UnkProp* p) {
    UnkItemName_l142494 name(p);
    CStrId id(name.text, true);
    return AmountOf_l142494(self, UnkStrIdHandle(id));
}

// CLEANUP(steering): union: the key's name (UnkPropS7.h) counts its uses in a union, so its pointer is reloaded after the increment
u32 fn_7101142494(UnkInventoryProps_l142494* self, UnkProp* p) {
    if (Is(p, HasItemKey_l142494()) && !p->set) {
        bool present = HasNamedItem_l142494(self, p);
        CRntFile_Seek(reinterpret_cast<base::global::CRntFile*>(p->stream), 0, 0);
        CRntFile_WriteFormat(p->stream, "b", present);
        return 1;
    }
    if (Is(p, ItemAmountKey_l142494()) && !p->set) {
        f32 amount = AmountOfNamedItem_l142494(self, p);
        CRntFile_Seek(reinterpret_cast<base::global::CRntFile*>(p->stream), 0, 0);
        CRntFile_WriteFormat(p->stream, "f", amount);
        return 1;
    }
    return fn_71010c4250(self, reinterpret_cast<UnkComponentProp*>(p));
}
