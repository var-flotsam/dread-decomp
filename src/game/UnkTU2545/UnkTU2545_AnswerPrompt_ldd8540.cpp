// Unit 2545 (tools/tu_map.py): starts the flow over, and its prompt step: until answered once, polls for
// accept (state 1) or back (a confirmation pop-up, or state 7), else pulses the two prompt widgets.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/UnkCountedArray.h"
#include "base/UnkStrIdPathRecord_b48.h"
#include "base/global/CStrId.h"
#include "game/GUI/CPopUpComposition.h"
#include "game/UnkGameManager.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2747.h"
#include "game/UnkTU32.h"
#include "game/nn/time.h"
#include "game/sound/CSoundManager.h"
#include "types.h"

using base::global::CStrId;

struct UnkIdPair;

template <u32 Offset>
struct UnkSmOwner_b61;
void fn_7100dd905c(UnkSmOwner_b61<0>* self);
void fn_7100dd9150();

// Set once the prompt has been answered.
static bool g_unk_71727bdf80;
// The accept and back sounds.
extern UnkStrIdPathRecord_b48 g_unk_71727bdfb8 __attribute__((visibility("hidden")));
extern UnkStrIdPathRecord_b48 g_unk_71727bdfc0 __attribute__((visibility("hidden")));
// The pop-up's accept, back and question texts.
extern CStrId g_unk_71727bdfc8[3] __attribute__((visibility("hidden")));  // accept, back, question

struct UnkCopiedIds_ldd8540 {
    UnkStrIdPathRecord_b48 record;
    UnkCopiedIds_ldd8540(const UnkStrIdPathRecord_b48* src) { fn_7100027464(&record, src); }
    ~UnkCopiedIds_ldd8540() { fn_7100026f70(reinterpret_cast<UnkIdPair*>(this)); }
};

static inline void PlaySound(const UnkStrIdPathRecord_b48* sound) {
    UnkDropTarget* target = g_unk_7101d47318;
    UnkCopiedIds_ldd8540 ids(sound);
    CSoundManager_PlayPresetFromIdPath(target, reinterpret_cast<const UnkStrIdPathPair*>(&ids), nullptr, false);
}

struct UnkInput_ldd8540 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual bool IsPressed(u32 button, u32 mask);
};

static inline UnkSoundHolder* SoundHolder() {
    if (!g_unk_7101d47340) {
        auto* holder = static_cast<UnkSoundHolder*>(AllocateObject(0x48, 0x3f));
        fn_710006cd9c(holder);
        g_unk_7101d47340 = holder;
    }
    return g_unk_7101d47340;
}

struct UnkFlowState_ldd8540 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10(s32 previous);  // entered
    virtual void vf_0x18(s32 next);      // left
    u64 field_0x8;
    s32 id;
};

struct UnkFlowMachine_ldd8540 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20(UnkFlowState_ldd8540* previous, UnkFlowState_ldd8540* next);  // after entering
    virtual void vf_0x28(UnkFlowState_ldd8540* current, UnkFlowState_ldd8540* next);   // after leaving

    u64 field_0x8;
    UnkFlowState_ldd8540* current;
    UnkFlowState_ldd8540* previous;
    base::UnkCountedArray<UnkFlowState_ldd8540*, 16> states;
    s32 pending;
    bool busy;

    static const s32 kNoState = 9;

    void RequestState(s32 id) {
        pending = id;
        if (busy)
            return;
        UnkFlowState_ldd8540* cur = current;
        if (!cur || cur->id != id) {
            if (UnkFlowState_ldd8540* next = base::FindState(states, id)) {
                if (cur) {
                    cur->vf_0x18(id);
                    vf_0x28(current, next);
                }
                previous = current;
                current = next;
                next->vf_0x10(previous ? previous->id : kNoState);
                vf_0x20(previous, next);
            }
        }
        pending = kNoState;
    }
};

