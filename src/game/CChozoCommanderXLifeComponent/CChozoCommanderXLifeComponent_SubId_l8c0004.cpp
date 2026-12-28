// Unit 1369 (CChozoCommanderXLifeComponent): the sub-id a qualified name keeps for `name`, from its chained
// map at +0xd0 keyed by string id; a missing one is built and inserted.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkTunableLine.h"
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/global/ChainedHashSet.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkStruct_71003327a4_Value.h"
#include "game/UnkSubId_7100fc4b34.h"
#include "game/UnkTU57.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;
using base::global::StringPoolEntry;

// The pooled data behind a string id: its text at +0x10 and a count of the reads at +0x44.
struct UnkIdText_l8c0004 {
    u8 pad_0x0[0x10];
    CRntString text;
    u8 pad_0x40[4];
    u32 reads;
};

static inline const CRntString* UseText(const CStrId& id) {
    UnkIdText_l8c0004* text = reinterpret_cast<UnkIdText_l8c0004*>(id.data);
    ++text->reads;
    return &text->text;
}

struct UnkSubIdNode_l8c0004 {
    CStrId key;
    UnkSubId_7100fc4b34 value;   // 0x8
    UnkSubIdNode_l8c0004* next;  // 0x18
};

// The chained map (base/global/ChainedHashSet.h).
struct UnkSubIdMap_l8c0004 : base::global::ChainedHashSet<UnkSubIdNode_l8c0004> {
    UnkSubIdNode_l8c0004** Bucket(u32 index) {
        return reinterpret_cast<UnkSubIdNode_l8c0004**>(
            fn_7100332978(reinterpret_cast<UnkMap_71003327a4*>(&buckets), index));
    }
    // The bucket of a CRC-64 (its two halves folded), or ~0 while there are no buckets.
    u32 BucketOf(const s64& key) const {
        if (!buckets.count)
            return 0xffffffff;
        const u32* half = reinterpret_cast<const u32*>(&key);
        return (half[0] ^ half[1]) % buckets.capacity;
    }

    // The node whose name has the text's CRC-64, or null.
    UnkSubIdNode_l8c0004* Find(const CRntString& text) {
        if (buckets.count) {
            u32 index = BucketOf(text.key);
            if (index < buckets.count) {
                UnkSubIdNode_l8c0004* node = *Bucket(index);
                const s64 key = text.key;
                for (; node; node = node->next) {
                    UseText(node->key);
                    UseText(node->key);
                    if (reinterpret_cast<UnkIdText_l8c0004*>(node->key.data)->text.key == key)
                        return node;
                }
            }
        }
        return nullptr;
    }

    // A new node for `id`, put at the head of its bucket.
    UnkSubIdNode_l8c0004* Add(const CStrId& id, const UnkStruct_71003327a4_Value& value) {
        ++version;
        UnkSubIdNode_l8c0004* node = static_cast<UnkSubIdNode_l8c0004*>(
            node_allocator->Allocate(sizeof(UnkSubIdNode_l8c0004), 8, node_flags));
        if (node) {
            new (&node->key) CStrId(id);
            new (&node->value.id) CStrId(value.field_0x0);
            node->value.field_0x8 = value.field_0x8;
            node->next = nullptr;
        }
        u32 index = BucketOf(reinterpret_cast<UnkIdText_l8c0004*>(id.data)->text.key);
        u32 first = first_bucket;
        first_bucket = index < first ? index : first;
        if (index <= first)
            first_node = node;
        UnkSubIdNode_l8c0004** slot = Bucket(index);
        node->next = *slot;
        *slot = node;
        ++node_count;
        return node;
    }
};

struct UnkNamedSubIds_l8c0004 {
    UnkQualifiedName name;
    UnkSubIdMap_l8c0004 sub_ids;  // 0xd0
};
static_assert(__builtin_offsetof(UnkNamedSubIds_l8c0004, sub_ids) == 0xd0, "layout");

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
const UnkSubId_7100fc4b34& fn_71008c0004(UnkQualifiedName* self, const char* name) {
    UnkNamedSubIds_l8c0004* owner = reinterpret_cast<UnkNamedSubIds_l8c0004*>(self);
    UnkTunableLine str;
    CRntString_AppendCString(str.Str(), name);
    UnkSubIdMap_l8c0004& map = owner->sub_ids;
    UnkSubIdNode_l8c0004* node = map.Find(*str.Str());
    if (!node) {
        CStrId id(*str.Str(), true);
        UnkStruct_71003327a4_Value value(reinterpret_cast<UnkStruct_71003327a4*>(owner), str.Str());
        node = map.Add(id, value);
    }
    return node->value;
}
