// CActor's unit (tools/tu_map.py unit 341): collection slot 0x128 (fn_7100248338) of a reflected chained
// hash map keyed by an object pointer (hashed by the two words at +0x30 of the object): the key's node
// is unlinked from its bucket chain (+0x40) and from the list of all nodes (next +0x30, prev +0x38; the
// map's ends at +0x40 and +0x38), then released through fn_71002486a8, and the count drops.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkMap_b218.h"
#include "game/UnkNode_7100248338.h"
#include "game/UnkTU341.h"
#include "types.h"

struct UnkNodeMap_710025ad0c;
struct UnkNode_710025ad0c;
struct UnkHashedObject_b61;
struct UnkPtrMap_b61;

void fn_7100248338(UnkPtrMap_b61* self, UnkHashedObject_b61* const* key) {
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
    fn_71002486a8(reinterpret_cast<UnkNodeMap_710025ad0c*>(map), reinterpret_cast<UnkNode_710025ad0c*>(n));
    --map->count;
}
