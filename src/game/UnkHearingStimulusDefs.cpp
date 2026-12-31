// The hearing stimulus definitions (tools/tu_map.py unit 2579): a table of CHearingStimulusDef keyed
// by stimulus name, on top of a base class (fn_7100f02c84) that holds two arrays and the table.
// fn_7100f02740 is the constructor: it adds the definitions of Samus's footsteps and of the Morph
// Ball's movement. The definition's fields come from reflection (CStimulusDef: sId, fMaxRange,
// fMaxTTL); the table's layout is base::UnkStrIdHashMap's (base/UnkCloneHelpers.h).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "types.h"

using base::global::CStrId;

extern char g_unk_7101caa248[];  // the table's vtable
extern char g_unk_7101caa2a8[];  // CHearingStimulusDef's vtable

// A definition's name: a string id that is copied from a CStrId and moved between definitions
// (the moved-from one is left with the empty id).
struct UnkStimulusId : base::global::StrIdBase {
    explicit UnkStimulusId(const CStrId& other) : StrIdBase(other) {
        if (&g_string_pool->empty != data)
            ++data->ref_count;
    }
    UnkStimulusId(UnkStimulusId&& other) : StrIdBase(other) { other.data = &g_string_pool->empty; }
    ~UnkStimulusId() {
        if (base::global::StringPool* pool = g_string_pool) {
            if (data && data != &pool->empty) {
                --data->ref_count;
                if (data->ref_count == 0) {
                    StringPool_Release(pool, data);
                    pool = g_string_pool;
                }
            }
            data = &pool->empty;
        }
    }
};

// A hearing stimulus: its name, how far it carries and how long it lasts.
struct CHearingStimulusDef {
    const char* vtable;
    UnkStimulusId sId;
    f32 fMaxRange;
    f32 fMaxTTL;

    explicit CHearingStimulusDef(const CStrId& id)
        : vtable(g_unk_7101caa2a8 + 0x10), sId(id), fMaxRange(0.0f), fMaxTTL(-1.0f) {}
};

// A node of the table: in its bucket's chain and in the list of all nodes in insertion order.
struct UnkHearingStimulusNode {
    CStrId key;
    CHearingStimulusDef def;
    UnkHearingStimulusNode* next;
    UnkHearingStimulusNode* prev;
    UnkHearingStimulusNode* chain;

    UnkHearingStimulusNode(const CStrId& key, CHearingStimulusDef&& def)
        : key(key), def(static_cast<CHearingStimulusDef&&>(def)), next(nullptr), prev(nullptr), chain(nullptr) {}

    // From the table's allocator; null when it has no memory.
    static void* operator new(size_t size, base::IAllocator* allocator, u32 flags) noexcept {
        return allocator->Allocate(size, 8, flags);
    }
};
static_assert(sizeof(UnkHearingStimulusNode) == 0x38, "UnkHearingStimulusNode layout");

struct UnkHearingStimulusMap {
    base::IAllocator* allocator;
    u32 flags;
    u32 count;
    base::global::CRntVector<UnkHearingStimulusNode*> buckets;
    UnkHearingStimulusNode* tail;
    UnkHearingStimulusNode* head;

    // The bucket a key hashes to; null while there are none.
    UnkHearingStimulusNode** Bucket(const CStrId& key) {
        if (!buckets.count)
            return nullptr;
        u32 index = key.data->Hash() % buckets.capacity;
        return buckets.data + index;
    }

    // Adds `def` under `key`, at the head of its bucket's chain and the tail of the list.
    CHearingStimulusDef* Add(const CStrId& key, CHearingStimulusDef&& def) {
        UnkHearingStimulusNode** slot = Bucket(key);
        UnkHearingStimulusNode* chain_head = *slot;
        auto* n = new (allocator, flags)
            UnkHearingStimulusNode(key, static_cast<CHearingStimulusDef&&>(def));
        n->chain = chain_head;
        *slot = n;
        if (!head) {
            head = n;
        } else if (tail) {
            n->prev = tail;
            tail->next = n;
        }
        tail = n;
        ++count;
        if (!n)
            return nullptr;
        return &n->def;
    }
};

struct UnkHearingStimulusDefs {
    const char* vtable;
    u8 unk_0x8[0x50];
    UnkHearingStimulusMap defs;
};
static_assert(__builtin_offsetof(UnkHearingStimulusDefs, defs) == 0x58, "UnkHearingStimulusDefs layout");

void fn_7100f02c84(UnkHearingStimulusDefs* self);  // the base class's constructor

// The constructor.
void fn_7100f02740(UnkHearingStimulusDefs* self) {
    fn_7100f02c84(self);
    self->vtable = g_unk_7101caa248 + 0x10;
    {
        static CStrId s_id("SamusLeftFoot", true);
        CHearingStimulusDef* def = self->defs.Add(s_id, CHearingStimulusDef(s_id));
        def->fMaxRange = 650.0f;
        def->fMaxTTL = 0.35f;
    }
    {
        static CStrId s_id("SamusRightFoot", true);
        CHearingStimulusDef* def = self->defs.Add(s_id, CHearingStimulusDef(s_id));
        def->fMaxRange = 650.0f;
        def->fMaxTTL = 0.35f;
    }
    {
        static CStrId s_id("MorphBallMovement", true);
        CHearingStimulusDef* def = self->defs.Add(s_id, CHearingStimulusDef(s_id));
        def->fMaxRange = 650.0f;
        def->fMaxTTL = 0.5f;
    }
}
