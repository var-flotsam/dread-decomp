// CHyperBeamBlockLifeComponent's unit (tools/tu_map.py unit 1378): fn_71008df930 starts the block's
// destruction. When the owner (+0x30) has a timeline (+0x2e8) it is sent the id g_unk_710164b158
// with the mask of all timeline layers (base/global/timeline/TLayers.h), and the component's listener
// (+0x3a0) is moved onto the timeline (fn_7100a2d4d0 detaches it, fn_710082efe8 hands out the timeline's
// link, fn_7100a2d4c8 attaches it) to call fn_71008dfe04. Then the owner's action switcher
// (fn_71002b3b84) gets the hash 0xa6a4b8f65b760be7. Returns 0.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/timeline/TLayers.h"
#include "game/CNavMeshItemComponent.h"
#include "game/CPullOffGrapplePointComponent.h"
#include "game/CTimelineComponent.h"
#include "game/UnkTU372.h"
#include "game/UnkTimelineCalls.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

extern u64 g_unk_710164b158;  // the timeline id

struct UnkHyperBeamBlockLife_ovb0134;
void fn_71008dfe04(UnkHyperBeamBlockLife_ovb0134* self);

struct UnkHyperOwner_ovb0134 {
    u8 pad_0x0[0x2e8];
    UnkTimelineComponent* timeline;  // 0x2e8
};

// A listener: the object and function it calls, and the counted link to what it listens to.
struct UnkHyperListener_ovb0134 {
    void** vtable;
    UnkHyperBeamBlockLife_ovb0134* context;               // 0x8
    void (*callback)(UnkHyperBeamBlockLife_ovb0134*);     // 0x10
    UnkRefPtr link;                                    // 0x18

    void Detach() {
        if (UnkRefObject* handle = link.ptr) {
            if (UnkWeakTarget* target = static_cast<WeakHandle*>(handle)->target)
                fn_7100a2d4d0(target, this);
            ResetRef(&link.ptr);
        }
    }

    void Attach(UnkTimelineComponent* timeline) {
        Detach();
        UnkWeakRef* ref = reinterpret_cast<UnkWeakRef*>(&link);
        fn_710082efe8(timeline, &ref->handle);
        fn_7100a2d4c8(ref->handle ? ref->handle->target : nullptr, this);
    }
};

struct UnkHyperBeamBlockLife_ovb0134 {
    u8 pad_0x0[0x30];
    UnkHyperOwner_ovb0134* owner;  // 0x30
    u8 pad_0x38[0x368];
    UnkHyperListener_ovb0134 listener;  // 0x3a0
};

u32 fn_71008df930(UnkHyperBeamBlockLife_ovb0134* self) {
    if (UnkTimelineComponent* timeline = self->owner->timeline) {
        alignas(8) u32 value = base::global::timeline::AllLayers().bits;
        fn_7100a2cb7c(timeline, &g_unk_710164b158, &value, false, -1.0f);
        UnkHyperListener_ovb0134* listener = &self->listener;
        listener->context = self;
        listener->callback = fn_71008dfe04;
        listener->Attach(timeline);
    }
    if (void* switcher = fn_71002b3b84(reinterpret_cast<UnkWeakTarget*>(self->owner)))
        fn_71009c0f1c(switcher, 0xa6a4b8f65b760be7);
    return 0;
}
