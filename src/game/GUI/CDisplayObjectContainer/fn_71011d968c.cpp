// GUI::CDisplayObjectContainer: adds a child at the back of the container's list unless a child with its id is
// listed already, then hands it to the GUI root (fn_71011d93e4 is the same at the front).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include "base/UnkSList.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkTU2747.h"
#include "types.h"

struct UnkChildListTag_l1d968c;
using UnkChildList_l1d968c = base::UnkSList<UnkChildListTag_l1d968c>;

struct UnkGuiContainer_l1d968c : UnkGuiDisplayObject {
    u8 pad_0x198[0x28];
    UnkChildList_l1d968c children;  // 0x1c0
};
static_assert(__builtin_offsetof(UnkGuiContainer_l1d968c, children) == 0x1c0, "layout");

static inline UnkGuiDisplayObject* FindChild(UnkGuiContainer_l1d968c* self, const base::global::CStrId& id) {
    UnkChildList_l1d968c::Node* n = self->children.head;
    if (!n)
        return nullptr;
    UnkGuiDisplayObject* found;
    do {
        UnkGuiDisplayObject* child = reinterpret_cast<UnkGuiDisplayObject*>(n->value);
        n = n->next;
        found = child->field_0x130 == id ? child : nullptr;
    } while (n && !found);
    return found;
}

// NON_MATCHING(functional): Control flow differ from the original; behaves the same on every input tools/equiv_test.py --any-kind tried, with full coverage. Owes a match.
bool fn_71011d968c(UnkGuiDisplayObject* container, UnkGuiDisplayObject* child) {
    UnkGuiContainer_l1d968c* self = static_cast<UnkGuiContainer_l1d968c*>(container);
    if (FindChild(self, child->field_0x130))
        return false;
    fn_71011cef74(child, self);
    self->children.PushBack(reinterpret_cast<u64>(child));
    if (!self->field_0x184) {
        self->field_0x184 = true;
        self->vf_0xa0();
    }
    fn_71011ba2bc(g_unk_717271e8f8, child);
    return true;
}
