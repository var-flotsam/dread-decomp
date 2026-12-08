// Unit 2734: fills the sub-area GUI cache with every actor definition the factory holds, except those
// the scenario's list names (unless the cache is disabled). Names and layouts are placeholders.
#include "base/core/CAsset.h"
#include "game/UnkGameManager.h"
#include "game/UnkSubAreaGuiCache.h"
#include "game/UnkTU2668.h"
#include "game/UnkTU344.h"
#include "types.h"

void fn_710119dff8(UnkSubAreaGuiCache* self, base::core::CAsset* def, bool flag);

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
    s32 version;  // 0x58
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

// Where the scenario's list names the definition; -1 when it does not, or there is no scenario.
static inline s32 SkippedIndex(const UnkFillScenario_l19deb8* scenario, const UnkFillDef_l19deb8* def) {
    if (!scenario)
        return -1;
    return scenario->IndexOf(def->key);
}

void fn_710119deb8(UnkSubAreaGuiCache* cache) {
    UnkGameManager* manager = g_unk_7101d47310;
    if (manager->field_0x1aa8)
        return;
    auto* table = reinterpret_cast<UnkFillDefTable_l19deb8*>(g_unk_71726a0220);
    UnkFillDefNode_l19deb8* node = table->first;
    if (node) {
        auto* scenario = reinterpret_cast<UnkFillScenario_l19deb8*>(manager->field_0x608);
        u32 bucket = table->first_bucket;
        s32 version = table->version;
        while (node) {
            UnkFillDef_l19deb8* def = node->def;
            if (SkippedIndex(scenario, def) < 0)
                fn_710119dff8(cache, reinterpret_cast<base::core::CAsset*>(def), false);
            if (table->version != version)
                break;
            node = node->next;
            while (!node) {
                if (++bucket >= table->bucket_count)
                    goto done;
                node = table->buckets[bucket];
            }
        }
    }
done:
    fn_710109d0a0();
}
