// Unit 2553 (CGameManager::CTunableGameManager): gives the manager an empty list for each string id
// in the id registry (the function-local static of fn_7100de8f78).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "types.h"

using base::global::CStrId;

struct UnkRefRegistry {
    u32 count;
    u8 data[256 * sizeof(CStrId)];  // capacity unknown
    UnkRefRegistry() : count(0) {}
    ~UnkRefRegistry() asm("fn_7100de4928");
    CStrId* begin() { return reinterpret_cast<CStrId*>(data); }
    CStrId* end() { return begin() + count; }
};

static UnkRefRegistry& GetRegistry_de8f78() {
    static UnkRefRegistry s;
    return s;
}

struct UnkOwnedList;
template <class V>
struct UnkIdMap;
void fn_7100e06048(UnkIdMap<UnkOwnedList>* self, u32 capacity);

// The list each id gets (UnkOwnedList's layout), value-initialised.
struct UnkIdList_de917c {
    void* data = nullptr;
    u32 count = 0;
    u32 capacity = 0;
    u32 step = 10;
    bool field_0x14 = true;
    u32 flags = 0xf;
    base::IAllocator* allocator = GetDefaultAllocator();
};
static_assert(sizeof(UnkIdList_de917c) == 0x28, "UnkIdList_de917c layout");

struct UnkTU2553Manager {
    u8 pad_0x0[0x2450];
    UnkIdList_de917c* values;
    CStrId* keys;
    u32 count;
    u32 capacity;
    u32 step;
};

// CLEANUP(steering): padding: the unwritten statics between the registry guard and the registry
void fn_7100de917c(UnkTU2553Manager* self) {
    for (const CStrId& id : GetRegistry_de8f78()) {
        if (self->count == self->capacity)
            fn_7100e06048(reinterpret_cast<UnkIdMap<UnkOwnedList>*>(&self->values), self->step + self->count);
        new (&self->keys[self->count]) CStrId(id);
        new (&self->values[self->count]) UnkIdList_de917c();
        ++self->count;
    }
}

// Statics of this TU that aren't reconstructed: padding that puts the registry at its original
// offset from its guard in the TU's merged globals.
namespace {
alignas(8) char unk_statics_0[0x120];
alignas(8) char unk_statics_1[0x120];
alignas(8) char unk_statics_2[0x118];
alignas(8) char unk_statics_3[0x118];
alignas(8) char unk_statics_4[0x118];
alignas(8) char unk_statics_5[0x118];
char unk_statics_anchor;
}  // namespace
void refl_UnkStaticsUse_7100de917c(void** out) {
    out[0] = unk_statics_0;
    out[1] = unk_statics_1;
    out[2] = unk_statics_2;
    out[3] = unk_statics_3;
    out[4] = unk_statics_4;
    out[5] = unk_statics_5;
    out[6] = &unk_statics_anchor;
}
