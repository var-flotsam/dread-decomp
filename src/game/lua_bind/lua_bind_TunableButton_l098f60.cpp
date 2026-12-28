// Unit 2667 (tools/tu_map.py, "lua_bind"): a GUI script call that finds the debug tunable button named
// by the second argument in the list at the first, and hands it the third argument's name
// (fn_7100b00370).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../../lib/lua/lua.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkTU2677.h"
#include "game/lua_bind.h"
#include "types.h"

using base::global::CStrId;

void fn_7100b00370(UnkGuiDisplayObject* button, CStrId name);

template <const base::reflection::CClass* (*Class)()>
static inline bool Is(UnkGuiDisplayObject* obj) {
    return fn_710009d50c(reinterpret_cast<const base::reflection::CType*>(obj->GetClass()),
                         reinterpret_cast<const base::reflection::CType*>(Class()));
}

template <const base::reflection::CClass* (*Class)()>
static inline UnkGuiDisplayObject* As(UnkGuiDisplayObject* obj) {
    return obj && Is<Class>(obj) ? obj : nullptr;
}

int fn_7101098f60(lua_State* L) {
    const char* buttonName = g_empty_text;
    const char* value = g_empty_text;
    bool flagA = false;
    bool flagB = false;
    UnkGuiDisplayObjectContainer* list = static_cast<UnkGuiDisplayObjectContainer*>(fn_710109b870(L, 1));
    if (list && fn_71010c0270(L, "_ssbb", &buttonName, &value, &flagA, &flagB) && Is<fn_71011fe904>(list)) {
        UnkGuiDisplayObject* button = As<fn_7100afffe4>(fn_71011d94d4(list, CStrId(buttonName, true)));
        if (button)
            fn_7100b00370(button, CStrId(value, true));
    }
    return 0;
}
