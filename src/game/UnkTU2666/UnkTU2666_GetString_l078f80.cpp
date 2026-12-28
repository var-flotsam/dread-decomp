// Unit 2666 Lua binding: reads a string argument, looks it up through the game manager (fn_7100dfb1b0)
// and pushes the resulting string (or an empty one).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>
#include <string.h>

#include "base/UnkNamedRegistry.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntString.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2677.h"
#include "types.h"

using base::global::CRntString;

struct lua_State;

CRntString fn_7100dfb1b0(UnkGameManager* manager, const base::UnkNamedEntry* key);

namespace lua_bind {
s32 GetProfileName(lua_State* L) {
    const char* name;
    if (!fn_71010c0270(L, "s", &name))
        return 0;
    UnkGameManager* manager = g_unk_7101d47310;
    union Slot {
        Slot() {}
        ~Slot() {}
        CRntString string;
    } result;
    base::UnkNamedEntry key;
    CRntString_ConstructFromCString(&key, name);
    new (&result.string) CRntString(fn_7100dfb1b0(manager, &key));
    CRntString_Destroy(reinterpret_cast<CRntString*>(&key));
    const char* text = result.string.data ? result.string.data : g_empty_text;
    s32 ret = fn_71010c0b40(L, "s", text);
    CRntString_Destroy(&result.string);
    return ret;
}
}  // namespace lua_bind
