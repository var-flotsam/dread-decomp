// Unit 2566 (minimap): finds the record chained under a key in a hash table of records and returns its part at an
// index, constructing the parts up to that index first.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkMinimapManagerView.h"
#include "game/UnkTU2566.h"
#include "game/UnkTU2567.h"
#include "game_s2/UnkKeyBody.h"
#include "types.h"

struct UnkKeyHolder_le91018;

struct UnkRecordTable_le91018 {
    u8 pad_0x0[0xd64210];
    u8 buckets[8];     // 0xd64210
    u32 bucket_count;  // 0xd64218
    u32 modulus;       // 0xd6421c
};

// NON_MATCHING(minor): the same instructions in another order or with other registers; passes tools/equiv_test.py.
void* fn_7100e91018(UnkRecordTable_le91018* self, UnkKeyHolder_le91018** keyRef, u32 index) {
    if (self->bucket_count) {
        auto* key = reinterpret_cast<const UnkKeyBody*>(*keyRef);
        u32 hash = key->field_0x30 ^ key->field_0x34;
        u32 bucket = hash % self->modulus;
        if (bucket < self->bucket_count) {
            UnkMinimapIconNode* node = *reinterpret_cast<UnkMinimapIconNode**>(
                fn_7100eb3814(reinterpret_cast<UnkRecordBuckets*>(self->buckets), bucket));
            for (; node; node = node->next) {
                if (static_cast<void*>(node->key) != *keyRef)
                    continue;
                if (index + 1 > node->count) {
                    for (u32 i = node->count; i < index + 1; ++i)
                        fn_7100eb7680(node->items() + i);
                    node->count = index + 1;
                }
                return node->items() + index;
            }
        }
    }
    return nullptr;
}
