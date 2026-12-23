// CInventoryComponent's unit (tools/tu_map.py unit 2710): the property handler. Two properties read an item
// name from the stream and write back whether its amount is above zero, or the amount. Names and layouts are
// placeholders.
#include "../../../src/game_s7/UnkPropS7.h"
#include "base/global/CRntDictionary.h"
#include "base/global/CStrId.h"
#include "game/UnkComponent.h"
#include "game/UnkStrIdHandle.h"
#include "types.h"

using namespace unk_prop;

void fn_7100ae986c(UnkStrIdHandle* self, const CStrId& id);

struct UnkInventoryProps_l142494 : UnkBaseComponent {
    base::global::CRntDictionary<CStrId, f32*> amounts;  // 0x40
};

// A handle built in place from an id by fn_7100ae986c, released when it goes out of scope.
struct UnkItemHandle_l142494 {
    union {
        UnkStrIdHandle handle;
    };

    explicit UnkItemHandle_l142494(const CStrId& id) { fn_7100ae986c(&handle, id); }
    ~UnkItemHandle_l142494() { handle.id.~CStrId(); }
};

// The amount the map holds for the item, null when it has none.
inline const f32* AmountOf_l142494(const base::global::CRntDictionary<CStrId, f32*>& amounts, const CStrId& item) {
    auto* node = amounts.FindNode(item);
    return node ? node->value : nullptr;
}

inline const CStrId& HasItemKey_l142494() {
    return *reinterpret_cast<const CStrId*>(&GameManagerIdTable().pad_0x1328[0x1338 - 0x1328]);
}

inline const CStrId& ItemAmountKey_l142494() {
    return *reinterpret_cast<const CStrId*>(&GameManagerIdTable().pad_0x11a0[0]);
}

u32 fn_7101142494(UnkInventoryProps_l142494* self, UnkProp* p) {
    if (Is(p, HasItemKey_l142494()) && !p->set) {
        bool present;
        {
            char name[0x80];
            CRntFile_ReadFormat(p->stream, "s", name);
            CStrId id(name, true);
            UnkItemHandle_l142494 item(id);
            const f32* amount = AmountOf_l142494(self->amounts, item.handle.id);
            present = amount && *amount > 0.0f;
        }
        CRntFile_Seek(reinterpret_cast<base::global::CRntFile*>(p->stream), 0, 0);
        CRntFile_WriteFormat(p->stream, "b", present);
        return 1;
    }
    if (Is(p, ItemAmountKey_l142494()) && !p->set) {
        f64 value = 0.0;
        {
            char name[0x80];
            CRntFile_ReadFormat(p->stream, "s", name);
            CStrId id(name, true);
            UnkItemHandle_l142494 item(id);
            const f32* amount = AmountOf_l142494(self->amounts, item.handle.id);
            if (amount)
                value = *amount;
        }
        CRntFile_Seek(reinterpret_cast<base::global::CRntFile*>(p->stream), 0, 0);
        CRntFile_WriteFormat(p->stream, "f", value);
        return 1;
    }
    return fn_71010c4250(self, reinterpret_cast<UnkComponentProp*>(p));
}
