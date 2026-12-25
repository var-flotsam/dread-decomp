// CAnimationNavMeshItemComponent's unit (tools/tu_map.py unit 1473): the id of the animation the item
// plays, and the navigation-mesh item's destructor (its layout as
// src/game/CNavMeshItemComponent/CNavMeshItemComponent_Containers_ovb0100.cpp constructs it).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CAnimationComponent.h"
#include "game/CComponent.h"
#include "game/CNavMeshItemComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkComponent.h"
#include "game_s2/UnkOwnedList.h"
#include "types.h"

using base::global::CStrId;
using base::global::StringPoolEntry;

struct UnkNavMeshAnimObject_ov110 {
    u8 pad_0x0[0xa0];
    CStrId animation;  // 0xa0
};

struct UnkNavMeshAnimDefault_ov110 {
    u8 pad_0x0[0x68];
    CStrId animation;  // 0x68
};

struct UnkNavMeshAnimOwner_ov110;

UnkNavMeshAnimObject_ov110* fn_71009b7f1c(UnkNavMeshAnimOwner_ov110* owner);

struct UnkAnimationNavMeshItem_ov110 {
    u8 pad_0x0[0x30];
    UnkNavMeshAnimOwner_ov110* owner;  // 0x30
    u8 pad_0x38[0x188];
    UnkNavMeshAnimDefault_ov110* fallback;  // 0x1c0
};

// The id the animation lookup returns: starts as the pool's empty entry (making the pool if there is
// none yet) and is released like a CStrId.
struct UnkAnimId_ov110 {
    StringPoolEntry* data;

    UnkAnimId_ov110() {
        data = nullptr;
        if (!g_string_pool)
            base::global::EnsureStringPool();
        data = &g_string_pool->empty;
    }
    ~UnkAnimId_ov110() {
        if (base::global::StringPool* pool = g_string_pool) {
            if (data && data != &pool->empty) {
                if (--data->ref_count == 0) {
                    StringPool_Release(pool, data);
                    pool = g_string_pool;
                }
            }
            data = &pool->empty;
        }
    }
    // Takes a reference to `id`, releasing the one held (CStrId::ReleaseAndTake on a copy).
    void Assign(const CStrId& id) {
        CStrId copy(id);
        reinterpret_cast<CStrId*>(this)->ReleaseAndTake(copy);
    }
};

// The animation the owner's object names (fn_71009b7f1c, its id at +0xa0), else the fallback's
// (+0x1c0, its id at +0x68), else the empty id.
UnkAnimId_ov110 CAnimationNavMeshItemComponent_GetAnimationId(UnkAnimationNavMeshItem_ov110* self) {
    UnkAnimId_ov110 result;
    if (UnkNavMeshAnimObject_ov110* object = fn_71009b7f1c(self->owner))
        result.Assign(object->animation);
    else if (UnkNavMeshAnimDefault_ov110* fallback = self->fallback)
        result.Assign(fallback->animation);
    return result;
}

// An element of the array at +0x188 (0x40 bytes, destroyed through its vtable).
struct UnkNavMeshEntry_ov110 {
    void** vtable;
    u8 pad_0x8[0x38];
    void Destroy() { reinterpret_cast<void (*)(UnkNavMeshEntry_ov110*)>(vtable[0])(this); }
};

struct UnkNavMeshFields_ov110;
void fn_71009b81f0(UnkNavMeshFields_ov110* self);

struct UnkNavMeshItemDtor_ov110 {
    void** vtable;
    u8 pad_0x8[0x38];
    void** vtable_0x40;
    u8 fields[0x100];                                     // 0x48, destroyed by fn_71009b81f0
    union {
        UnkOwnedList sources;  // 0x148
    };
    u8 pad_0x170[0x18];
    base::global::CRntVector<UnkNavMeshEntry_ov110> entries;       // 0x188
};
static_assert(__builtin_offsetof(UnkNavMeshItemDtor_ov110, entries) == 0x188, "layout");

// Destroys the entries (+0x188) and the owned sources (+0x148), then the other fields (fn_71009b81f0)
// and the base component.
void fn_71009b8014(UnkNavMeshItemDtor_ov110* self) {
    self->vtable = g_unk_7101a887d0 + 2;
    self->vtable_0x40 = g_unk_7101a887d0 + 0x33;
    if (self->entries.data) {
        for (u64 i = 0; i < self->entries.count; ++i)
            self->entries.data[i].Destroy();
        self->entries.count = 0;
        self->entries.allocator->Free(self->entries.data);
        self->entries.capacity = 0;
    }
    self->sources.~UnkOwnedList();
    fn_71009b81f0(reinterpret_cast<UnkNavMeshFields_ov110*>(self->fields));
    fn_71010c4194(reinterpret_cast<UnkBaseComponent*>(self));
}

// CAnimationNavMeshItemComponent's unit (tools/tu_map.py unit 1473): the update. After the base step, while
// the owner's animation component plays the item's animation (fn_71009b7c9c), refreshes the navigation-mesh
// item (fn_71009bffdc) whenever the animation's state flips, keeping that state at +0x1c8. Names and
// layouts are placeholders.
struct UnkAnimationNavMeshOwner_l9b7ba8 {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;  // 0x220
};

struct UnkAnimationNavMeshItem_l9b7ba8 {
    u8 pad_0x0[0x30];
    UnkAnimationNavMeshOwner_l9b7ba8* owner;  // 0x30
    u8 pad_0x38[0x1c8 - 0x38];
    bool done;  // 0x1c8: whether the animation had reached the state that refreshed the item last
};

void fn_71009b7ba8(UnkAnimationNavMeshItem_l9b7ba8* self) {
    fn_71010c424c(reinterpret_cast<UnkParent*>(self));
    UnkAnimationComponent* animation = self->owner->animation;
    if (!animation)
        return;
    bool playing;
    {
        UnkAnimId_ov110 id = CAnimationNavMeshItemComponent_GetAnimationId(reinterpret_cast<UnkAnimationNavMeshItem_ov110*>(self));
        playing = fn_710117ae38(animation, id.data->Key(), false);
    }
    if (!playing)
        return;
    if (fn_71011782ec(animation, 0xf4061ff25a2163d6ull)) {
        if (self->done) {
            fn_71009bffdc(reinterpret_cast<UnkOwner*>(self), false);
            self->done = false;
        }
    } else {
        fn_71009bffdc(reinterpret_cast<UnkOwner*>(self), false);
        self->done = true;
    }
}
