// A destructor in the game::logic::collision::CCollider unit: fn_7100d3b4c8 releases the object at +0x158
// (owned when +0x160 is set: its slot 0x10 and then the collider's own slot 0x38; else unlinked through
// fn_7100d35a74), clears +0x164, empties the node list at +0x128 (nodes freed through the allocator at
// +0x148), then runs the base destructor fn_7100d35944.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkPtrListNode.h"
#include "game/logic/collision/CBroadphaseObject.h"
#include "game/logic/collision/CCollider.h"
#include "game/logic/collision/UnkColliderDtor.h"

void CCollider_Destroy(UnkColliderDtor* self) {
    self->vtable = reinterpret_cast<void**>(g_unk_7101aa85b0 + 0x10);
    if (self->field_0x160) {
        if (self->field_0x158) {
            self->field_0x158->vf_0x10();
            self->field_0x158 = nullptr;
            self->field_0x160 = false;
            self->vf_0x38();
        }
    } else if (self->field_0x158) {
        self->field_0x158 = nullptr;
        fn_7100d35a74(self);
    }
    self->field_0x164 = 0;
    self->list_vtable = reinterpret_cast<void**>(g_unk_7101aa8660 + 0x10);
    for (UnkPtrListNode* n = self->head; n;) {
        UnkPtrListNode* next = n->next;
        self->allocator->Free(n);
        n = next;
    }
    self->count = 0;
    self->head = nullptr;
    self->tail = nullptr;
    fn_7100d35944(self);
}
