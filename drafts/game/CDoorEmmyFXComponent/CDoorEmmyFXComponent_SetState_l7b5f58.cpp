// CDoorEmmyFXComponent unit: moves the door's Emmy effect to its current state (layers on the owner's
// timeline), optionally fast-forwarding it, then passes on whether it is on. Names and layouts are placeholders.
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/timeline/TLayers.h"
#include "game/CAutsharpAIComponent.h"
#include "game/CDoorEmmyFXComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2547.h"
#include "game/UnkTU39.h"
#include "game/UnkTimelineCalls.h"
#include "game/UnkTimelineComponent.h"
#include "types.h"

struct UnkDoorEmmyFX_b583c;
void fn_71007b583c(UnkDoorEmmyFX_b583c* self, f32 dt);

extern const u64 g_unk_710164aac0;
extern const u64 g_unk_710164aae0;
extern const u64 g_unk_710164aac8 __attribute__((visibility("hidden")));
extern const u64 g_unk_710164aad0 __attribute__((visibility("hidden")));

struct UnkAdvanced_l7b5f58 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60();
    virtual void vf_0x68();
    virtual void vf_0x70();
    virtual void vf_0x78();
    virtual void vf_0x80();
    virtual void vf_0x88();
    virtual void vf_0x90();
    virtual void vf_0x98(f32 dt);
    virtual void vf_0xa0();
    virtual void vf_0xa8(f32 dt);
    virtual void vf_0xb0(f32 dt);
};

struct UnkDoorName_l7b5f58 {
    u8 pad_0x0[0x44];
    s32 field_0x44;
};

struct UnkDoorOwner_l7b5f58 {
    u8 pad_0x0[0x30];
    UnkDoorName_l7b5f58* name;  // 0x30
    u8 pad_0x38[0x250];
    UnkAdvanced_l7b5f58* effect;  // 0x288
    u8 pad_0x290[0x58];
    UnkTimelineComponent* timeline;  // 0x2e8
};

struct UnkDoorEmmyFX_l7b5f58 {
    u8 pad_0x0[0x30];
    UnkDoorOwner_l7b5f58* owner;  // 0x30
    u8 pad_0x38[0x38];
    u8 field_0x70[0xb0];  // a timer
    f32 field_0x120;
};

static inline bool IsPaused(UnkGameManager* manager) {
    return reinterpret_cast<const u8*>(manager)[0x2441];
}

static inline void Trace(const base::global::CRntString&, UnkDoorOwner_l7b5f58* owner) {
    ++owner->name->field_0x44;
}

static inline void Advance(UnkDoorEmmyFX_l7b5f58* self, UnkAdvanced_l7b5f58* timeline, UnkAdvanced_l7b5f58* effect,
                           f32 dt) {
    fn_71007b583c(reinterpret_cast<UnkDoorEmmyFX_b583c*>(self), dt);
    if (timeline) {
        timeline->vf_0xa8(dt);
        timeline->vf_0xb0(dt);
    }
    if (effect) {
        effect->vf_0x98(dt);
        effect->vf_0xa8(dt);
        effect->vf_0xb0(dt);
    }
}

static inline void SetLayers(UnkTimelineComponent* timeline, const u64* id) {
    alignas(8) u32 layers = base::global::timeline::AllLayers().bits;
    fn_7100a2cb7c(timeline, id, &layers, false, -1.0f);
}

static inline UnkDoorRegistry_b61* DoorRegistry() {
    if (!g_unk_71726bee10) {
        void* block = AllocateObject(4, 3);
        fn_7100ddb6dc(static_cast<UnkDoorRegistry_b61*>(block));
        g_unk_71726bee10 = static_cast<UnkDoorRegistry_b61*>(block);
    }
    return g_unk_71726bee10;
}

void fn_71007b5f58(UnkDoorEmmyFX_l7b5f58* self, bool start, bool alternate) {
    bool running = fn_710002fb70(self->field_0x70);
    UnkDoorOwner_l7b5f58* owner = self->owner;
    UnkTimelineComponent* timeline = owner->timeline;
    UnkAdvanced_l7b5f58* advanced = reinterpret_cast<UnkAdvanced_l7b5f58*>(timeline);
    f32 dt = start ? 12.0f : 0.0f;
    if (IsPaused(g_unk_7101d47310)) {
        Trace(base::global::CRntString("DoorEmmy08"), owner);
        fn_7100a2b7b8(timeline, &g_unk_710164aac0);
        fn_7100a2b7b8(timeline, &g_unk_710164aad0);
    } else if (self->field_0x120 <= 0.0f) {
        UnkAdvanced_l7b5f58* effect = owner->effect;
        if (running) {
            Trace(base::global::CRntString("DoorEmmy08"), owner);
            fn_7100a2b7b8(timeline, &g_unk_710164aac8);
            fn_7100a2b7b8(timeline, &g_unk_710164aac0);
            if (start)
                Advance(self, advanced, effect, dt);
            u64 id = alternate ? 0x3ef6ff942b39106dull : 0x9cf8a93c8fd41ce8ull;
            SetLayers(timeline, &id);
            if (start)
                Advance(self, advanced, effect, dt);
        } else {
            UnkDoorRegistry_b61* registry = DoorRegistry();
            if (!registry || fn_7100ddb938(registry)) {
                Trace(base::global::CRntString("DoorEmmy08"), self->owner);
                fn_7100a2b7b8(timeline, &g_unk_710164aad0);
                fn_7100a2b7b8(timeline, &g_unk_710164aac8);
                if (start)
                    Advance(self, advanced, effect, dt);
                SetLayers(timeline, &g_unk_710164aac0);
                if (start)
                    Advance(self, advanced, effect, dt);
                SetLayers(timeline, &g_unk_710164aae0);
            } else {
                Trace(base::global::CRntString("DoorEmmy08"), self->owner);
                fn_7100a2b7b8(timeline, &g_unk_710164aad0);
                if (start)
                    Advance(self, advanced, effect, dt);
                SetLayers(timeline, &g_unk_710164aac0);
                if (start)
                    Advance(self, advanced, effect, dt);
                u64 id = alternate ? 0x8a764a1c8a2e0d8bull : 0x80574c1e89acf089ull;
                SetLayers(timeline, &id);
            }
            if (start)
                Advance(self, advanced, effect, dt);
        }
    }
    fn_71007b5c48(reinterpret_cast<UnkDoorEmmyFX*>(self), running || self->field_0x120 > 0.0f);
}
