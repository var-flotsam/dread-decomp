// Unit 2666 (lua_bind): a script binding that, when the named official pack's scenario is loaded, plays a
// cutscene through the game manager, then runs the pack loader; returns whether the scenario was loaded.
// Names and layouts are placeholders.
#include "../../../lib/lua/lua.h"
#include "base/global/CStrId.h"
#include "game/UnkGameManager.h"
#include "game/UnkLuaVec3_b0164.h"
#include "game/UnkTU1643.h"
#include "game/UnkTU2677.h"
#include "game/UnkTU2728.h"
#include "game/UnkTU426.h"
#include "types.h"

using base::global::CStrId;

struct UnkResourceManager;
bool fn_71002f70b0(UnkResourceManager* self, const CStrId* first, const CStrId* second);
void fn_7100df2dd4(UnkGameManager* self, const CStrId& a, u8 b1, u8 b2, u8 b3, u8 b4, u8 b5, const CStrId& c,
                   const CStrId& d, const UnkLuaVec3_b0164& v);
struct UnkPackLoader_b0163;
void fn_7101192ae8(UnkPackLoader_b0163* self);

s32 fn_71010885d0(lua_State* L) {
    static CStrId s_official("pt_official", true);
    const char* scenario;
    const char* s1;
    const char* s2;
    const char* s3;
    u8 b1, b2, b3, b4, b5;
    UnkLuaVec3_b0164 v;
    if (!fn_71010c0270(L, "ssbbbbbssfff", &scenario, &s1, &b1, &b2, &b3, &b4, &b5, &s2, &s3, &v.x, &v.y, &v.z))
        return fn_71010c0b40(L, "b", false);

    bool loaded;
    {
        UnkResourceManager* resources = g_unk_71726ae8a8;
        CStrId name(scenario, true);
        loaded = fn_71002f70b0(resources, &s_official, &name);
    }
    if (loaded) {
        UnkGameManager* manager = g_unk_7101d47310;
        CStrId id1(s1, true);
        u8 c5 = b5, c4 = b4, c3 = b3, c2 = b2, c1 = b1;
        CStrId id2(s2, true);
        CStrId id3(s3, true);
        fn_7100df2dd4(manager, id1, c1, c2, c3, c4, c5, id2, id3, v);
    }
    UnkPackLoader_b0163* loader = static_cast<UnkPackLoader_b0163*>(g_unk_7172758b20);
    if (!loader) {
        loader = static_cast<UnkPackLoader_b0163*>(AllocateObject(0x40, 0x3f));
        fn_7101192628(loader);
        g_unk_7172758b20 = loader;
    }
    fn_7101192ae8(loader);
    return fn_71010c0b40(L, "b", loaded);
}
