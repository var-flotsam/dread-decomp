// lua_bind (unit 2664): a Lua binding that takes a property name and a group name and returns the
// text of the blackboard property's qualified id ("" when there is none), building the id on first
// use.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <cstring>

#include "base/animation/CBlendSpaceResource.h"
#include "base/global/CStrId.h"
#include "game/CPlaythrough.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkTU2677.h"
#include "game/UnkTU83.h"

using base::global::CStrId;

// A blackboard property as the lookup returns it: the definition with its qualified id at +0x10.
struct UnkBBProperty_l074560 : GameBBPropDef {
    void* field_0x8;
    CGameBBPropID qid;
};

UnkBBProperty_l074560* fn_7100ae11b4(void* registry, CStrId name, UnkVersionEntry* value_type);

int fn_7101074560(lua_State* L) {
    CStrId result;
    const char* name;
    const char* group;
    if (fn_71010c0270(L, "ss", &name, &group)) {
        CStrId key(name, true);
        u64 hash = StringCrc64(group, strlen(group));
        UnkVersionEntry* entry = fn_71000a5118(g_unk_7101d4c8d0, &hash);
        if (entry) {
            UnkBBProperty_l074560* prop = fn_7100ae11b4(g_unk_71726ad550, key, entry);
            if (prop) {
                if (prop->qid.id.data == &g_string_pool->empty)
                    fn_7100ae9a10(&prop->qid, prop, g_empty_str_id);
                result = prop->qid.id;
            }
        }
    }
    return fn_71010c0b40(L, "s", result.Text());
}
