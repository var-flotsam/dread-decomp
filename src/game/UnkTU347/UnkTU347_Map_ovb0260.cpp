// Unit 347: the destructor of a map of bound objects keyed by string ids: each bound object that is still
// attached is detached from the map and removed from the game manager, then the nodes are freed.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <string.h>

#include "base/reflection.h"
#include "game/UnkBoundMap_b260.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "types.h"

struct UnkRemovedValue_b60;
void fn_7100242ff8(void* map);

struct UnkBoundMap_b260_ovb0260;

void fn_7100262dd4(UnkBoundMap_b260_ovb0260* bound) {
    auto* self = reinterpret_cast<UnkBoundMap_b260*>(bound);
    self->vtable = reinterpret_cast<char*>(g_unk_7101a20c98) + 0x10;
    for (auto* node = self->map.first; node; node = node->next) {
        UnkBoundObject_b260* object = node->value;
        if (object->detached)
            continue;
        if (object->owner == self)
            object->owner = nullptr;
        fn_7100debc28(g_unk_7101d47310, reinterpret_cast<UnkRemovedValue_b60*>(object));
    }
    if (self->map.count) {
        auto* node = self->map.first;
        while (node) {
            auto* next = node->next;
            node->key.Reset();
            self->map.allocator->Free(node);
            node = next;
        }
        memset(self->map.buckets.data, 0, self->map.buckets.capacity * u64(8));
        self->map.count = 0;
        self->map.last = nullptr;
        self->map.first = nullptr;
    }
    fn_7100242ff8(&self->map);
    self->name.Reset();
}
