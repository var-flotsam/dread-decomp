// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CSpawnPointComponent.h"
#include "game/UnkGameManager.h"
#include "game_s2/WeakHandle.h"
#include "types.h"
#include "game/UnkTU2553.h"


struct UnkSpawnKey_ovb0171 {
    u8 pad_0x0[0x30];
    u64 id;  // 0x30
};

void fn_710112c4d8(CSpawnPointComponent* self, UnkSpawnKey_ovb0171** key) {
    UnkGameManager* manager = g_unk_7101d47310;
    u32 flags_value = g_unk_71727bebb8;  // read before the id, stored after it
    u64 id = (*key)->id;
    alignas(8) u32 flags = flags_value;
    UnkWeakTarget* target = reinterpret_cast<UnkWeakTarget*>(fn_7100deba8c(manager, &id, &flags));
    if (target)
        AssignRef(&self->field_0x380, GetWeakHandle(target));
    else
        ResetRef(&self->field_0x380);
}
