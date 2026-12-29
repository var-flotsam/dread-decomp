// lua_lib unit (tools/tu_map.py): a reflected value visited with a small stack visitor (vtable 0x7101cab628, address point 0x7101cab638, unit-local)
// that carries the first argument and two words; its result word is returned. The typed pair's type is
// refined once through fn_710009dcd8 before fn_71000a1784 walks it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "game/UnkLuaVisitor_ovb0016.h"
#include "game/UnkTypedPair_ovb0016.h"
#include "game/lua_lib.h"
#include "types.h"

struct UnkFormatArgs;
struct UnkTextBuffer200;
struct UnkTypedPair_A6_b72;

s32 fn_7100fbde70(void* state, UnkTypedPair_A6_b72* pair, s32 arg0, s32 arg1) {
    const UnkTypedPair_ovb0016* value = reinterpret_cast<const UnkTypedPair_ovb0016*>(pair);
    UnkLuaVisitor_ovb0016 v;
    v.kind = 1;
    v.vtable = g_unk_7101cab638;
    v.state = state;
    v.arg0 = arg0;
    v.arg1 = arg1;
    v.result = 0;
    void* obj = value->obj;
    UnkTypedPair_ovb0016 args = {fn_710009dcd8(value->type, obj), obj};
    fn_71000a1784(reinterpret_cast<UnkFormatArgs*>(&args), reinterpret_cast<UnkTextBuffer200*>(&v));
    return v.result;
}
