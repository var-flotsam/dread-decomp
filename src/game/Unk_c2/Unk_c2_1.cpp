// Near gui/scripts/msemenu_ingame.lua's strings: takes the base name of the object's path (+0x58,
// the text between the last '/' and the last '.'), calls the script function
// "<name>.OnLuaLibrariesReloaded", then fn_71011b6b5c on the GUI root.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_aca57c/UnkBufferString.h"
#include "base/global/CRntString.h"
#include "base/global/CRntStringAssign.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2744.h"
#include "game/UnkTU57.h"

using base::global::CRntString;

struct UnkObj_710118b384 {
    u8 unk_0x0[0x58];
    CRntString path;
};

void fn_710118b384(UnkObj_710118b384* self) {
    CRntString* path = &self->path;
    if (!path->data || !path->data[0])
        return;
    u32 start = CRntString_FindLastChar(path, '/', -1) + 1;
    s32 end = CRntString_FindLastChar(path, '.', -1);
    if (end == -1)
        end = self->path.length;
    const char* text = path->data + start;
    u32 length = end - start;
    UnkBufferString<0x100, g_inline_string_256_allocator_vtable> s;
    CRntString* str = s.Str();
    CRntString_AssignPrefix(str, text, length);
    CRntString_AppendCString(str, ".OnLuaLibrariesReloaded");
    fn_7100000790(str->data, "");
    fn_71011b6b5c(g_unk_717271e8f8, 0);
}
