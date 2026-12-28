// CDoorLifeComponent unit (tools/tu_map.py, the name from reflection): a reflected query: stores the
// answer of fn_71008d5c1c as a bool in the value `out` (in place when it already holds a compatible
// type, else by resetting and rebuilding it) and reports success.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflValue.h"
#include "game/UnkTU1376.h"
#include "types.h"

using base::reflection::CType;
using base::reflection::UnkReflValue;

struct UnkDoorLife;

bool fn_71008d5b80(char* self, void*, UnkReflValue* out) {
    bool value = IsPlayerOutsideDoorBounds(reinterpret_cast<UnkDoorLife*>(self));
    const CType* t = base::reflection::ValueType<bool>();
    const CType* cur = out->type;
    if (cur && out->by_reference == 0 &&
        (cur == t ? t->m_copyAssign != nullptr
                  : fn_710009d52c(t, cur))) {
        fn_71000a1cc8(out, t, &value);
    } else {
        fn_71000a1c60(out);
        fn_71000a18d4(out, t, &value, false);
    }
    return true;
}
