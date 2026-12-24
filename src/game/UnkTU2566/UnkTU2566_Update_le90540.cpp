// Unit 2566 (the minimap manager): advances every item of the item table (a chained hash set walked from its
// first node, stopping when the set changes under the walk), then the transitions of two arrays of records and
// three single ones, by `dt`. Names and layouts are placeholders.
#include "base/global/ChainedHashSet.h"
#include "game/UnkTU2567.h"
#include "types.h"

struct UnkMinimapItem_ovb0187;
void fn_7100eb8978(UnkMinimapItem_ovb0187* item, f32 dt);

struct UnkMinimapItemSlot {
    u8 pad_0x0[0x578];
};

struct UnkMinimapItemSlots {
    u32 count;
    alignas(4) u8 storage[4 * sizeof(UnkMinimapItemSlot)];

    UnkMinimapItemSlot* begin() { return reinterpret_cast<UnkMinimapItemSlot*>(storage); }
    UnkMinimapItemSlot* end() { return begin() + count; }
};

struct UnkMinimapItemNode {
    u8 pad_0x0[8];
    UnkMinimapItemSlots slots;  // 0x8
    u8 pad_0x15ec[0xc];
    UnkMinimapItemNode* next;
};
static_assert(__builtin_offsetof(UnkMinimapItemNode, next) == 0x15f8, "UnkMinimapItemNode layout");

struct UnkMinimapTransition {
    u8 data[0xd8];

    void Update(f32 dt) { fn_7100eb7470(this, dt); }
};

struct UnkMinimapTransitionRecord {
    u8 pad_0x0[0x40];
    UnkMinimapTransition transition;
};
static_assert(sizeof(UnkMinimapTransitionRecord) == 0x118, "UnkMinimapTransitionRecord layout");

struct UnkMinimapTransitionArray {
    UnkMinimapTransitionRecord* data;
    u64* ids;
    u32 count;

    UnkMinimapTransitionRecord* begin() { return data; }
    UnkMinimapTransitionRecord* end() { return data + count; }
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

// An iteration over the set, in bucket order; it ends early once the set has changed.
struct UnkMinimapItemIter {
    UnkMinimapItemSet* set;
    UnkMinimapItemNode* node;
    u32 bucket;
    u32 version;

    explicit UnkMinimapItemIter(UnkMinimapItemSet* s)
        : set(s), node(s->first_node), bucket(s->first_bucket), version(s->version) {}

    void Next() {
        if (set->version != version) {
            node = nullptr;
            set = nullptr;
            return;
        }
        node = node->next;
        if (!node) {
            while (!node) {
                if (++bucket >= set->buckets.count) {
                    node = nullptr;
                    break;
                }
                node = set->buckets.data[bucket];
            }
        }
    }
};

void fn_7100e90540(UnkMinimapManager* self, f32 dt) {
    UnkMinimapItemTable& table = self->table;
    for (UnkMinimapItemIter it(&table.items); it.node; it.Next()) {
        for (UnkMinimapItemSlot& slot : it.node->slots)
            fn_7100eb8978(reinterpret_cast<UnkMinimapItem_ovb0187*>(&slot), dt);
    }
    if (table.b.count) {
        UnkMinimapTransitionRecord* record = table.b.begin();
        UnkMinimapTransitionRecord* end = table.b.end();
        do {
            record->transition.Update(dt);
        } while (++record != end);
    }
    if (table.a.count) {
        UnkMinimapTransitionRecord* record = table.a.begin();
        UnkMinimapTransitionRecord* end = table.a.end();
        do {
            record->transition.Update(dt);
        } while (++record != end);
    }
    fn_7100eb7470(table.transition_0x260, dt);
    fn_7100eb7470(table.transition_0x338, dt);
    fn_7100eb7470(table.transition_0x460, dt);
}