struct UnkFlow_ldd8540 : UnkFlowMachine_ldd8540 {
    u32 field_0xac;
    f32 time;
    s32 field_0xb4;
    f32 field_0xb8;
    bool field_0xbc;
    u8 pad_0xbd[0x178 - 0xbd];
    UnkGuiDisplayObject* field_0x178;
    UnkGuiDisplayObject* field_0x180;
    u8 pad_0x188[0x269 - 0x188];
    bool skip;
};
static_assert(__builtin_offsetof(UnkFlow_ldd8540, time) == 0xb0, "layout");
static_assert(__builtin_offsetof(UnkFlow_ldd8540, skip) == 0x269, "layout");
static_assert(__builtin_offsetof(UnkFlowMachine_ldd8540, pending) == 0xa4, "layout");

// A callback: an object and a function to call on it.
struct UnkFlowCallback_ldd8540 {
    UnkFlow_ldd8540* object;
    void (*function)();
    UnkFlowCallback_ldd8540(UnkFlow_ldd8540* object, void (*function)()) : object(object), function(function) {}
    UnkFlowCallback_ldd8540(const UnkFlowCallback_ldd8540& other) : object(other.object), function(other.function) {}
};

struct UnkGuiRef_ldd8540 {
    u8 pad_0x0[0x10];
    UnkGuiDisplayObject* composition;  // 0x10
};

static inline void ShowPrompt(UnkGuiDisplayObject* gui, UnkFlowCallback_ldd8540 on_accept,
                              UnkFlowCallback_ldd8540 on_back) {
    CPopUpComposition_ShowAcceptBackPrompt(
        reinterpret_cast<UnkGuiComposition_ovb0090*>(gui), &g_unk_71727bdfc8[2], &g_unk_71727bdfc8[0],
        &g_unk_71727bdfc8[1], reinterpret_cast<const UnkMapCallback_ovb0090*>(&on_accept),
        reinterpret_cast<const UnkMapCallback_ovb0090*>(&on_back), 0, 1.0f);
}

static inline f32 Clamp01(f32 v) {
    return v <= 0.0f ? 0.0f : (!(v >= 1.0f) ? v : 1.0f);
}

void fn_7100dd3624(UnkFlow_ldd8540* self);

// Starts the flow over: nothing answered yet, state 2.
void fn_7100dd3520(UnkFlow_ldd8540* self) {
    self->skip = false;
    fn_7100dd3624(self);
    g_unk_71727bdf80 = false;
    self->RequestState(2);
}

void fn_7100dd8540(UnkFlow_ldd8540* self, f32 dt) {
    self->time += dt;
    if (g_unk_71727bdf80)
        return;
    bool idle = self->field_0xb8 < 0.001f && self->field_0xb4 == 0;
    fn_71011cdc30(self->field_0x178, true);
    fn_71011cdc30(self->field_0x180, true);
    auto* input = *reinterpret_cast<UnkInput_ldd8540**>(SoundHolder());
    bool accept = input->IsPressed(1, 0xfd);
    bool back = input->IsPressed(2, 0xfd);
    if ((accept || back) && !self->skip) {
        if (accept) {
            PlaySound(&g_unk_71727bdfb8);
            self->RequestState(1);
            return;
        }
        if (self->field_0xbc || idle) {
            self->RequestState(7);
            PlaySound(&g_unk_71727bdfc0);
        } else {
            UnkGuiRef_ldd8540* ref = static_cast<UnkGuiRef_ldd8540*>(g_unk_7101d47310->field_0x2258);
            UnkGuiDisplayObject* gui = ref ? ref->composition : nullptr;
            fn_71011cdce8(gui, true);
            ShowPrompt(gui, UnkFlowCallback_ldd8540(self, reinterpret_cast<void (*)()>(fn_7100dd905c)),
                       UnkFlowCallback_ldd8540(self, fn_7100dd9150));
        }
        g_unk_71727bdf80 = true;
        return;
    }

    f32 t = self->time * 2.0f;
    f32 alpha = Clamp01(t);
    if (t >= 1.0f)
        alpha -= Clamp01(fabsf(sinf(t - 1.0f))) * 0.5f;
    fn_71011cfba8(self->field_0x178, alpha);
    fn_71011cfba8(self->field_0x180, alpha);
    self->skip = false;
}

// The pop-up's back callback: the prompt counts as unanswered again.
void fn_7100dd9150() {
    g_unk_71727bdf80 = false;
}
