// CEntity unit: copy of fn_7100248338 (src/game/CActor/CActor_PtrMapErase_b61.cpp), releasing through fn_7100d89f0c.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkMap_b218.h"
#include "game/UnkNode_7100248338.h"
#include "types.h"

struct UnkNodeMap_7100d89b9c;
struct UnkNode_7100d89b9c;
void fn_7100d89f0c(UnkNodeMap_7100d89b9c* map, UnkNode_7100d89b9c* node);  // removes a node

struct UnkHashedObject_A6_b63;
struct UnkPtrMap_A6_b63;
void fn_7100d89b9c(UnkPtrMap_A6_b63* self, UnkHashedObject_A6_b63* const* key) {
    auto* map = reinterpret_cast<UnkMap_b218<UnkNode_7100248338>*>(self);
    UnkHashKeyObj* k = reinterpret_cast<UnkHashKeyObj*>(*key);
    u32 b = (k->field_0x30 ^ k->field_0x34) % map->bucket_capacity;
    UnkNode_7100248338** slot = map->buckets + b;
    UnkNode_7100248338* n = *slot;
    if (!n)
        return;
    if (n->key != k) {
        UnkNode_7100248338* before;
        do {
            before = n;
            n = n->chain;
            if (!n)
                return;
        } while (n->key != k);
        slot = &before->chain;
    }
    *slot = n->chain;
    if (map->head == n)
        map->head = n->Next();
    if (map->tail == n)
        map->tail = n->Prev();
    if (n->Prev())
        n->Prev()->Next() = n->Next();
    if (n->Next())
        n->Next()->Prev() = n->Prev();
    fn_7100d89f0c(reinterpret_cast<UnkNodeMap_7100d89b9c*>(map), reinterpret_cast<UnkNode_7100d89b9c*>(n));
    --map->count;
}
