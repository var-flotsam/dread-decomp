// CPlayerInfo's unit (tools/tu_map.py unit 2592): removes the flag entry whose weak handle refers to
// `source` from the inline list at +0x90; later entries move down one place.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <string.h>

#include "base/UnkCountedArray.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

namespace {

// The weak handle of `target`, created on first use.
static inline WeakHandle* Handle_lf0d88c(UnkWeakTarget* target) {
    WeakHandle** slot = target->vf_0x28();
    if (!slot)
        return nullptr;
    WeakHandle* handle = *slot;
    if (!handle) {
        handle = static_cast<WeakHandle*>(AllocateObject(0x18, 0x3e));
        handle->ref_count = 0;
        *reinterpret_cast<void***>(handle) = &g_unk_7101a209e0[2];
        handle->target = target;
        AssignRef(slot, handle);
    }
    return handle;
}

static inline void Copy_lf0d88c(WeakHandle** slot, WeakHandle* other) {
    UnkWeakTarget* target = other ? other->target : nullptr;
    WeakHandle* handle = target ? Handle_lf0d88c(target) : nullptr;
    AssignRef(slot, handle);
}

#pragma pack(push, 4)
struct UnkFlagItem_lf0d88c {
    WeakHandle* handle;
    u32 value;
    bool flag;
    bool field_0xd;

    UnkWeakTarget* Target() const { return handle ? handle->target : nullptr; }

    UnkFlagItem_lf0d88c& operator=(const UnkFlagItem_lf0d88c& other) {
        Copy_lf0d88c(&handle, other.handle);
        value = other.value;
        flag = other.flag;
        field_0xd = other.field_0xd;
        return *this;
    }

    UnkFlagItem_lf0d88c() = default;
    ~UnkFlagItem_lf0d88c() {
        if (WeakHandle* h = handle) {
            if (--h->ref_count == 0)
                h->vf_0x10();
        }
    }
};
#pragma pack(pop)

}  // namespace

using UnkFlagList_lf0d88c = base::UnkCountedArray<UnkFlagItem_lf0d88c, 4>;

struct UnkPlayerInfoFlags_lf0d88c {
    u8 pad_0x0[0x90];
    UnkFlagList_lf0d88c flags;  // 0x90
};

struct UnkPlayerInfo_ovb0071;

static inline UnkFlagItem_lf0d88c* Find(UnkFlagList_lf0d88c& list, void* source) {
    UnkFlagItem_lf0d88c* it = list.begin();
    for (UnkFlagItem_lf0d88c* end = list.end(); it != end; ++it) {
        if (it->Target() == source)
            break;
    }
    return it;
}

static inline void MoveDown(UnkFlagList_lf0d88c& list, UnkFlagItem_lf0d88c* it) {
    for (UnkFlagItem_lf0d88c* next = it + 1; next != list.end(); ++next)
        next[-1] = *next;
}

static inline void Resize(UnkFlagList_lf0d88c& list, u32 count) {
    if (count < list.count) {
        for (u64 i = count; i < list.count; ++i)
            list.begin()[i].~UnkFlagItem_lf0d88c();
    } else if (count > list.count) {
        for (u64 i = list.count; i < count; ++i)
            new (&list.begin()[i]) UnkFlagItem_lf0d88c();
    }
    list.count = count;
}

void fn_7100f0d88c(UnkPlayerInfo_ovb0071* self, void* source) {
    UnkFlagList_lf0d88c& flags = reinterpret_cast<UnkPlayerInfoFlags_lf0d88c*>(self)->flags;
    UnkFlagItem_lf0d88c* it = Find(flags, source);
    MoveDown(flags, it);
    Resize(flags, flags.count - 1);
}
