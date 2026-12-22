// CFootstepPlatformComponent's unit (tools/tu_map.py unit 1255): cancels the pending step, closing the door
// lock the handle at +0x80 names and running the step's script, then clears the pending step of the object
// the handle at +0xc0 names. Names and layouts are placeholders.
#include "base/CountedRef.h"
#include "base/UnkDestructors.h"
#include "base/global/CStrId.h"
#include "base/global/timeline/TLayers.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CAutoolAIComponent.h"
#include "game/UnkTU1376.h"
#include "game/UnkTU2668.h"
#include "game/UnkTU2677.h"
#include "game/UnkTU367.h"
#include "game/UnkTU437.h"
#include "game/UnkTimelineCalls.h"
#include "game/lua_lib.h"
#include "types.h"

struct UnkWeakTarget;
struct UnkDoorLock;
struct UnkEvacPart_b61;
struct UnkTimelineComponent;

bool fn_71008d4e14(UnkDoorLock* lock);
bool fn_71008d5e28(UnkDoorLock* door);

struct UnkCountedStep_l7e7e2c : base::RefCounted {
    void* object;  // 0x10
};

struct UnkFootstepPlatform_l7e8374 {
    u8 pad_0x0[0x30];
    void* owner;  // 0x30
    u8 pad_0x38[0x50 - 0x38];
    u8 source[0x28];  // 0x50
    u32 state;        // 0x78
    u32 pad_0x7c;
    base::CountedRef handle;  // 0x80
    u8 pad_0x88[0x90 - 0x88];
    u8 other_source[0x28];  // 0x90
    u32 other_state;        // 0xb8
    u32 pad_0xbc;
    base::CountedRef other_handle;  // 0xc0
    bool pending;                   // 0xc8
    f32 wait;                       // 0xcc
    u8 pad_0xd0[0xe8 - 0xd0];
    base::global::StrIdBase script;  // 0xe8
};
static_assert(__builtin_offsetof(UnkFootstepPlatform_l7e8374, script) == 0xe8, "layout");

UnkFootstepPlatform_l7e8374* fn_71007e895c(void* object);

// Resolves the lazily resolved handles once.
static inline void Resolve_l7e8374(UnkFootstepPlatform_l7e8374* self) {
    if (self->state == 1) {
        {
            base::UnkRefPtrMember fresh = fn_7100353be8(self->source);
            fn_710031d208(&self->handle, reinterpret_cast<const base::CountedRef*>(&fresh));
        }
        self->state = 2;
    }
}

static inline void ResolveOther_l7e8374(UnkFootstepPlatform_l7e8374* self) {
    if (self->other_state == 1) {
        {
            base::UnkRefPtrMember fresh = fn_7100353be8(self->other_source);
            fn_710031d208(&self->other_handle, reinterpret_cast<const base::CountedRef*>(&fresh));
        }
        self->other_state = 2;
    }
}

static inline void* Target_l7e8374(UnkFootstepPlatform_l7e8374* self) {
    auto* c = static_cast<UnkCountedStep_l7e7e2c*>(self->handle.ptr);
    return c ? c->object : nullptr;
}

static inline void* OtherTarget_l7e8374(UnkFootstepPlatform_l7e8374* self) {
    auto* c = static_cast<UnkCountedStep_l7e7e2c*>(self->other_handle.ptr);
    return c ? c->object : nullptr;
}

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

void fn_71007e8374(UnkFootstepPlatform_l7e8374* self) {
    Resolve_l7e8374(self);
    UnkDoorLock* lock = fn_71002af860(static_cast<UnkWeakTarget*>(Target_l7e8374(self)));
    if (lock) {
        self->pending = false;
        self->wait = 0.0f;
        if (fn_71008d4e14(lock) && !fn_71008d5e28(lock)) {
            Resolve_l7e8374(self);
            MarkTimeline_l7e8374(Target_l7e8374(self));
            MarkTimeline_l7e8374(self->owner);
            fn_71008d498c(reinterpret_cast<UnkDoorLife_b44a2*>(lock), 0, 0, 0);
        }
        if (self->script.data != &g_string_pool->empty) {
            if (fn_71010c0bb0(g_unk_7172a01d18, self->script.Text())) {
                fn_7100fbc4e0(g_unk_7172a01d18, self->owner);
                char result[0x100];
                fn_71010c0d80(g_unk_7172a01d18, 1, result, sizeof(result), nullptr, nullptr);
            }
        }
    }
    ResolveOther_l7e8374(self);
    if (OtherTarget_l7e8374(self)) {
        if (UnkFootstepPlatform_l7e8374* other = fn_71007e895c(OtherTarget_l7e8374(self))) {
            other->pending = false;
            other->wait = 0.0f;
        }
    }
}
