#include "game/CSpawnPointComponent.h"
#include "game/UnkGameManager.h"
#include "game_s2/WeakHandle.h"
#include "types.h"
#include "game/UnkTU2553.h"


struct UnkSpawnKey_ovb0171 {
    u8 pad_0x0[0x30];
    u64 id;  // 0x30
};

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_710112c4d8(CSpawnPointComponent* self, UnkSpawnKey_ovb0171** key) {
    UnkSpawnKey_ovb0171* k = *key;
    UnkGameManager* manager = g_unk_7101d47310;
    u64 id;
    alignas(8) u32 flags;
    u32* flags_src = &g_unk_71727bebb8;
    id = k->id;
    flags = *flags_src;
    UnkWeakTarget* target = static_cast<UnkWeakTarget*>(fn_7100deba8c(manager, &id, &flags));
    if (target)
        AssignRef(&self->field_0x380, GetWeakHandle(target));
    else
        ResetRef(&self->field_0x380);
}
