// Unit 2677: writes the Lua arguments to a file, one per character of a format string
// ('|' marks the rest as optional).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../../lib/lua/lauxlib.h"
#include "../../../lib/lua/lua.h"
#include "game/UnkTU2676.h"
#include "game/UnkTU56.h"
#include "game/lua_lib.h"
#include "types.h"

struct UnkWrittenObject {
    u8 pad_0x0[0x10];
    const char* field_0x10;
};

namespace base { namespace global { struct CRntFile; } }

int fn_71010bf250(lua_State* L, s32 argBase, const char* format, base::global::CRntFile* file) {
    int required = 1;
    int idx = 1;
    for (const char* p = format; *p != '\0'; ++p, ++idx) {
        if (!required && lua_type(L, idx) == LUA_TNONE)
            break;
        char c = *p;
        char fmt[2] = "?";
        fmt[0] = c;
        int arg = idx + argBase;
        const char* text;
        switch (c) {
        case '_':
            continue;
        case 'b':
            CRntFile_WriteFormat(file, fmt, fn_71010a4900(L, arg) != 0);
            continue;
        case 'd':
        case 'f':
            CRntFile_WriteFormat(file, fmt, (f64)luaL_checknumber(L, arg));
            continue;
        case 'i':
            CRntFile_WriteFormat(file, fmt, (int)luaL_checkinteger(L, arg));
            continue;
        case 'o': {
            UnkWrittenObject** obj = (UnkWrittenObject**)fn_7100fbc470((char*)L, arg);
            text = nullptr;
            if (obj != nullptr && *obj != nullptr)
                text = (*obj)->field_0x10;
            break;
        }
        case 'v':
            text = fn_71010c1050((char*)L, arg);
            break;
        case 's':
            text = luaL_checklstring(L, arg, nullptr);
            break;
        case '|':
            required = 0;
            --idx;
            continue;
        default:
            return 0;
        }
        CRntFile_WriteFormat(file, fmt, text);
    }
    return 1;
}
