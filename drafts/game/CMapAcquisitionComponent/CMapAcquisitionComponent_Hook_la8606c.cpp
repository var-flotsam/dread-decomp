// CMapAcquisitionComponent's unit: when the owner (+0x30) has a timeline (+0x2e8) it is sent the id
// g_unk_710164b588, then the component's listener (+0x820) is moved onto the timeline to call
// fn_7100a8860c. Names and layouts are placeholders.
#include "game/CPullOffGrapplePointComponent.h"
#include "game/CTimelineComponent.h"
#include "game/UnkActor.h"
#include "game/UnkTimelineComponent.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

extern u64 g_unk_710164b588;  // the timeline id
char* fn_7100a8860c(char* p0, char* p1);

struct UnkMapAcquisitionComponent_la8606c;

struct UnkMapAcquisitionListener_la8606c {
    void** vtable;
    UnkMapAcquisitionComponent_la8606c* context;  // 0x8
    char* (*callback)(char*, char*);              // 0x10
    WeakHandle* link;                             // 0x18
};

struct UnkMapAcquisitionComponent_la8606c {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
    u8 pad_0x38[0x7e8];
    UnkMapAcquisitionListener_la8606c listener;  // 0x820
};

// Unregisters `listener` from what `slot` refers to and drops the reference.
static inline void Disconnect_la8606c(WeakHandle** slot, UnkMapAcquisitionListener_la8606c* listener) {
    if (WeakHandle* handle = *slot) {
        if (UnkWeakTarget* target = handle->target)
            fn_7100a2d4d0(target, listener);
        ResetRef(slot);
    }
}

// Makes the component's listener follow `timeline` and registers it there.
static inline void Connect_la8606c(UnkMapAcquisitionComponent_la8606c* self, UnkTimelineComponent* timeline,
                                   UnkMapAcquisitionListener_la8606c* listener) {
    fn_710082efe8(timeline, &self->listener.link);
    fn_7100a2d4c8(self->listener.link ? self->listener.link->target : nullptr, listener);
}

void fn_7100a8606c(UnkMapAcquisitionComponent_la8606c* self) {
    if (UnkTimelineComponent* timeline = static_cast<UnkTimelineComponent*>(self->owner->field_0x2e8)) {
        fn_7100d7c828(self->owner, &g_unk_710164b588, false);
        UnkMapAcquisitionListener_la8606c* listener = &self->listener;
        listener->context = self;
        listener->callback = fn_7100a8860c;
        Disconnect_la8606c(&self->listener.link, listener);
        Connect_la8606c(self, timeline, listener);
    }
}
