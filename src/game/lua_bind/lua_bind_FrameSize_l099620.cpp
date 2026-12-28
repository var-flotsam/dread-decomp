// Unit 2667 (tools/tu_map.py, "lua_bind"): a GUI script function that looks up an item and a label
// source in the GUI root by name and returns the source's size at the item's frame as a property bag
// table.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../../lib/lua/lua.h"
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/PropertyBag.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkGuiFrames.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkTU1722.h"
#include "game/UnkTU2677.h"
#include "game/UnkTU2744.h"
#include "types.h"

using base::global::CStrId;

struct UnkUnit2754Item;

UnkLabelSource* CGUIManager_FindInEntryListByKey(UnkGuiRoot* root, const void* key);

// The item as far as this function reads it.
struct UnkFrameItem_l099620 {
    u8 pad_0x0[0x8];
    s32 frame;  // 0x8
};

// The root's label source for `key` (the list lookup takes the id's address).
static inline const UnkLabelSource* FindLabelSource(UnkGuiRoot* root, const CStrId& key) {
    return CGUIManager_FindInEntryListByKey(root, &key);
}

int fn_7101099620(lua_State* L) {
    const char* source_name = g_empty_text;
    const char* item_name = g_empty_text;
    if (!fn_71010c0270(L, "ss", &source_name, &item_name))
        return 0;
    auto* item = reinterpret_cast<UnkFrameItem_l099620*>(fn_71011ba1d4(g_unk_717271e8f8, CStrId(item_name, true)));
    if (!item)
        return 0;
    const UnkLabelSource* source = FindLabelSource(g_unk_717271e8f8, CStrId(source_name, true));
    if (!source)
        return 0;
    UnkLabelVec2 size = fn_7100b82b18(source, item->frame);
    PropertyBag bag;
    fn_710033187c(&bag, GameManagerIdTable().field_0x1f20, size.x);
    fn_710033187c(&bag, GameManagerIdTable().field_0x1f28, size.y);
    return fn_71010c0b40(L, "t", &bag);
}
