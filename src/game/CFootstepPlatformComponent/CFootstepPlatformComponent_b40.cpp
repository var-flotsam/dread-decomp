// CFootstepPlatformComponent unit (tools/tu_map.py unit 1255): fn_71007e7b5c runs the base step
// (fn_71010c4230), then, when the component names a script function (the string id at +0xe0 is not
// the empty one), counts a use of that name (+0x44 of its string entry) and, if the script state has
// the function, calls it with the owner (+0x30) as its argument.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/global/StringPool.h"
#include "game/CComponent.h"
#include "game/UnkTU2668.h"
#include "game/UnkTU2677.h"
#include "game/lua_lib.h"
#include "types.h"

struct lua_State;
struct UnkHandleOwner_71010c4230;

struct UnkFootstepPlatform_fp {
    u8 pad_0x0[0x30];
    void* owner;
    u8 pad_0x38[0xa8];
    base::global::StringPoolEntry* function;  // 0xe0, a string id
};

void CFootstepPlatformComponent_InvokeCallbackOnOpened(UnkFootstepPlatform_fp* self) {
    fn_71010c4230(reinterpret_cast<UnkHandleOwner_71010c4230*>(self));
    base::global::StringPoolEntry* name = self->function;
    if (name == &g_string_pool->empty)
        return;
    lua_State* L = g_unk_7172a01d18;
    ++name->reads;
    const char* text = self->function->string.data;
    if (fn_71010c0bb0(L, text ? text : "") != 0) {
        fn_7100fbc4e0(g_unk_7172a01d18, self->owner);
        char out[0x100];
        fn_71010c0d80(g_unk_7172a01d18, 1, out, 0x100, nullptr, nullptr);
    }
}
