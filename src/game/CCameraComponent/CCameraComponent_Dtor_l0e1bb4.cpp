// CCameraComponent's unit (tools/tu_map.py unit 2691): the component's destructor. Releases three
// references, destroys its members in reverse order and runs the base component's destructor.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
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
    Release(self->timed_interp_ctrl);
    Release(self->camera_collision);
    Release(self->previous_camera_collision);
    fn_710119ad3c(&self->input_listener);
    fn_7100030a50(reinterpret_cast<UnkMoveSlot_0xb0*>(&self->far_values));
    fn_7100030a50(reinterpret_cast<UnkMoveSlot_0xb0*>(&self->near_values));
    DestroyList(&self->effects, g_unk_7101cb1530);
    fn_71010e1d70(reinterpret_cast<UnkKeyedStrIds*>(&self->ctrls));
    DestroyList(&self->ctrls_by_priority, g_unk_7101cb1510);
    fn_71010c4194(reinterpret_cast<UnkBaseComponent*>(self));
}
