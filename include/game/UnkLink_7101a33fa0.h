#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/ErasedValueVector.h"
#include "game/CCentralUnitAIComponent.h"
#include "game/UnkAssignedLinkHandle.h"
#include "game/UnkLinkBase.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

// A link (vtable g_unk_7101a33fa0) whose copy constructor and destructor set the vtable themselves.
// game/UnkCallbackSet_7101a33fa0.h is another view of it.
struct UnkLink_7101a33fa0 : UnkLinkBase {
    UnkAssignedLinkHandle field_0x38;

    UnkLink_7101a33fa0(const UnkLink_7101a33fa0& other) {
        state = 0;
        vtable = &g_unk_7101a33fa0[2];
        field_0x38.handle.ptr = nullptr;
        if (base::RefCounted* p = other.field_0x38.handle.ptr) {
            ++p->ref_count;
            if (base::RefCounted* old = field_0x38.handle.ptr) {
                if (--old->ref_count == 0)
                    old->Delete();
            }
            field_0x38.handle.ptr = p;
        }
        state = other.state;
        fn_710023b29c(&path, &other.path);
    }
    ~UnkLink_7101a33fa0() {
        vtable = &g_unk_7101a33fa0[2];
        if (base::RefCounted* p = field_0x38.handle.ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
    UnkLink_7101a33fa0& operator=(const UnkLink_7101a33fa0& other) {
        field_0x38 = other.field_0x38;
        state = other.state;
        fn_710023b29c(&path, &other.path);
        return *this;
    }
    // False when the link is resolved (state 2) and its weak handle is missing or has no target.
    bool HasTargetIfResolved() const {
        if (state == 2) {
            auto* handle = reinterpret_cast<const WeakHandle*>(field_0x38.handle.ptr);
            if (!handle || !handle->target)
                return false;
        }
        return true;
    }
};
static_assert(sizeof(UnkLink_7101a33fa0) == 0x40, "layout");
