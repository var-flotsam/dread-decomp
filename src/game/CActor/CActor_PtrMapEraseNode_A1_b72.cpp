// CActor's unit (tools/tu_map.py unit 341): erases an object pointer's node from a chained hash map
// (hashed by the two words at +0x30 of the object; the layout of src/game/CActor/CActor_PtrMapErase_b61.cpp):
// the node is unlinked from its bucket chain (+0x40) and the list of all nodes (next +0x30, prev +0x38),
// destroyed with fn_710024515c and freed through the map's allocator. Returns the node after it in
// the list.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkMap_b218.h"
#include "game/UnkNode_7100248338.h"
#include "types.h"

struct UnkHashedObject_A1b72;
struct UnkPtrMap_A1b72;
struct UnkPtrNode_A1b72;
void fn_710024515c(UnkPtrNode_A1b72* node);  // the node's destructor

UnkNode_7100248338* fn_710024536c(UnkPtrMap_A1b72* self, UnkHashedObject_A1b72* const* key) {
    auto* map = reinterpret_cast<UnkMap_b218<UnkNode_7100248338>*>(self);
    UnkHashKeyObj* k = reinterpret_cast<UnkHashKeyObj*>(*key);
    u32 b = (k->field_0x30 ^ k->field_0x34) % map->bucket_capacity;
    UnkNode_7100248338** bucket = map->buckets + b;
    UnkNode_7100248338* n = *bucket;
    if (!n)
        return nullptr;
    UnkNode_7100248338* before = nullptr;
    while (n->key != k) {
        before = n;
        n = n->chain;
        if (!n)
            return nullptr;
    }
    asm("" : "+r"(before));  // keeps &before->chain out of the search loop
    *(before ? &before->chain : bucket) = n->chain;
    if (map->head == n)
        map->head = n->Next();
    if (map->tail == n)
        map->tail = n->Prev();
    if (n->Prev())
        n->Prev()->Next() = n->Next();
    UnkNode_7100248338* r = nullptr;
    if (n->Next()) {
        n->Next()->Prev() = n->Prev();
        r = n->Next();
    }
    fn_710024515c(reinterpret_cast<UnkPtrNode_A1b72*>(n));
    map->allocator->Free(n);
    --map->count;
    return r;
}
