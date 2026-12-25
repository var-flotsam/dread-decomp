// Unit 2510: erases one collider's handle from the collision world's list, then takes the collider out of the
// indexed list (or has it rebuilt later) or out of the sub-trees on its layers.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "game/UnkTU2178.h"
#include "game/UnkTU2510.h"
#include "game/logic/collision/UnkBvhTree.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

// As fn_7100d5abfc (src/game/UnkTU2510/fn_7100d5abfc.cpp) declares this function; cast to this file's views.
struct UnkSet;
struct UnkTrackedEntry;

struct UnkItem_ld5a9e4 : UnkWeakTarget {
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual u32 GetLayers();  // vf_0x58

    u8 pad_0x8[0x20];
    bool indexed;  // 0x28: in the world's indexed list, not in the sub-trees
    u8 pad_0x29[0x7];
    void* world;  // 0x30
    s32 index;    // 0x38: its place in the indexed list, or -1
    u8 pad_0x3c[0x164 - 0x3c];
    u32 field_0x164;
};
static_assert(__builtin_offsetof(UnkItem_ld5a9e4, field_0x164) == 0x164, "UnkItem_ld5a9e4 layout");

namespace {

// A counted reference to a weak handle: an element of the world's lists.
struct UnkHandleRef_ld5a9e4 {
    WeakHandle* handle;

    UnkHandleRef_ld5a9e4(const UnkHandleRef_ld5a9e4& other) : handle(nullptr) { AssignRef(&handle, other.handle); }
    ~UnkHandleRef_ld5a9e4() {
        if (WeakHandle* h = handle) {
            if (--h->ref_count == 0)
                h->vf_0x10();
        }
    }
    UnkWeakTarget* Get() const { return handle ? handle->target : nullptr; }
    // Dropped as any counted object is, not as a handle.
    void Reset() { ResetRef(reinterpret_cast<UnkRefObject**>(&handle)); }
};

using UnkHandleRefs_ld5a9e4 = base::global::CRntVector<UnkHandleRef_ld5a9e4>;

struct UnkWorld_ld5a9e4 {
    void* vtable;
    UnkHandleRefs_ld5a9e4 handles;  // 0x8
    u8 pad_0x30[0x28];
    bool deferRebuild;  // 0x58
    u8 pad_0x59[0x2f];
    bool dirty;                                     // 0x88
    UnkHandleRefs_ld5a9e4 indexed;  // 0x90
    u32 subTreeCount;                               // 0xb8
    u8 subTrees[4 * sizeof(UnkSubTree)];            // 0xbc

    UnkSubTree* SubBegin() { return reinterpret_cast<UnkSubTree*>(subTrees); }
    UnkSubTree* SubEnd() { return SubBegin() + subTreeCount; }
};
static_assert(__builtin_offsetof(UnkWorld_ld5a9e4, deferRebuild) == 0x58, "UnkWorld_ld5a9e4 layout");
static_assert(__builtin_offsetof(UnkWorld_ld5a9e4, subTrees) == 0xbc, "UnkWorld_ld5a9e4 layout");

// Moves the reference after `index` down into its place.
inline void MoveNextDown(UnkHandleRefs_ld5a9e4& list, u64 index) {
    UnkHandleRef_ld5a9e4* at = &list.data[index];
    new (at) UnkHandleRef_ld5a9e4(at[1]);
    (&list.data[index])[1].~UnkHandleRef_ld5a9e4();
}

// Removes the reference at `index`, moving the later ones down.
inline void EraseAt(UnkHandleRefs_ld5a9e4& list, u32 index) {
    if (__builtin_expect(index < list.count, 1)) {
        list.data[index].~UnkHandleRef_ld5a9e4();
        for (u32 i = index; i < list.count - 1; ++i)
            MoveNextDown(list, i);
        list.count = list.count - 1;
    }
}

}  // namespace

// CLEANUP(steering): __builtin_expect: in EraseAt, keeps the removal on the fall-through path
void fn_7100d5a9e4(UnkSet* set, UnkTrackedEntry** entry) {
    UnkWorld_ld5a9e4* self = reinterpret_cast<UnkWorld_ld5a9e4*>(set);
    UnkHandleRef_ld5a9e4* it = reinterpret_cast<UnkHandleRef_ld5a9e4*>(entry);
    UnkItem_ld5a9e4* item = static_cast<UnkItem_ld5a9e4*>(it->Get());

    EraseAt(self->handles, static_cast<u32>(it - self->handles.data));

    if (item->indexed) {
        self->dirty = true;
        if (self->deferRebuild) {
            fn_7100d59dd8(reinterpret_cast<UnkScenarioSub*>(self));
        } else {
            u32 index = item->index;
            if (index < self->indexed.count) {
                UnkHandleRef_ld5a9e4& ref = self->indexed.data[index];
                if (ref.Get() == item)
                    ref.Reset();
            }
        }
    } else if (item->field_0x164 == 0) {
        UnkSubTree* end = self->SubEnd();
        for (UnkSubTree* tree = self->SubBegin(); tree != end; ++tree) {
            u32 layers = item->GetLayers();
            if (tree->field_0x8 & layers)
                fn_7100c787ec(tree, item);
        }
    }
    item->world = nullptr;
    item->index = -1;
}
