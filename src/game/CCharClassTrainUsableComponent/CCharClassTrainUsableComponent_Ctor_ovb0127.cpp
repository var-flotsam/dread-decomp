// CCharClassTrainUsableComponent's unit (tools/tu_map.py): a constructor (the base constructor
// fn_7100a7b494, the vtable, then twelve copies of the empty string id base::global::CStrId::Empty() at +0x1b8).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/CCharClassUsableComponent.h"
#include "types.h"

struct UnkShipRechargeDef;
extern void* g_unk_7101a93690[];  // the class's vtable

using UnkTrainIdData_ovb0127 = base::global::StringPoolEntry;

struct UnkTrainUsableDef_ovb0127 {
    void** vtable;
    u8 pad_0x8[0x1b0];
    UnkTrainIdData_ovb0127* ids[12];  // 0x1b8: CStrId
};

void fn_7100a983c8(UnkTrainUsableDef_ovb0127* self) {
    fn_7100a7b494(reinterpret_cast<UnkShipRechargeDef*>(self));
    self->vtable = g_unk_7101a93690 + 2;
    // Copies of the empty id: the id and the pool's empty one are read once.
    UnkTrainIdData_ovb0127* id = base::global::CStrId::Empty().data;
    self->ids[0] = id;
    bool counted = &g_string_pool->empty != id;
    if (counted)
        ++id->ref_count;
    for (int i = 1; i < 12; ++i) {
        self->ids[i] = id;
        if (counted)
            ++id->ref_count;
    }
}
