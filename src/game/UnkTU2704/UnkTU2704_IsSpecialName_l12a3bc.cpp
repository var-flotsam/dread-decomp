// CSpawnPointComponent's unit (tools/tu_map.py unit 2704): tests whether the id of the class to spawn
// (+0x48) is on the id list or contains one of four fixed texts.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "game/UnkTU2704.h"
#include "types.h"

struct UnkNameData_l12a3bc {
    u8 pad_0x0[0x10];
    base::global::CRntString name;  // 0x10
    u8 pad_0x40[4];
    s32 use_count;  // 0x44
};

struct __attribute__((packed)) UnkNameList {
    u32 count;
    UnkNameData_l12a3bc* ids[4];  // 0x4
};

struct UnkNamed_l12a3bc {
    u8 pad_0x0[0x48];
    UnkNameData_l12a3bc* id;  // 0x48
};

static_assert(__builtin_offsetof(UnkNameData_l12a3bc, use_count) == 0x44, "UnkNameData_l12a3bc layout");
static_assert(__builtin_offsetof(UnkNamed_l12a3bc, id) == 0x48, "UnkNamed_l12a3bc layout");

// Whether the name of the class to spawn contains `str`.
static inline bool NameContains(UnkNamed_l12a3bc* self, const char* str) {
    ++self->id->use_count;
    return self->id != reinterpret_cast<UnkNameData_l12a3bc*>(&g_string_pool->empty) && CRntString_Contains(&self->id->name, str);
}

// Whether `id` is one of the list's ids.
static inline bool Has(const UnkNameList& list, UnkNameData_l12a3bc* const& id) {
    bool found = false;
    for (u32 i = 0; i < list.count; ++i)
        found |= id == list.ids[i];
    return found;
}

bool fn_710112a3bc(void* holder) {
    UnkNamed_l12a3bc* self = static_cast<UnkNamed_l12a3bc*>(holder);
    if (!Has(reinterpret_cast<const UnkNameList&>(g_unk_7172a0768c), self->id) && !NameContains(self, "centralunit") &&
        !NameContains(self, "emmy") && !NameContains(self, "xparasite") && !NameContains(self, "big_x"))
        return false;
    return true;
}
