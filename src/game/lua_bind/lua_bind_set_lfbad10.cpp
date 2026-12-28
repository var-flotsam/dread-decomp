// lua_bind's unit (tools/tu_map.py): a script binding that finds an entity by name, takes its door-like
// logic object (fn_710055b104), looks up the entry the second name names and hands it the two integer
// arguments (fn_71006fa570).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../../lib/lua/lua.h"
#include "base/global/CStrId.h"
#include "game/UnkGameManager.h"
#include "game/UnkLuaDoorTarget.h"
#include "game/UnkLuaStrData.h"
#include "game/UnkTU1115.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2677.h"
#include "game/UnkTU811.h"
#include "types.h"

using base::global::CStrId;

static inline void* FindObject(UnkGameManager* manager, const CStrId& id, u32 flags_value) {
    u64 hash;
    alignas(8) u32 flags;
    u32 k = flags_value;
    u64 h = reinterpret_cast<UnkLuaStrData*>(id.data)->hash;
    hash = h;
    flags = k;
    return fn_7100deba8c(manager, &hash, &flags);
}

s32 fn_7100fbad10(lua_State* L) {
    const char* name;
    const char* entry_name;
    s32 first;
    s32 second;
    if (fn_71010c0270(L, "ssii", &name, &entry_name, &first, &second) && *name && *entry_name) {
        void* object;
        {
            UnkGameManager* manager = g_unk_7101d47310;
            CStrId id(name, true);
            object = FindObject(manager, id, g_unk_71727bebb8);
        }
        if (object) {
            if (UnkLuaDoorTarget* target = fn_710055b104(object)) {
                CStrId id(entry_name, true);
                u64 index = 0;
                u32 count = target->count;
                if (count) {
                    for (; index != count; ++index) {
                        if (target->ids[index].data == id.data)
                            break;
                    }
                }
                fn_71006fa570(&target->objects[index], first, second);
            }
        }
    }
    return 0;
}
