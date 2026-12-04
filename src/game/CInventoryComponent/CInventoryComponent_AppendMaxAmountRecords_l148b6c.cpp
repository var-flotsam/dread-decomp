// CInventoryComponent: appends three report records, each a key id with the inventory's amount
// of one item (max life, missile max, power bomb max) as an integer. Names and layouts are placeholders.
#include "base/UnkDestructors.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CBossAIComponent.h"
#include "game/CInventoryComponent.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkItemProperties.h"
#include "game/UnkRecord_7101147868.h"
#include "types.h"

using base::global::CStrId;

extern CStrId g_unk_7172a093f8 __attribute__((visibility("hidden")));
extern CStrId g_unk_7172a09400 __attribute__((visibility("hidden")));
extern CStrId g_unk_7172a09408 __attribute__((visibility("hidden")));

struct UnkKeyData {
    u8 unk_0x0[0x30];
    u32 field_0x30;
    u32 field_0x34;
};

struct UnkAmountNode {
    UnkKeyData* key;
    f32* value;
    u8 unk_0x10[0x10];
    UnkAmountNode* next;
};

struct UnkInventory_7101147868 {
    u8 unk_0x0[0x50];
    UnkAmountNode** buckets;
    u32 count;
    u32 modulus;
};

// The amount held under an item's qualified id (built on first use); an absent item is added at zero.
static inline f32 AmountOf(UnkInventory_7101147868* self, UnkPropertyEx<>& item) {
    UnkQualifiedId& qid = ItemQualifiedId(item);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(item), base::global::CStrId::Empty());
    if (self->count != 0) {
        UnkKeyData* key = reinterpret_cast<UnkKeyData*>(qid.id.data);
        u32 index = (key->field_0x30 ^ key->field_0x34) % self->modulus;
        UnkAmountNode** bucket = self->buckets + index;
        if (bucket) {
            for (UnkAmountNode* node = *bucket; node; node = node->next) {
                if (node->key == key) {
                    if (node->value)
                        return *node->value;
                    break;
                }
            }
        }
    }
    fn_7101142a28(reinterpret_cast<UnkInventory*>(self), qid, false, true, true, 0.0f, 0.0f);
    return 0.0f;
}

void fn_7101148b6c(UnkInventory_7101147868* self, base::global::CRntVector<UnkRecord_7101147868>* records) {
    fn_71003af880(records, UnkRecord_7101147868(g_unk_7172a093f8, (s64)AmountOf(self, g_unk_717275a058)));
    fn_71003af880(records, UnkRecord_7101147868(g_unk_7172a09400, (s64)AmountOf(self, g_unk_717275a218)));
    fn_71003af880(records, UnkRecord_7101147868(g_unk_7172a09408, (s64)AmountOf(self, g_unk_717275a298)));
}
