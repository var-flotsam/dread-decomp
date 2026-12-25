// Unit 1127: adds an actor to a list of weak handles when it is not there yet and its component at +0x1b8
// is a door life component; returns whether it was added.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkTU432.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

// A counted reference to a weak handle, held while it is appended.
struct UnkHandleRef_l705830 {
    WeakHandle* handle;

    explicit UnkHandleRef_l705830(WeakHandle* p) : handle(p) {
        if (handle)
            ++handle->ref_count;
    }
    ~UnkHandleRef_l705830() {
        if (handle && --handle->ref_count == 0)
            handle->vf_0x10();
    }
};

// A slot of the list: a counted reference to a weak handle.
struct UnkHandleSlot_l705830 {
    WeakHandle* handle;

    void Assign(WeakHandle* p) {
        if (p) {
            ++p->ref_count;
            if (WeakHandle* old = handle) {
                if (--old->ref_count == 0)
                    old->vf_0x10();
            }
            handle = p;
        }
    }
};

struct UnkLifeComp_l705830 {
    virtual const base::reflection::CType* vf_0x0();
};

struct UnkDoorActor_l705830 : UnkWeakTarget {
    u8 pad_0x8[0x1b0];
    UnkLifeComp_l705830* life;  // 0x1b8
};
static_assert(__builtin_offsetof(UnkDoorActor_l705830, life) == 0x1b8, "layout");

struct UnkDoorList_l705830 {
    void* owner;
    base::global::CRntVector<WeakHandle*> handles;  // 0x8
};

static inline void Append(base::global::CRntVector<WeakHandle*>& list, const UnkHandleRef_l705830& value) {
    u32 n = list.count;
    u32 new_capacity = list.capacity;
    if (new_capacity <= n && list.step != 0)
        new_capacity = list.GrownCapacity(n);
    // A capacity that doesn't grow past the count (no step) hangs, as in the original.
    if ((s32)n >= (s32)new_capacity)
        for (;;) {
        }
    fn_710031da18(reinterpret_cast<UnkSlotArray<UnkTag_710031da18>*>(&list), new_capacity);
    UnkHandleSlot_l705830* slot = new (&list.data[list.count]) UnkHandleSlot_l705830();
    slot->Assign(value.handle);
    ++list.count;
}

static inline bool Contains(const UnkDoorList_l705830* self, const UnkWeakTarget* target) {
    bool found = false;
    for (WeakHandle* const *it = self->handles.data, *const *end = it + self->handles.count; it != end; ++it) {
        WeakHandle* handle = *it;
        const UnkWeakTarget* listed = handle ? handle->target : nullptr;
        found |= listed == target;
        if (listed == target)
            break;
    }
    return found;
}

bool fn_7100705830(UnkDoorList_l705830* self, UnkDoorActor_l705830* actor) {
    if (!actor || Contains(self, actor))
        return false;
    UnkLifeComp_l705830* life = actor->life;
    if (!life || !fn_710009d50c(life->vf_0x0(), fn_71008cb078()))
        return false;
    UnkHandleRef_l705830 handle(GetWeakHandle(actor));
    Append(self->handles, handle);
    return true;
}
