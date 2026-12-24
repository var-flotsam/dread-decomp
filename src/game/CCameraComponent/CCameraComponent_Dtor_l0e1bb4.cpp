// CCameraComponent's unit (tools/tu_map.py unit 2691): the component's destructor. Releases three
// references, destroys its members in reverse order and runs the base component's destructor.
// Names and layouts are placeholders.
#include "base/UnkKeyedStrIds.h"
#include "base/global/CRntVector.h"
#include "game/CCameraComponent.h"
#include "game/UnkComponent.h"
#include "game/UnkTU2732.h"
#include "game/UnkTU39.h"
#include "game_s2/WeakHandle.h"
#include "reflected/CCameraComponent.h"
#include "types.h"

void fn_71010e1d70(UnkKeyedStrIds* self);

static inline void Release(WeakHandle* held) {
    if (held && --held->ref_count == 0)
        held->vf_0x10();
}

// Frees the nodes and leaves the list empty, as its destructor does.
template <class T>
static inline void DestroyList(base::LinkedList<T>* list, char* vtable) {
    *reinterpret_cast<char**>(list) = vtable + 0x10;
    for (auto* n = list->first; n;) {
        auto* next = n->next;
        list->allocator->Free(n);
        n = next;
    }
    list->count = 0;
    list->first = nullptr;
    list->last = nullptr;
}

void fn_71010e1bb4(CCameraComponent* self) {
    *reinterpret_cast<char**>(self) = g_unk_7101cb1390 + 0x10;
    Release(self->field_0xc48);
    Release(self->field_0xc38);
    Release(self->field_0xc30);
    fn_710119ad3c(&self->field_0x280);
    fn_7100030a50(reinterpret_cast<UnkMoveSlot_0xb0*>(&self->field_0x1a8));
    fn_7100030a50(reinterpret_cast<UnkMoveSlot_0xb0*>(&self->field_0xf0));
    DestroyList(&self->field_0xa8, g_unk_7101cb1530);
    fn_71010e1d70(reinterpret_cast<UnkKeyedStrIds*>(&self->field_0x80));
    DestroyList(&self->field_0x50, g_unk_7101cb1510);
    fn_71010c4194(reinterpret_cast<UnkBaseComponent*>(self));
}
