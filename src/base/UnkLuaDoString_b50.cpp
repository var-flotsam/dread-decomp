// From unit 2668 of tools/tu_map.py (0x710109c64c-0x710109d670), next to src/base/UnkLuaDoString.cpp:
// resolves a name into a string with inline storage (fn_710109c6d0) and, when it is not empty,
// runs fn_710109d0e0 on it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkTunableLine.h"
#include "types.h"

struct UnkInlineString_710109d390;
void fn_710109c6d0(void* name, UnkInlineString_710109d390* out);
bool fn_710109d0e0(UnkInlineString_710109d390* str, void* arg, bool a, bool b);

bool fn_710109d390(void* name, void* arg, bool a, bool b) {
    UnkTunableLine str;
    fn_710109c6d0(name, reinterpret_cast<UnkInlineString_710109d390*>(&str));
    const char* data = str.Str()->data;
    if (!data || !data[0])
        return false;
    return fn_710109d0e0(reinterpret_cast<UnkInlineString_710109d390*>(&str), arg, a, b);
}
