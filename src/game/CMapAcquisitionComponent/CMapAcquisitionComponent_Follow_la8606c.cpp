// CMapAcquisitionComponent's unit: when the owner (+0x30) has a timeline (+0x2e8) it is sent the id
// g_unk_710164b588, then the component's listener (+0x820) follows that timeline and calls fn_7100a8860c.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CPullOffGrapplePointComponent.h"
#include "game/CTimelineComponent.h"
#include "game/UnkActor.h"
#include "game/UnkTimelineComponent.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

extern u64 g_unk_710164b588;  // the timeline id
char* fn_7100a8860c(char* p0, char* p1);

struct UnkMapAcquisitionComponent_la8606c;

// A listener on a timeline: the callback with its context, and the weak handle of what it listens to.
struct UnkMapAcquisitionLink_la8606c {
    void** vtable;
    UnkMapAcquisitionComponent_la8606c* context;  // 0x8
    char* (*callback)(char*, char*);              // 0x10
    UnkRefPtr track;                              // 0x18

    // Stops listening to what the handle points at, and drops the handle.
    void Detach() {
        if (UnkRefObject* handle = track.ptr) {
            if (UnkWeakTarget* target = static_cast<WeakHandle*>(handle)->target)
                fn_7100a2d4d0(target, this);
            ResetRef(&track.ptr);
        }
    }
    // Listens to `timeline` instead.
    void Attach(UnkTimelineComponent* timeline) {
        Detach();
        if (timeline) {
            UnkWeakRef* ref = reinterpret_cast<UnkWeakRef*>(&track);
            fn_710082efe8(timeline, &ref->handle);
            fn_7100a2d4c8(ref->handle ? ref->handle->target : nullptr, this);
        }
    }
};

struct UnkMapAcquisitionComponent_la8606c {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
    u8 pad_0x38[0x7e8];
    UnkMapAcquisitionLink_la8606c link;  // 0x820
};
static_assert(__builtin_offsetof(UnkMapAcquisitionComponent_la8606c, link) == 0x820, "layout");

void fn_7100a8606c(UnkMapAcquisitionComponent_la8606c* self) {
    UnkActor* owner = self->owner;
    if (UnkTimelineComponent* timeline = static_cast<UnkTimelineComponent*>(owner->field_0x2e8)) {
        fn_7100d7c828(owner, &g_unk_710164b588, false);
        self->link.context = self;
        self->link.callback = fn_7100a8860c;
        self->link.Attach(timeline);
    }
}
