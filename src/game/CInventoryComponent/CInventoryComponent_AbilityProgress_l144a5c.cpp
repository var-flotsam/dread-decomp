// CInventoryComponent unit (tools/tu_map.py unit 2710): how far the player is along the abilities in the order the
// game gives them, as the play report records it: the number of abilities held before the first one that is missing.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntDictionary.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkItemProperties.h"
#include "types.h"

using base::global::CRntDictionary;
using base::global::CRntVector;
using base::global::CStrId;

struct UnkInventory_l144a5c {
    u8 pad_0x0[0x40];
    CRntDictionary<CStrId, f32*> amounts;  // 0x40
};
static_assert(__builtin_offsetof(UnkInventory_l144a5c, amounts.buckets) == 0x50, "layout");

struct UnkAbilityNode_l144a5c {
    CStrId name;
    s32 held;                       // 0x8
    UnkAbilityNode_l144a5c* next;   // 0x10: in the map's list
    UnkAbilityNode_l144a5c* prev;   // 0x18
    UnkAbilityNode_l144a5c* chain;  // 0x20: in its bucket

    // From the map's allocator; null when it has no memory.
    static void* operator new(size_t size, base::IAllocator* allocator, u32 flags) noexcept {
        return allocator->Allocate(size, 8, flags);
    }

    // The links, through accessors as CRntDictionary's are.
    UnkAbilityNode_l144a5c*& Next() { return next; }
    UnkAbilityNode_l144a5c*& Prev() { return prev; }
};
static_assert(sizeof(UnkAbilityNode_l144a5c) == 0x28, "layout");

// Whether each ability is held, by the area it is found in and its name, in the order they were added
// (laid out as base/global/CRntDictionary.h).
struct UnkAbilityMap_l144a5c {
    base::IAllocator* allocator = GetDefaultAllocator();
    u32 flags = 0xe;
    u32 count = 0;
    CRntVector<UnkAbilityNode_l144a5c*> buckets{0xe};
    UnkAbilityNode_l144a5c* last = nullptr;
    UnkAbilityNode_l144a5c* first = nullptr;

    UnkAbilityMap_l144a5c() { ResizeBuckets(11); }
    ~UnkAbilityMap_l144a5c() {
        Clear();
        buckets.Free();
    }

    void ResizeBuckets(u32 n) {
        if (buckets.count < n) {
            if (buckets.capacity < n) {
                auto** p = static_cast<UnkAbilityNode_l144a5c**>(
                    buckets.allocator->Allocate((u64)n * sizeof(UnkAbilityNode_l144a5c*), 8, buckets.flags));
                if (buckets.data) {
                    __builtin_memcpy(p, buckets.data, (u64)buckets.count * sizeof(UnkAbilityNode_l144a5c*));
                    buckets.allocator->Free(buckets.data);
                }
                buckets.capacity = n;
                buckets.data = p;
            }
            __builtin_memset(&buckets.data[buckets.count], 0,
                             (u64)(n - buckets.count) * sizeof(UnkAbilityNode_l144a5c*));
            buckets.count = n;
        } else if (n < buckets.count) {
            buckets.count = n;
        }
    }

    UnkAbilityNode_l144a5c** Bucket(const CStrId& name) {
        if (buckets.count == 0)
            return nullptr;
        u32 index = name.Hash() % buckets.capacity;
        return buckets.data + index;
    }

    UnkAbilityNode_l144a5c* NewNode(const CStrId& name, s32 held) {
        return new (allocator, flags) UnkAbilityNode_l144a5c{name, held, nullptr, nullptr, nullptr};
    }

    // Adds a node at the head of its bucket and the end of the list, and returns it.
    UnkAbilityNode_l144a5c* Add(const CStrId& name, s32 held) {
        UnkAbilityNode_l144a5c** bucket = Bucket(name);
        UnkAbilityNode_l144a5c* chain = *bucket;
        UnkAbilityNode_l144a5c* node = NewNode(name, held);
        node->chain = chain;
        *bucket = node;
        if (!first) {
            first = node;
        } else if (last) {
            node->Prev() = last;
            last->Next() = node;
        }
        last = node;
        ++count;
        return node;
    }

