// In the GUI manager's unit (unit 2744 of tools/tu_map.py): the display object a path names, from
// the root's menu (game/UnkGuiRoot.h). "[Root]" names the menu itself; any other path is looked up
// among its children (fn_71011d9508). Null without a menu.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../../game_s7/UnkGuiS7.h"
#include "base/global/StringPoolInternals.h"
#include "game/UnkGuiRoot.h"

UnkGuiDisplayObject* CGUIManager_FindDisplayObjectByPath(UnkGuiRoot* root, const char* const* path) {
    if (!root->root_object)
        return nullptr;
    if (StringBuffer_Differs(reinterpret_cast<char*>(const_cast<const char**>(path)), "[Root]"))
        return unk_gui::fn_71011d9508(root->root_object, path);
    return root->root_object;
}
