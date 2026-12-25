// A Lua binding: reads a string argument, asks the game manager about the string id built from it
// (fn_7100deb830) and pushes the integer answer.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2677.h"
#include "types.h"

using base::global::CStrId;

struct lua_State;

s32 fn_7100deb830(UnkGameManager* manager, const CStrId& id);

namespace lua_bind {
s32 GetNumberOfAliveInstancesOfCharClass(lua_State* L) {
    const char* name;
    if (!fn_71010c0270(L, "s", &name))
        return 0;
    UnkGameManager* manager = g_unk_7101d47310;
    s32 result;
    {
        CStrId id(name, true);
        result = fn_7100deb830(manager, id);
    }
    return fn_71010c0b40(L, "i", result);
}
}  // namespace lua_bind