    void Clear() {
        if (count == 0)
            return;
        for (UnkAbilityNode_l144a5c* node = first; node;) {
            UnkAbilityNode_l144a5c* next = node->next;
            node->~UnkAbilityNode_l144a5c();
            allocator->Free(node);
            node = next;
        }
        __builtin_memset(buckets.data, 0, (u64)buckets.capacity * sizeof(UnkAbilityNode_l144a5c*));
        count = 0;
        last = nullptr;
        first = nullptr;
    }
};
static_assert(sizeof(UnkAbilityMap_l144a5c) == 0x48, "layout");

// The item's qualified id, built on first use.
static inline const CGameBBPropID& ItemId(UnkPropertyEx<>& item) {
    CGameBBPropID& qid = ItemQualifiedId(item);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(item), CStrId::Empty());
    return qid;
}

static inline bool Has(const UnkInventory_l144a5c* self, UnkPropertyEx<>& item) {
    f32* const* amount = self->amounts.Find(ItemId(item).id);
    return amount && *amount && **amount > 0.0f;
}

s64 fn_7101144a5c(void* object) {
    auto* self = static_cast<UnkInventory_l144a5c*>(object);
    UnkAbilityMap_l144a5c abilities;
    abilities.Add(CStrId("Artaria Charge beam", true), Has(self, g_unk_717275a518));
    abilities.Add(CStrId("Artaria Spider Magnet", true), Has(self, g_unk_717275a9d8));
    abilities.Add(CStrId("Artaria Phantom Cloak", true), Has(self, g_unk_717275aa58));
    abilities.Add(CStrId("Dairon Wide Beam", true), Has(self, g_unk_717275a5d8));
    abilities.Add(CStrId("Cataris Morph Ball", true), Has(self, g_unk_717275a8d8));
    abilities.Add(CStrId("Artaria Varia Suit", true), Has(self, g_unk_717275a498));
    abilities.Add(CStrId("Cataris Diffusion Beam", true), Has(self, g_unk_717275a558));
    abilities.Add(CStrId("Dairon Bomb", true), Has(self, g_unk_717275a4d8));
    abilities.Add(CStrId("Burenia Flash Shift", true), Has(self, g_unk_717275aad8));
    abilities.Add(CStrId("Dairon Speed Booster", true), Has(self, g_unk_717275aa98));
    abilities.Add(CStrId("Artaria Grapple Beam", true), Has(self, g_unk_717275a598));
    abilities.Add(CStrId("Ghavoran Super Missiles", true), Has(self, g_unk_717275a758));
    abilities.Add(CStrId("Elun Plasma Beam", true), Has(self, g_unk_717275a6d8));
    abilities.Add(CStrId("Ghavoran Spin Boost", true), Has(self, g_unk_717275a898));
    abilities.Add(CStrId("Ghavoran Ice missiles", true), Has(self, g_unk_717275a798));
    abilities.Add(CStrId("Ghavoran Pulse Radar", true), Has(self, g_unk_717275ab58));
    abilities.Add(CStrId("Ferenia Storm Missile", true), Has(self, g_unk_717275ab98));
    abilities.Add(CStrId("Ferenia Space Jump", true), Has(self, g_unk_717275a958));
    abilities.Add(CStrId("Burenia Gravity Suit", true), Has(self, g_unk_717275a458));
    abilities.Add(CStrId("Artaria Screw Attack", true), Has(self, g_unk_717275a918));
    abilities.Add(CStrId("Ghavoran Cross Bomb", true), Has(self, g_unk_717275a7d8));
    abilities.Add(CStrId("Ferenia Wave Beam", true), Has(self, g_unk_717275a658));
    abilities.Add(CStrId("Hanubia Metroidnization", true), Has(self, g_unk_717275ab18));
    abilities.Add(CStrId("Hanubia Power Bomb", true), Has(self, g_unk_717275a818));
    abilities.Add(CStrId("Hanubia Hyper Suit", true), Has(self, g_unk_717275a418));
    abilities.Add(CStrId("Hanubia Hyper Beam", true), Has(self, g_unk_717275a718));

    s32 held = 0;
    for (UnkAbilityNode_l144a5c* node = abilities.first; node; node = node->next) {
        if (node->held <= 0)
            break;
        ++held;
    }
    // None in order: the endgame suit and beam count as the last two steps.
    if (held == 0 && Has(self, g_unk_717275a418))
        held = Has(self, g_unk_717275a718) ? 26 : 25;
    return held;
}
