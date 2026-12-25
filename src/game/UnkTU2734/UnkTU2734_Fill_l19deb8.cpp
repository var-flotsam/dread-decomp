// Unit 2734: fills the sub-area GUI cache with every actor definition the factory holds, except those
// the scenario's list names (unless the cache is disabled).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/core/CAsset.h"
#include "game/UnkGameManager.h"
#include "game/UnkSubAreaGuiCache.h"
#include "game/UnkTU2668.h"
#include "game/UnkTU2734.h"
#include "game/UnkTU344.h"
#include "types.h"

// An actor definition as this function reads it: its key at +0x98.
struct UnkFillDef_l19deb8 {
    u8 pad_0x0[0x98];
    u64 key;  // 0x98
};

struct UnkFillDefNode_l19deb8 {
    u8 pad_0x0[0x8];
    UnkFillDef_l19deb8* def;       // 0x8
    UnkFillDefNode_l19deb8* next;  // 0x10
};

// The factory's definitions: a hash table with its first used bucket and node kept.
struct UnkFillDefTable_l19deb8 {
    u8 pad_0x0[0x10];
    UnkFillDefNode_l19deb8** buckets;  // 0x10
    u32 bucket_count;                  // 0x18
    u8 pad_0x1c[0x1c];
    u32 first_bucket;               // 0x38
    u8 pad_0x3c[0x4];
    UnkFillDefNode_l19deb8* first;  // 0x40
    u8 pad_0x48[0x10];
    u32 version;  // 0x58
};

// Walks the definitions; stops (node null) at the end or once the table has changed.
struct UnkFillDefIter_l19deb8 {
    UnkFillDefNode_l19deb8* node;
    UnkFillDefTable_l19deb8* table;
    u32 bucket;
    u32 version;

    explicit UnkFillDefIter_l19deb8(UnkFillDefTable_l19deb8* t)
        : node(t->first), table(t), bucket(t->first_bucket), version(t->version) {}

    void Next() {
        // Keeps the version read from the table on the paths that made no call.
        asm volatile("" ::: "memory");
        if (table->version != version) {
            node = nullptr;
            return;
        }
        node = node->next;
        if (node)
            return;
        while (++bucket < table->bucket_count) {
            node = table->buckets[bucket];
            if (node)
                return;
        }
        node = nullptr;
    }
};

struct UnkFillKeyNode_l19deb8 {
    u64 key;
    UnkFillKeyNode_l19deb8* next;
};

struct UnkFillScenario_l19deb8 {
    u8 pad_0x0[0x8c8];
    UnkFillKeyNode_l19deb8* skipped;  // 0x8c8

    s32 IndexOf(u64 key) const {
        u32 index = 0;
        for (UnkFillKeyNode_l19deb8* it = skipped; it; it = it->next, ++index) {
            if (it->key == key)
                return index;
        }
        return -1;
    }
};

// CLEANUP(steering): barrier: keeps the load of the table's version after every definition, not only after the call
void fn_710119deb8(UnkSubAreaGuiCache* cache) {
    UnkGameManager* manager = g_unk_7101d47310;
    if (manager->field_0x1aa8)
        return;
    auto* scenario = reinterpret_cast<UnkFillScenario_l19deb8*>(manager->field_0x608);
    auto* table = reinterpret_cast<UnkFillDefTable_l19deb8*>(g_unk_71726a0220);
    for (UnkFillDefIter_l19deb8 it(table); it.node; it.Next()) {
        UnkFillDef_l19deb8* def = it.node->def;
        if (!scenario || scenario->IndexOf(def->key) < 0)
            fn_710119dff8(cache, reinterpret_cast<base::core::CAsset*>(def), false);
    }
    fn_710109d0a0();
}
