#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/global/StringPool.h"
#include "types.h"

// The empty id is the string pool's empty entry (0x10 past the pool) and is never counted.
static inline bool IsCounted(base::global::StringPoolEntry* p) {
    return p != &g_string_pool->empty;
}

struct UnkRefRegistry {
    u32 count;
    u8 data[256 * sizeof(base::global::CStrId)];  // capacity unknown
    UnkRefRegistry() : count(0) {}
    ~UnkRefRegistry();  // fn_7100de4928
    base::global::CStrId* begin() { return reinterpret_cast<base::global::CStrId*>(data); }
    base::global::CStrId* end() { return begin() + count; }
    void Add(const base::global::CStrId& r) {
        base::global::StringPoolEntry* p = r.data;
        if (IsCounted(p))
            ++p->ref_count;
        begin()[count].data = p;
        ++count;
    }
};

// The registry in the unit's block, and its guard.
struct UnkRegistryStatics_7100de8f78 {
    u64 guard;
    u8 pad_0x8[0x6a8 - 0x8];
    UnkRefRegistry registry;  // 0x6a8
};
extern UnkRegistryStatics_7100de8f78 g_unk_71727bee30 __attribute__((visibility("hidden")));
