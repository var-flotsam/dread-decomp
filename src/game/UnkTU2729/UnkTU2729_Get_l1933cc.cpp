// From unit 2729: looks up the counted object cached for an entry's key (a chained hash map hashed by the
// two halves of the key's 64-bit id), building and caching it on a miss, and returns a reference to it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/core/CAsset.h"
#include "base/global/CStrId.h"
#include "game/CActorDef.h"
#include "game/UnkTU2729.h"
#include "types.h"

struct UnkKey_71011934b0 {
    u8 pad_0x0[0x30];
    u32 id_lo;
    u32 id_hi;
};

struct UnkCounted_71011934b0 {
    u8 pad_0x0[0x54];
    u32 ref_count;
};

struct UnkNode_71011934b0 {
    UnkKey_71011934b0* key;
    UnkCounted_71011934b0* value;
    UnkNode_71011934b0* next;
};

struct UnkCache_71011934b0 {
    u8 pad_0x0[0xa0];
    u8 map[0x8];  // +0xa0
    u32 count;    // +0xa8
    u32 buckets;  // +0xac
};

struct UnkEntry_71011933cc {
    u8 pad_0x0[0x8];
    UnkKey_71011934b0* key;  // +0x8
};

// A counted reference to a cached object (returned in memory: it has a destructor).
struct UnkRef_71011933cc {
    UnkCounted_71011934b0* ptr;

    UnkRef_71011933cc(UnkCounted_71011934b0* p) {
        ptr = nullptr;
        Set(p);
    }
    UnkRef_71011933cc(const UnkRef_71011933cc& other) {
        if (other.ptr)
            ++other.ptr->ref_count;
        ptr = other.ptr;
    }
    ~UnkRef_71011933cc() {
        if (ptr && --ptr->ref_count == 0)
            fn_710001737c(reinterpret_cast<base::core::CAsset*>(ptr));
    }

    void Set(UnkCounted_71011934b0* p) {
        if (p)
            ++p->ref_count;
        UnkCounted_71011934b0* old = ptr;
        if (old && --old->ref_count == 0)
            fn_710001737c(reinterpret_cast<base::core::CAsset*>(old));
        ptr = p;
    }
};

char** fn_71011955d4(char*, u32);

// The cached object for a key, built and cached on a miss (empty when it cannot be built).
inline UnkRef_71011933cc FindOrCreate(UnkCache_71011934b0* self, UnkKey_71011934b0* const* key) {
    UnkCounted_71011934b0* value = nullptr;
    if (self->count) {
        u32 b = ((*key)->id_lo ^ (*key)->id_hi) % self->buckets;
        if (b < self->count) {
            UnkNode_71011934b0* node =
                *reinterpret_cast<UnkNode_71011934b0**>(fn_71011955d4(reinterpret_cast<char*>(self->map), b));
            for (; node; node = node->next) {
                if (node->key == *key) {
                    value = node->value;
                    break;
                }
            }
        }
    }
    if (!value) {
        value = fn_7100255ce8(base::global::CStrId::Empty(), key, 0);
        if (value)
            fn_7101193cb4(self, value, key);
    }
    return UnkRef_71011933cc(value);
}

UnkRef_71011933cc fn_71011933cc(UnkCache_71011934b0* self, UnkEntry_71011933cc* entry) {
    const UnkRef_71011933cc& ref = FindOrCreate(self, &entry->key);
    return ref;
}
