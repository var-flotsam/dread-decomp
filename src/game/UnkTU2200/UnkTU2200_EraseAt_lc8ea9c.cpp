// Unit 2200 (CCutSceneDef neighbourhood): erases the 0xa0-byte entry an index iterator names from a
// vector: destroys it, moves each later entry down one and destroys the moved-from one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkDestructors.h"
#include "base/UnkKeyedStrIds.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/UnkTU2200.h"
#include "types.h"

using UnkPathIdMember_lc8ea9c = base::UnkStrIdMemberOf<g_file_path_pool>;

struct UnkCutSceneTable_lc8ea9c {
    void* field_0x0;
    void* field_0x8;
    u32 count;
    u32 field_0x14;
    u32 field_0x18;
    u32 field_0x1c;
    base::IAllocator* allocator;

    UnkCutSceneTable_lc8ea9c(UnkCutSceneTable_lc8ea9c&& other)
        : field_0x0(other.field_0x0), field_0x8(other.field_0x8), count(other.count),
          field_0x14(other.field_0x14), field_0x18(other.field_0x18), field_0x1c(other.field_0x1c),
          allocator(other.allocator) {
        other.count = 0;
        other.field_0x0 = nullptr;
        other.field_0x8 = nullptr;
    }
};

struct UnkCutSceneEntry_lc8ea9c {
    base::UnkStrIdMember field_0x0;
    UnkPathIdMember_lc8ea9c field_0x8;
    base::UnkStrIdMember field_0x10;
    base::UnkStrIdMember field_0x18;
    u16 field_0x20;
    u32 field_0x24;
    UnkKeyedStrIds field_0x28;
    u64 field_0x50;
    base::UnkStrIdMember field_0x58;
    base::UnkStrIdMember field_0x60;
    u32 field_0x68;
    UnkCutSceneTable_lc8ea9c field_0x70;
    UnkPathIdMember_lc8ea9c field_0x98;

    UnkCutSceneEntry_lc8ea9c(UnkCutSceneEntry_lc8ea9c&& other)
        : field_0x0(static_cast<base::UnkStrIdMember&&>(other.field_0x0)),
          field_0x8(static_cast<UnkPathIdMember_lc8ea9c&&>(other.field_0x8)),
          field_0x10(static_cast<base::UnkStrIdMember&&>(other.field_0x10)),
          field_0x18(static_cast<base::UnkStrIdMember&&>(other.field_0x18)), field_0x20(other.field_0x20),
          field_0x24(other.field_0x24), field_0x28(static_cast<UnkKeyedStrIds&&>(other.field_0x28)),
          field_0x50(other.field_0x50), field_0x58(static_cast<base::UnkStrIdMember&&>(other.field_0x58)),
          field_0x60(static_cast<base::UnkStrIdMember&&>(other.field_0x60)), field_0x68(other.field_0x68),
          field_0x70(static_cast<UnkCutSceneTable_lc8ea9c&&>(other.field_0x70)),
          field_0x98(static_cast<UnkPathIdMember_lc8ea9c&&>(other.field_0x98)) {}
};
static_assert(sizeof(UnkCutSceneEntry_lc8ea9c) == 0xa0, "layout");

static inline void EraseAt_lc8ea9c(base::global::CRntVector<UnkCutSceneEntry_lc8ea9c>* self, u32 index) {
    if (index >= self->count)
        return;
    fn_7100c886c0(&self->data[index]);
    for (u64 i = index; i < self->count - 1; ++i) {
        UnkCutSceneEntry_lc8ea9c* src = &self->data[i] + 1;
        new (src - 1) UnkCutSceneEntry_lc8ea9c(static_cast<UnkCutSceneEntry_lc8ea9c&&>(*src));
        fn_7100c886c0(&self->data[i] + 1);
    }
    self->count = self->count - 1;
}

// The array as reflection passes it, of no known type.
struct UnkCutSceneArray_lc8ea9c;

void fn_7100c8ea9c(UnkCutSceneArray_lc8ea9c* array, const u32* it) {
    auto* self = reinterpret_cast<base::global::CRntVector<UnkCutSceneEntry_lc8ea9c>*>(array);
    UnkCutSceneEntry_lc8ea9c* base = reinterpret_cast<UnkCutSceneEntry_lc8ea9c*>(array);
    u64 offset = (u64)*it * sizeof(UnkCutSceneEntry_lc8ea9c);
    auto* p = reinterpret_cast<UnkCutSceneEntry_lc8ea9c*>(reinterpret_cast<char*>(base) + offset);
    EraseAt_lc8ea9c(self, (u32)(p - base));
}
