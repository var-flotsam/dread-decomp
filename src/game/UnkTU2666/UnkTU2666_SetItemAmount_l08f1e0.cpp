// Unit 2666 Lua binding: finds an actor by name in the game manager and sets the amount of one item
// in its inventory (+0x270).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/CInventoryComponent.h"
#include "game/UnkActor.h"
#include "game/UnkGameManager.h"
#include "game/UnkStrIdHandle.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2677.h"
#include "types.h"

using base::global::CStrId;

struct lua_State;

// Arguments: the actor's name, the item's name and its amount. Returns 1 when the actor or its
// inventory is missing, 0 otherwise.
s32 fn_710108f1e0(lua_State* L) {
    const char* actor_name;
    const char* item_name;
    f32 amount;
    if (fn_71010c0270(L, "ssf", &actor_name, &item_name, &amount)) {
        CStrId actor_id(actor_name, true);
        CStrId item_id(item_name, true);
        UnkActor* actor;
        {
            u64 key;
            alignas(8) u32 flags;
            UnkGameManager* manager = g_unk_7101d47310;
            u32 k = g_unk_71727bebb8;
            key = actor_id.data->Key();
            flags = k;
            actor = reinterpret_cast<UnkActor*>(fn_7100debbc8(manager, &key, &flags));
        }
        if (!actor)
            return 1;
        UnkInventory* inventory = actor->field_0x270;
        if (!inventory)
            return 1;
        CStrId id(item_name, true);
        UnkStrIdHandle item(id);
        fn_7101142a28(inventory, reinterpret_cast<const CGameBBPropID&>(item), amount, true, true, true, 0.0f);
    }
    return 0;
}
