// Copies for a map with 0x18-byte values (destroyed by fn_71000a1c60), naming their own callees and data (the comments
// are adapted from the original's): of fn_7100f9c184 (src/game_7100ece7fc/fn_7100f79248.cpp): fn_71000d6844; and of
// fn_7100f8760c (src/game_7100ece7fc/fn_7100f79844.cpp): fn_71000d6f6c, with fn_71000d7024 the same from no node. Clear
// of a hash map keyed by string ids: destroys every node on the map's node list (the value at +8 with its own
// destructor, then the key), frees it through the allocator, then empties the buckets and resets the count and the
// list. Begin of the same maps: a temporary iterator starts at the map's first node and is advanced (fn_71000c2f58),
// the result starts at the node it reached and is advanced in turn, and the temporary's cached entry (kind 1: a key and
// a value) is destroyed.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntDictionary.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkMapHead.h"
#include "types.h"

using base::global::StringPoolEntry;
using base::global::StringPool;

// A string id whose release decrements and tests the count in two steps.
struct UnkMapKey_0d6844 {
    StringPoolEntry* data;

    ~UnkMapKey_0d6844() {
        if (StringPool* pool = g_string_pool) {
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

// A value destroyed by Destroy.
template <class Value, void (*Destroy)(Value*)>
struct UnkMapValue {
    Value value;

    ~UnkMapValue() { Destroy(&value); }
};

template <class Value, void (*Destroy)(Value*)>
using UnkIdMap = base::global::CRntDictionary<base::global::CStrId, UnkMapValue<Value, Destroy>>;

using base::reflection::UnkReflValue;

void fn_71000d6844(UnkIdMap<UnkReflValue, fn_71000a1c60>* self) { self->Clear(); }

template <class Value, void (*Destroy)(Value*)>
struct UnkMapIter {
    void* node;
    union {
        struct {
            UnkMapKey_0d6844 key;
            Value value;  // destroyed by Destroy
        } entry;  // kind 1
    };
    u32 kind;

    void Advance();  // fn_71000c2f58

    inline ~UnkMapIter() {
        switch (kind) {
        case 1:
            Destroy(&entry.value);
            entry.key.~UnkMapKey_0d6844();
            kind = 0;
            break;
        case 2:
            kind = 0;
            break;
        }
    }
};

template <class Value, void (*Destroy)(Value*)>
inline void Start(void* node, UnkMapIter<Value, Destroy>* out) {
    UnkMapIter<Value, Destroy> it;
    it.node = node;
    it.kind = 0;
    it.Advance();
    out->node = it.node;
    out->Advance();
}

void fn_71000d6f6c(const UnkMapHead* map, UnkMapIter<UnkReflValue, fn_71000a1c60>* out) {
    Start(map->head, out);
}

void fn_71000d7024(const UnkMapHead* map, UnkMapIter<UnkReflValue, fn_71000a1c60>* out) {
    Start<UnkReflValue, fn_71000a1c60>(nullptr, out);
}
