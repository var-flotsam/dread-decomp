// CLifeComponent's unit: returns the object the component's cached weak handle (+0x48) refers to,
// looking it up through the owner's id the first time.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/CAISmartObjectComponent.h"
#include "game/CLifeComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkLifeHolder.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2553.h"
#include "game_s2/WeakHandle.h"

void* fn_710115fe20(UnkLifeHolder* self) {
    WeakHandle* handle = self->handle;
    if (!handle || !handle->target) {
        handle = nullptr;
        const base::global::CStrId* id = fn_7100d7ba84(self->owner);
        if (reinterpret_cast<const void* const&>(*id) != &g_string_pool->empty) {
            UnkGameManager* manager = g_unk_7101d47310;
            u32 flags_value = g_unk_71727bebb8;  // read before the key, stored after it
            u64 key = *reinterpret_cast<const u64*>(reinterpret_cast<const u8*>(reinterpret_cast<const void* const&>(*id)) + 0x30);
            alignas(8) u32 flags = flags_value;
            if (void* entry = fn_7100deba8c(manager, &key, &flags)) {
                if (UnkSpawnRegistered_ovb0065* reg = fn_7100360044(entry))
                    handle = GetWeakHandle(reinterpret_cast<UnkWeakTarget*>(reg));
            }
        }
        AssignRef(&self->handle, handle);
    }
    return handle ? handle->target : nullptr;
}
