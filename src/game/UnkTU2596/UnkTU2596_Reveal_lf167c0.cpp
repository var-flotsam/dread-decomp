// Unit 2596: the rewards screen's reveal step: updates its seven panels, shows the panels whose time
// has come, and once the timer passes five seconds with a pending entry, either finishes or fades.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CBossAIComponent.h"
#include "game/GUI/CLabel.h"
#include "game/UnkGameManager.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkTU2571.h"
#include "game/UnkTU2596.h"
#include "game/UnkTU2656.h"
#include "game/UnkVec_710048a194.h"
#include "base/global/CRntVector.h"
#include "types.h"

// A reward entry of the rewards screen (0x14 bytes); kind 1 is the one the reveal waits for.
struct UnkRewardEntry_b0242 {
    s32 field_0x0;
    s32 kind;  // 0x4
    u8 pad_0x8[0xc];
};

struct UnkRewardsMode_b0242 {
    u8 pad_0x0[0x50];
    s32 field_0x50;
    s32 field_0x54;
    s32 field_0x58;
    u32 state;  // 0x5c
    u32 field_0x60;
    u8 pad_0x64[4];
    const char* field_0x68[3];
    UnkGuiDisplayObject* field_0x80[4];
    u8 pad_0xa0[0x38];
    UnkRewardEntry_b0242 entries[120];  // 0xd8
    u32 count;  // 0xa38
    u8 pad_0xa3c[4];
    u32 field_0xa40;
    f32 timer;
    s32 field_0xa48;
    s32 field_0xa4c;
};
static_assert(__builtin_offsetof(UnkRewardsMode_b0242, count) == 0xa38, "layout");
static_assert(__builtin_offsetof(UnkRewardsMode_b0242, field_0xa4c) == 0xa4c, "layout");

// A panel of the rewards screen: its vf_0x58 advances it by a time step.
struct UnkRewardsPanel_lf167c0 {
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
    virtual void Update(f32 dt);
};

// When each panel appears: the time and the panel's index (0x18 bytes each).
struct UnkRevealStep_lf167c0 {
    f32 time;
    s32 panel;
    u8 pad_0x8[0x10];
};

__attribute__((visibility("hidden"))) extern UnkRevealStep_lf167c0 g_unk_710164bf80[7];

struct UnkLabelTyper_b0035;

static inline u8* Timer() {
    u8* t = g_unk_71726bc558;
    if (!t) {
        t = static_cast<u8*>(AllocateObject(0x10, 0x3f));
        fn_7100ec65fc(t);
        g_unk_71726bc558 = t;
    }
    return t;
}

// The kind of the reward entry at an index.
static inline s32 EntryKind(const UnkRewardsMode_b0242* self, s32 index) {
    return self->entries[index].kind;
}

void fn_7100f167c0(UnkRewardsMode_b0242* self, f32 dt) {
    for (s32 i = 0; i < 7; i++)
        static_cast<UnkRewardsPanel_lf167c0*>(g_unk_71729dc270[i])->Update(dt);

    for (u64 step = self->field_0xa40; step < 7; step = ++self->field_0xa40) {
        if (!(g_unk_710164bf80[step].time <= self->timer))
            break;
        void* panel = g_unk_71729dc270[g_unk_710164bf80[step].panel];
        fn_71011cdc30(static_cast<UnkGuiDisplayObject*>(panel), true);
        switch (step) {
        case 2:
        case 3:
        case 4:
        case 5:
            fn_71011ef574(static_cast<UnkLabelTyper_b0035*>(panel));
            break;
        }
    }

    if (!(self->timer >= 5.0f)) {
        self->count = 0;
        return;
    }
    u32 n = self->count;
    if (n == 0)
        return;
    u32 i = 0;
    while (EntryKind(self, i) != 1) {
        if (n == ++i)
            return;
    }

    if (Timer()[8]) {
        self->state = 8;
        fn_7100f15ce0(0);
        for (s32 j = 0; j < 7; j++)
            fn_71011cdc30(static_cast<UnkGuiDisplayObject*>(g_unk_71729dc270[j]), false);
        self->field_0xa40 = 0;
        self->timer = 0.0f;
        return;
    }
    UnkGameManager* const* manager = &g_unk_7101d47310;
    self->state = 0x20;
    UnkVec_710048a194 position;
    fn_7101053850((*manager)->field_0x1040, &(position = {0, 0}), 1, 1.0f, 1.0f);
    self->timer = 0.0f;
}
