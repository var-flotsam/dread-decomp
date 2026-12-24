// CCharClassGooshockerAIComponent's unit (tools/tu_map.py unit 853): a state code, 4 when the object at
// +0x60 of the fourth argument has the id table's +0xec8 id, else 1.
// Inferred names, layouts and comments are unchecked unless marked.
#include "game/UnkGameManagerIdTable.h"
#include "types.h"

struct UnkIdObj_l59de30 {
    u8 pad_0x0[0x20];
    u64 id;  // 0x20
};

struct UnkIdHolder_l59de30 {
    u8 pad_0x0[0x60];
    UnkIdObj_l59de30* obj;  // 0x60
};

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
u32 fn_710059de30(void* self, void* arg, void* actor, UnkIdHolder_l59de30* holder) {
    UnkIdObj_l59de30* obj = holder->obj;
    if (obj == nullptr)
        return 1;
    UnkGameManagerIdTable& table = GameManagerIdTable();
    u64 tableId = reinterpret_cast<u64&>(table.field_0xec8);
    return obj->id == tableId ? 4 : 1;
}
