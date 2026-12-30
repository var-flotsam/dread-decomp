// CCharClassGrabComponent unit (tools/tu_map.py, reflection hint). fn_7100790da8: a destructor body:
// the vtable, the string id at +0x88 reset to the pool's empty id (released when its count drops to
// zero), then the list member at +0x58 (its vtable, then each node of the list at +0x68 destroyed by
// fn_7100431cec and freed through the allocator at +0x78; the count at +0x60 and both ends cleared)
// and the base destructor fn_71011acd74.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkNodeOwner.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CCharClassComponent.h"
#include "game/CCharClassGrabComponent.h"
#include "game/CChozoCommanderKiGrabAttack.h"
#include "game/UnkCharClassGrabComponent_7100790da8.h"
#include "base/UnkVtableList.h"

using base::global::StringPoolEntry;
using base::global::StringPool;

// Signatures as src/game/CCharClassCollisionComponent/CCharClassCollisionComponent.cpp and
// src/game/CUsableComponent/fn_7100a9e6bc.cpp declare them.
struct UnkIdObject_8da5c0;

struct UnkGrabComponent_b43a2;
void CCharClassGrabComponent_Destroy(UnkGrabComponent_b43a2* component) {
    auto* self = reinterpret_cast<UnkCharClassGrabComponent_7100790da8*>(component);
    self->vtable = &g_unk_7101a6f508[2];
    if (StringPool* pool = g_string_pool) {
        StringPoolEntry** id = &self->id;
        if (*id && *id != &pool->empty) {
            --(*id)->ref_count;
            if ((*id)->ref_count == 0) {
                StringPool_Release(pool, *id);
                pool = g_string_pool;
            }
        }
        *id = &pool->empty;
    }
    base::UnkVtableList<UnkListNode<0x88>>* list = &self->list;
    list->vtable = &g_unk_7101a6f558[2];
    for (UnkListNode<0x88>* node = list->head; node;) {
        UnkListNode<0x88>* next = node->next;
        fn_7100431cec(node);
        list->allocator->Free(node);
        node = next;
    }
    list->count = 0;
    list->head = nullptr;
    list->tail = nullptr;
    fn_71011acd74(reinterpret_cast<UnkIdObject_8da5c0*>(self));
}
