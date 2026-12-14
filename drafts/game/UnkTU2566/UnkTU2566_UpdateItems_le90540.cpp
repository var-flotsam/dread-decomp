// Unit 2566 (the minimap manager): advances every item of the item table (a chained hash table walked from
// its first node, stopping when the table changes under the walk), then the transitions of two arrays of
// records and three single ones, by `dt`. Names and layouts are placeholders.
#include "base/global/ChainedHashSet.h"
#include "game/UnkTU2567.h"
#include "types.h"

struct UnkMinimapItem;
void fn_7100eb8978(UnkMinimapItem* item, f32 dt);

struct UnkMinimapItemSlot {
    u8 pad_0x0[0x578];
};

struct UnkMinimapItemNode {
    u8 pad_0x0[8];
    u32 count;
    UnkMinimapItemSlot slots[4];
    u8 pad_0x15ec[0xc];
    UnkMinimapItemNode* next;
};
static_assert(__builtin_offsetof(UnkMinimapItemNode, next) == 0x15f8, "UnkMinimapItemNode layout");

struct UnkMinimapTransitionRecord {
    u8 pad_0x0[0x40];
    u8 transition[0xd8];
};
static_assert(sizeof(UnkMinimapTransitionRecord) == 0x118, "UnkMinimapTransitionRecord layout");

struct UnkMinimapTransitionArray {
    UnkMinimapTransitionRecord* data;
    u8 pad_0x8[8];
    u32 count;
};

using UnkMinimapItemSet = base::global::PooledChainedHashSet<UnkMinimapItemNode>;

struct UnkMinimapItemTable {
    UnkMinimapItemSet items;  // 0x0
    u8 pad_0x90[0xc8];
    UnkMinimapTransitionArray a;  // 0x158
    u8 pad_0x170[0x70];
    UnkMinimapTransitionArray b;  // 0x1e0
    u8 pad_0x1f8[0x68];
    u8 transition_0x260[0xd8];
    u8 transition_0x338[0x128];
    u8 transition_0x460[0xd8];
};
static_assert(__builtin_offsetof(UnkMinimapItemTable, b) == 0x1e0, "UnkMinimapItemTable layout");
static_assert(__builtin_offsetof(UnkMinimapItemTable, transition_0x260) == 0x260, "UnkMinimapItemTable layout");

struct UnkMinimapManager {
    u8 pad_0x0[0xd64210];
    UnkMinimapItemTable table;
};

// An iteration over the set, in bucket order.
struct UnkMinimapItemIter {
    UnkMinimapItemSet* set;
    UnkMinimapItemNode* node;
    u32 bucket;
    u32 changes;

    explicit UnkMinimapItemIter(UnkMinimapItemSet* s)
        : set(s), node(s->first_node), bucket(s->first_bucket), changes(s->version) {}
    bool Changed() const { return set->version != changes; }
    void Next() {
        node = node->next;
        while (!node) {
            if (++bucket >= set->buckets.count)
                return;
            node = set->buckets.data[bucket];
        }
    }
};

void fn_7100e90540(UnkMinimapManager* self, f32 dt) {
    UnkMinimapItemTable& table = self->table;
    for (UnkMinimapItemIter it(&table.items); it.node; it.Next()) {
        for (u32 i = 0; i < it.node->count; ++i)
            fn_7100eb8978(reinterpret_cast<UnkMinimapItem*>(&it.node->slots[i]), dt);
        if (it.Changed())
            break;
    }
    for (u32 i = 0; i < table.b.count; ++i)
        fn_7100eb7470(table.b.data[i].transition, dt);
    for (u32 i = 0; i < table.a.count; ++i)
        fn_7100eb7470(table.a.data[i].transition, dt);
    fn_7100eb7470(table.transition_0x260, dt);
    fn_7100eb7470(table.transition_0x338, dt);
    fn_7100eb7470(table.transition_0x460, dt);
}
