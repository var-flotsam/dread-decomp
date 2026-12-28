// CBossCameraCtrl's unit (tools/tu_map.py, unit 1164): removes a target from the boss camera's list of
// counted weak handles (+0x2a0) and tells the world (game manager +0x2228) whether the list is now empty.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "../../game_s7/UnkIter.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CBossCameraCtrl.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2566.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CStrId;

struct UnkCameraCtrl;

namespace {

// A counted reference to a weak handle: an element of the target list.
struct UnkTargetRef_l750948 {
    WeakHandle* handle;

    UnkTargetRef_l750948(const UnkTargetRef_l750948& other) : handle(nullptr) { AssignRef(&handle, other.handle); }
    ~UnkTargetRef_l750948() {
        if (WeakHandle* h = handle) {
            if (--h->ref_count == 0)
                h->vf_0x10();
        }
    }
    const void* Get() const { return handle ? handle->target : nullptr; }
};

using UnkTargetList_l750948 = base::global::CRntVector<UnkTargetRef_l750948>;
using UnkTargetIter_l750948 = UnkIter<UnkTargetRef_l750948>;

// The boss camera as far as this function reads it.
struct UnkBossCameraView_l750948 {
    u8 pad_0x0[0x2a0];
    UnkTargetList_l750948 targets;  // 0x2a0
};

inline UnkTargetIter_l750948 Begin(UnkTargetList_l750948& list) { return {list.data}; }
inline UnkTargetIter_l750948 End(UnkTargetList_l750948& list) { return {list.data + list.count}; }

// Moves the reference after `index` down into its place.
inline void MoveNextDown(UnkTargetList_l750948& list, u64 index) {
    UnkTargetRef_l750948* at = &list.data[index];
    new (at) UnkTargetRef_l750948(at[1]);
    (&list.data[index])[1].~UnkTargetRef_l750948();
}

inline void EraseAt(UnkTargetList_l750948& list, u32 index) {
    if (index < list.count) {
        list.data[index].~UnkTargetRef_l750948();
        for (u32 i = index; i < list.count - 1; ++i)
            MoveNextDown(list, i);
        list.count = list.count - 1;
    }
}

// Erases the reference at `index`; returns the one that takes its place.
inline UnkTargetIter_l750948 Erase(UnkTargetList_l750948& list, u32 index) {
    EraseAt(list, index);
    return {list.data + index};
}

}  // namespace

void fn_7100750948(UnkCameraCtrl* ctrl, void* arg) {
    UnkTargetList_l750948& targets = reinterpret_cast<UnkBossCameraView_l750948*>(ctrl)->targets;
    for (UnkTargetIter_l750948 it = Begin(targets); it != End(targets); ++it) {
        if ((*it).Get() == arg) {
            it = Erase(targets, it - Begin(targets));
            fn_7100e8f9a0(static_cast<char*>(g_unk_7101d47310->field_0x2228), targets.count == 0, &g_unk_7172710f50);
            return;
        }
    }
}
