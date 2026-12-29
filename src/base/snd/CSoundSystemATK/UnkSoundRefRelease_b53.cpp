// base::snd::CSoundSystemATK (unit 99): releases one reference on a sound entry; when the last
// reference goes (or when forced), the entry's resource loses a reference too and the entry leaves
// the active list (swap with the last).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <nn/os.h>

#include "game/UnkKeyUseSystem_l103210.h"
#include "types.h"

struct UnkSoundEntry_b53;

void fn_71001033d4(u8* system, UnkSoundEntry_b53* sound, bool force) {
    UnkKeyUseSystem_l103210* self = reinterpret_cast<UnkKeyUseSystem_l103210*>(system);
    UnkKeyUser_l103210* entry = reinterpret_cast<UnkKeyUser_l103210*>(sound);
    nn::os::GetCurrentThread();
    if (!entry)
        return;
    u32 refs = entry->uses;
    if (refs == 0) {
        entry->uses = 0;
        return;
    }
    entry->uses = refs - 1;
    if (refs != 1 && !force)
        return;
    base::global::CRntVector<u64>* list = &self->ids;
    UnkKeyMap_l103210* map = self->records;
    if (map->buckets.count == 0)
        return;
    u64 key = entry->key;
    u32 index = (u32)key % map->buckets.capacity;
    UnkKeyMap_l103210::TNode** bucket = &map->buckets.data[index];
    if (!bucket)
        return;
    UnkKeyMap_l103210::TNode* first = *bucket;
    if (!first)
        return;
    UnkKeyMap_l103210::TNode* node = first;
    while (node->key != key) {
        node = node->bucket_next;
        if (!node)
            return;
    }
    node = first;
    while (node->key != key)
        node = node->bucket_next;
    UnkKeyRecord_l103210* res = node->value;
    if (res->users)
        res->users--;
    entry->uses = 0;
    u32 n = list->count;
    if (n == 0)
        return;
    u64* data = list->data;
    for (u64 i = 0; i != n; ++i) {
        if (data[i] == entry->id) {
            u32 last = n - 1;
            if (last > (u32)i)
                data[i] = data[last];
            list->count = last;
            return;
        }
    }
}
