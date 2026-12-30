// CXParasiteStayOnPlaceBehavior unit (tools/tu_map.py unit 1229). Its destructors: the vtable, then the
// callback set at +0x20 (its vtable, the counted owner at +0x58 dropped, the base vtable, then the owned
// array of type-erased values, the path, at +0x28); fn_71007ce2ec also frees the object.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CXParasiteStayOnPlaceBehavior.h"
#include "game/UnkCallbackSetGrow.h"
#include "game/UnkTU341.h"
#include "types.h"

struct UnkXParasiteStayOnPlaceBehavior_b49a3 {
    void** vtable;
    u8 pad_0x8[0x18];
    UnkGrownSet<g_unk_7101a20950> set;  // 0x20

    ~UnkXParasiteStayOnPlaceBehavior_b49a3();
};

// A delete expression lets the compiler drop the last store into the freed object (the capacity), as
// the original's deleting destructor does.
inline UnkXParasiteStayOnPlaceBehavior_b49a3::~UnkXParasiteStayOnPlaceBehavior_b49a3() {
    UnkXParasiteStayOnPlaceBehavior_b49a3* self = this;
    self->vtable = reinterpret_cast<void**>(g_unk_7101a71848 + 0x10);
    UnkGrownSet<g_unk_7101a20950>* set = &self->set;
    set->vtable = g_unk_7101a20950 + 2;
    if (base::RefCounted* p = set->owner) {
        if (--p->ref_count == 0)
            p->Delete();
    }
    set->vtable = g_unk_7101a20998 + 2;
    // The array at +0x28 is destroyed as a member, after this.
}

void fn_71007ce1fc(UnkXParasiteStayOnPlaceBehavior_b49a3* self) {
    self->~UnkXParasiteStayOnPlaceBehavior_b49a3();
}

// By reference: the object is known to exist, so the delete has no null check.
void fn_71007ce2ec(UnkXParasiteStayOnPlaceBehavior_b49a3& self) {
    delete &self;
}
