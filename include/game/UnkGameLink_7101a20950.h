#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/CountedRef.h"
#include "base/RefCounted.h"
#include "game/UnkLinkBase_7101a20998.h"
#include "game/UnkTU341.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

class CActor;

// The weak handle a resolved link holds: its actor at +0x10.
struct UnkGameLinkActorPointer_7101a20950 : base::RefCounted {
    CActor* actor;  // 0x10
};

struct UnkGameLinkRef_7101a20950 : base::CountedRef {
    ~UnkGameLinkRef_7101a20950() {
        if (base::RefCounted* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
};

// A link to an actor: the key the lookup reads, a state that goes from 1 to 2 when the link is resolved (0 as its
// base builds it), and the handle of the target.
struct UnkGameLink_7101a20950 : UnkLinkBase_7101a20998 {  // vtable g_unk_7101a20950
    UnkGameLinkRef_7101a20950 handle;  // 0x38

    UnkGameLink_7101a20950(const UnkGameLink_7101a20950& other) {
        vtable = &g_unk_7101a20950[2];
        handle.ptr = nullptr;
        handle.Set(other.handle.ptr);
        state = other.state;
        fn_710023b29c(&key, &other.key);
    }
    ~UnkGameLink_7101a20950() { vtable = &g_unk_7101a20950[2]; }

    // Resolves the link when its state is 1 and returns its target, or null.
    CActor* Target() {
        if (state == 1) {
            {
                UnkRefPtr ref = fn_710023b580(&key);
                fn_7100234f78(&handle, reinterpret_cast<const base::CountedRef*>(&ref));
            }
            state = 2;
        }
        UnkGameLinkActorPointer_7101a20950* pointer = static_cast<UnkGameLinkActorPointer_7101a20950*>(handle.ptr);
        return pointer ? pointer->actor : nullptr;
    }
};
static_assert(sizeof(UnkGameLink_7101a20950) == 0x40, "layout");
