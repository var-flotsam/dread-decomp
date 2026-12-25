// CFootstepPlatformComponent's unit (tools/tu_map.py unit 1255): cancels the pending step, closing the door
// lock of the object the link at +0x48 names and running the step's script, then clears the pending step of
// the object the link at +0x88 names.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CAutoolAIComponent.h"
#include "game/UnkResolvedLink.h"
#include "game/UnkTU1376.h"
#include "game/UnkTU2668.h"
#include "game/UnkTU2677.h"
#include "game/UnkTU367.h"
#include "game/UnkTimelineCalls.h"
#include "game/UnkTimelineComponent.h"
#include "game/lua_lib.h"
#include "types.h"

struct UnkWeakTarget;
struct UnkDoorLock;
struct UnkEvacPart_b61;
struct UnkTimelineComponent;
struct UnkFootstepPlatform_ovb0138;

struct UnkFootstepPlatform_l7e8374 {
    u8 pad_0x0[0x30];
    void* owner;  // 0x30
    u8 pad_0x38[0x48 - 0x38];
    UnkResolvedLink<void> door;   // 0x48
    UnkResolvedLink<void> other;  // 0x88
    bool pending;                 // 0xc8
    f32 wait;                     // 0xcc
    u8 pad_0xd0[0xe8 - 0xd0];
    base::global::StrIdBase script;  // 0xe8

    void ClearPending() {
        pending = false;
        wait = 0.0f;
    }
};
static_assert(__builtin_offsetof(UnkFootstepPlatform_l7e8374, script) == 0xe8, "layout");

UnkFootstepPlatform_l7e8374* fn_71007e895c(void* object);

// Plays the door's closing on a part's timeline, on every layer.
static inline void MarkTimeline_l7e8374(void* part) {
    auto* timeline = reinterpret_cast<UnkTimelineComponent*>(fn_71003c6c3c(static_cast<UnkEvacPart_b61*>(part)));
    if (timeline) {
        u64 key = StringCrc64("closingdoor", 11);
        base::reflection::UnkReflTypeIdArg mask;
        mask.id = base::global::timeline::AllLayers().bits;
        fn_7100a2cb7c(timeline, &key, &mask.id, false, -1.0f);
    }
}

void fn_71007e8374(UnkFootstepPlatform_ovb0138* platform) {
    auto* self = reinterpret_cast<UnkFootstepPlatform_l7e8374*>(platform);
    if (UnkDoorLock* lock = fn_71002af860(static_cast<UnkWeakTarget*>(self->door.Target()))) {
        self->ClearPending();
        if (fn_71008d4e14(reinterpret_cast<UnkDoorLife_b44a2*>(lock)) && !fn_71008d5e28(lock)) {
            MarkTimeline_l7e8374(self->door.Target());
            MarkTimeline_l7e8374(self->owner);
            fn_71008d498c(reinterpret_cast<UnkDoorLife_b44a2*>(lock), false, false, false);
        }
        if (self->script.data != &g_string_pool->empty) {
            if (fn_71010c0bb0(g_unk_7172a01d18, self->script.Text())) {
                fn_7100fbc4e0(g_unk_7172a01d18, self->owner);
                char result[0x100];
                fn_71010c0d80(g_unk_7172a01d18, 1, result, sizeof(result), nullptr, nullptr);
            }
        }
    }
    if (self->other.Target()) {
        if (UnkFootstepPlatform_l7e8374* other = fn_71007e895c(self->other.Target()))
            other->ClearPending();
    }
}
