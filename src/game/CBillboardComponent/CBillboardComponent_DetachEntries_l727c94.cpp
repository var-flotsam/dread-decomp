// CBillboardComponent's unit (tools/tu_map.py): takes the owner out of the scene's list of
// billboard owners, then detaches both of the billboard's entries (ids at +0x48 and +0x4c) in the
// billboard manager g_unk_71726da048, freeing the entry array at +0x50.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "game/CDizzeanSwarmControllerComponent.h"
#include "game/UnkEntry_bbd.h"
#include "game/UnkGameManager.h"
#include "game/UnkPointerArray_7100727c94.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2560.h"
#include "types.h"

struct UnkScene_l727c94 {
    u8 pad_0x0[0x2b0];
    struct UnkBillboardOwners_l727c94* field_0x2b0;
};

struct UnkBillboardOwners_l727c94 {
    u8 pad_0x0[0x848];
    UnkPointerArray_7100727c94 list;
};

struct UnkBillboardActor_l727c94 {
    u8 pad_0x0[0x2a0];
    void* field_0x2a0;
};

struct UnkBillboardEntry_l727c94 {
    u8 pad_0x0[0x10];
    void* data;  // 0x10
    u8 pad_0x18[0x18];
    u64 field_0x30[4];
};

struct UnkBillboard_l727c94 {
    u8 pad_0x0[0x30];
    UnkBillboardActor_l727c94* owner;
    u8 pad_0x38[0x10];
    u32 id[2];  // 0x48
    UnkEntry_bbd* entries;  // 0x50
};

static inline void* BillboardManager() {
    void* manager = g_unk_71726da048;
    if (!manager) {
        manager = AllocateObject(0xe0, 0x3f);
        fn_7100e1bca4(manager);
        g_unk_71726da048 = manager;
    }
    return manager;
}

static inline void Detach(UnkBillboard_l727c94* self, u32* id) {
    auto* entry = reinterpret_cast<UnkBillboardEntry_l727c94*>(fn_7100e1caf0(BillboardManager(), *id));
    if (!entry)
        return;
    entry->field_0x30[0] = 0;
    entry->field_0x30[1] = 0;
    entry->field_0x30[2] = 0;
    entry->field_0x30[3] = 0;
    if (entry->data) {
        if (self->entries) {
            delete[] self->entries;
            self->entries = nullptr;
        }
        fn_7100e1c9d8(BillboardManager(), *id);
        *id = 0xffffffff;
        entry->data = nullptr;
    }
}

void fn_7100727c94(UnkBillboard_l727c94* self) {
    auto* scene = reinterpret_cast<UnkScene_l727c94*>(fn_7100defcd4(g_unk_7101d47310));
    if (scene) {
        if (UnkBillboardOwners_l727c94* owners = scene->field_0x2b0)
            owners->list.Remove(self->owner->field_0x2a0);
    }
    Detach(self, &self->id[0]);
    Detach(self, &self->id[1]);
}
