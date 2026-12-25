// Returns a copy of a static string id of the CAIComponent unit (tools/tu_map.py), taking a
// reference unless it is the pool's empty entry. Same shape as fn_71006c6b34 in
// src/game/CObsydomithonAIComponent/UnkAIStaticStrIdGetters_b45.cpp.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "types.h"

// Returned in x8 (a type with a user-written destructor); the destructor is not used here.
struct UnkStrIdCopy_b46a3 {
    base::global::StringPoolEntry* data;
    ~UnkStrIdCopy_b46a3();
};

__attribute__((visibility("hidden"))) extern base::global::StringPoolEntry* g_unk_7172a06328;

UnkStrIdCopy_b46a3 fn_710111203c(void*) {
    base::global::StringPoolEntry* p = g_unk_7172a06328;
    UnkStrIdCopy_b46a3 r{p};
    if (reinterpret_cast<u64>(p) != reinterpret_cast<u64>(g_string_pool) + 0x10)
        ++p->ref_count;
    return r;
}
