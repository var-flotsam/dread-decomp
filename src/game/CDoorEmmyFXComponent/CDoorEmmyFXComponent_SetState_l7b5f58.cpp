// CDoorEmmyFXComponent's unit: moves the door's Emmy effect to its current state (actions on the owner's
// timeline), fast-forwarding it when it only starts now, then passes on whether it is on.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <cstring>

#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/global/timeline/TLayers.h"
#include "game/CAutsharpAIComponent.h"
#include "game/CDoorEmmyFXComponent.h"
#include "game/UnkCooldownManager_ldf2b68.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2547.h"
#include "game/UnkTU39.h"
#include "game/UnkTimelineCalls.h"
#include "game/UnkTimelineComponent.h"
#include "types.h"

using base::global::CRntString;

struct UnkDoorEmmyFX_b583c;

extern const u64 g_unk_710164aac0;
extern const u64 g_unk_710164aae0;
extern const u64 g_unk_710164aac8 __attribute__((visibility("hidden")));
extern const u64 g_unk_710164aad0 __attribute__((visibility("hidden")));

// A component that can be moved on in time.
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

struct UnkDoorOwner_l7b5f58 {
    u8 pad_0x0[0x30];
    base::global::StrIdBase name;  // 0x30
    u8 pad_0x38[0x250];
    UnkAdvanced_l7b5f58* effect;  // 0x288
    u8 pad_0x290[0x58];
    UnkTimelineComponent* timeline;  // 0x2e8

    bool IsNamed(const CRntString& other) const { return strcmp(name.Text(), other.data) == 0; }
};
static_assert(__builtin_offsetof(UnkDoorOwner_l7b5f58, effect) == 0x288, "UnkDoorOwner_l7b5f58 layout");
static_assert(__builtin_offsetof(UnkDoorOwner_l7b5f58, timeline) == 0x2e8, "UnkDoorOwner_l7b5f58 layout");

struct UnkDoorEmmyFX_l7b5f58 {
    u8 pad_0x0[0x30];
    UnkDoorOwner_l7b5f58* owner;  // 0x30
    u8 pad_0x38[0x38];
    u8 field_0x70[0xb0];  // a timer
    f32 field_0x120;
};

// Moves the effect on by `dt` when it only starts now.
static inline void Advance(UnkDoorEmmyFX_l7b5f58* self, UnkTimelineComponent* timeline, UnkAdvanced_l7b5f58* effect,
                           bool start, f32 dt) {
    if (start) {
        fn_71007b583c(reinterpret_cast<UnkDoorEmmyFX_b583c*>(self), dt);
        if (UnkAdvanced_l7b5f58* advanced = reinterpret_cast<UnkAdvanced_l7b5f58*>(timeline)) {
            advanced->vf_0xa8(dt);
            advanced->vf_0xb0(dt);
        }
        if (effect) {
            effect->vf_0x98(dt);
            effect->vf_0xa8(dt);
            effect->vf_0xb0(dt);
        }
    }
}

// Starts the action `id` on all layers.
static inline void Launch(UnkTimelineComponent* timeline, const u64* id) {
    alignas(8) u32 layers = base::global::timeline::AllLayers().bits;
    fn_7100a2cb7c(timeline, id, &layers, false, -1.0f);
}

static inline UnkDoorRegistry_b61* DoorRegistry() {
    UnkDoorRegistry_b61* registry = g_unk_71726bee10;
    if (!registry) {
        registry = static_cast<UnkDoorRegistry_b61*>(AllocateObject(4, 3));
        fn_7100ddb6dc(registry);
        g_unk_71726bee10 = registry;
    }
    return registry;
}

// The checks of the owner's name against one door of the game's are left over from debugging: nothing uses them.
void fn_71007b5f58(UnkDoorEmmyFX_l7b5f58* self, bool start, bool alternate) {
    bool running = fn_710002fb70(self->field_0x70);
    UnkDoorOwner_l7b5f58* owner = self->owner;
    UnkTimelineComponent* timeline = owner->timeline;
    f32 dt = start ? 12.0f : 0.0f;
    if (reinterpret_cast<UnkCooldownManager_ldf2b68*>(g_unk_7101d47310)->cooldown) {
        owner->IsNamed(CRntString("DoorEmmy08"));
        fn_7100a2b7b8(timeline, &g_unk_710164aac0);
        fn_7100a2b7b8(timeline, &g_unk_710164aad0);
    } else if (self->field_0x120 <= 0.0f) {
        UnkAdvanced_l7b5f58* effect = owner->effect;
        if (running) {
            owner->IsNamed(CRntString("DoorEmmy08"));
            fn_7100a2b7b8(timeline, &g_unk_710164aac8);
            fn_7100a2b7b8(timeline, &g_unk_710164aac0);
            Advance(self, timeline, effect, start, dt);
            u64 id = alternate ? 0x3ef6ff942b39106dull : 0x9cf8a93c8fd41ce8ull;
            Launch(timeline, &id);
            Advance(self, timeline, effect, start, dt);
        } else {
            UnkDoorRegistry_b61* registry = DoorRegistry();
            if (!registry || fn_7100ddb938(registry)) {
                self->owner->IsNamed(CRntString("DoorEmmy08"));
                fn_7100a2b7b8(timeline, &g_unk_710164aad0);
                fn_7100a2b7b8(timeline, &g_unk_710164aac8);
                Advance(self, timeline, effect, start, dt);
                Launch(timeline, &g_unk_710164aac0);
                Advance(self, timeline, effect, start, dt);
                Launch(timeline, &g_unk_710164aae0);
                Advance(self, timeline, effect, start, dt);
            } else {
                self->owner->IsNamed(CRntString("DoorEmmy08"));
                fn_7100a2b7b8(timeline, &g_unk_710164aad0);
                Advance(self, timeline, effect, start, dt);
                Launch(timeline, &g_unk_710164aac0);
                Advance(self, timeline, effect, start, dt);
                u64 id = alternate ? 0x8a764a1c8a2e0d8bull : 0x80574c1e89acf089ull;
                Launch(timeline, &id);
                Advance(self, timeline, effect, start, dt);
            }
        }
    }
    fn_71007b5c48(reinterpret_cast<UnkDoorEmmyFX*>(self), running || self->field_0x120 > 0.0f);
}
