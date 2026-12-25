// GUI::CDisplayObjectContainer's unit: the container's destructor (fn_71011d8e90). It destroys the child
// list (a pooled node list, base/UnkNodeOwner.h) and the name, then runs the display object's destructor.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/BlockFreeList.h"
#include "base/UnkNodeOwner.h"
#include "base/global/CRntString.h"
#include "game/GUI/CMissionLog.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkTU2747.h"
#include "types.h"

extern char g_unk_7101cb5dd0[];

template <u32 Next>
inline void UnkKeepNode_l1d8e90(UnkListNode<Next>*) {}

using UnkChildList_l1d8e90 = UnkNodeOwner<UnkListNode<8>, UnkKeepNode_l1d8e90<8>>;

struct UnkGuiContainer_l1d8e90 {
    char* vtable;
    u8 pad_0x8[0x188];
    base::global::CRntString name;  // 0x190
    u8 pad_name[0x30 - sizeof(base::global::CRntString)];
    UnkChildList_l1d8e90 children;  // 0x1c0
};
static_assert(__builtin_offsetof(UnkGuiContainer_l1d8e90, children) == 0x1c0, "layout");

void fn_71011d8e90(UnkGuiContainer_l1d8e90* self) {
    self->vtable = g_unk_7101cb5dd0 + 0x10;
    self->children.Destroy(reinterpret_cast<void**>(g_unk_7101a9d490), reinterpret_cast<void**>(g_unk_7101a9d4b0));
    CRntString_Destroy(&self->name);
    fn_71011ccfb4(reinterpret_cast<char*>(self));
}
