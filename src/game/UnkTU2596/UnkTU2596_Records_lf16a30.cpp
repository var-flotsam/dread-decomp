// Unit 2596: the rewards screen's records step: updates its twenty-five record panels, shows those whose
// time has come, and after three and a half seconds either moves on (a finished entry) or fades.
// Names and layouts are placeholders.
#include "game/UnkGameManager.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkTU2656.h"
#include "game/UnkVec_710048a194.h"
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
struct UnkRecordsPanel_lf16a30 {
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

// When each record panel appears: the time and the panel's index (0x18 bytes each).
struct UnkRecordStep_lf16a30 {
    f32 time;
    s32 panel;
    u8 pad_0x8[0x10];
};

extern void* g_unk_71729dc270[];
extern void* g_unk_71729dc2a8[];
__attribute__((visibility("hidden"))) extern UnkRecordStep_lf16a30 g_unk_710164c028[25];

struct UnkLabelScroller_b0035;
void fn_71011ef574(UnkLabelScroller_b0035* self);
char* fn_7100f15ce0(u32 mode);

// The type and the kind of the reward entry at an index.
static inline s32 EntryType(const UnkRewardsMode_b0242* self, s32 index) {
    return self->entries[index].field_0x0;
}
static inline s32 EntryKind(const UnkRewardsMode_b0242* self, s32 index) {
    return self->entries[index].kind;
}

// Whether one of the first n entries (n > 0) is of the given type and of kind 1.
static inline bool HasEntry(const UnkRewardsMode_b0242* self, u32 n, s32 type) {
    u32 i = 0;
    while (!(EntryType(self, i) == type && EntryKind(self, i) == 1)) {
        if (n == ++i)
            return false;
    }
    return true;
}

void fn_7100f16a30(UnkRewardsMode_b0242* self, f32 dt) {
    for (s32 i = 0; i < 25; i++)
        static_cast<UnkRecordsPanel_lf16a30*>(g_unk_71729dc2a8[i])->Update(dt);

    for (u64 step = self->field_0xa40; step < 25; step = ++self->field_0xa40) {
        if (!(g_unk_710164c028[step].time <= self->timer))
            break;
        void* panel = g_unk_71729dc2a8[g_unk_710164c028[step].panel];
        fn_71011cdc30(static_cast<UnkGuiDisplayObject*>(panel), true);
        if (step - 1 <= 21)
            fn_71011ef574(static_cast<UnkLabelScroller_b0035*>(panel));
    }

    if (!(self->timer >= 3.5f)) {
        self->count = 0;
        return;
    }
    u32 n = self->count;
    if (n == 0)
        return;
    if (HasEntry(self, n, 2)) {
        self->state = 4;
        fn_7100f15ce0(0);
        for (s32 j = 0; j < 7; j++)
            fn_71011cdc30(static_cast<UnkGuiDisplayObject*>(g_unk_71729dc270[j]), false);
        self->field_0xa40 = 0;
        self->timer = 0.0f;
        return;
    }
    u32 i = 0;
    while (EntryKind(self, i) != 1) {
        if (n == ++i)
            return;
    }

    UnkGameManager* const* manager = &g_unk_7101d47310;
    self->state = 0x20;
    UnkVec_710048a194 position;
    fn_7101053850((*manager)->field_0x1040, &(position = {0, 0}), 1, 1.0f, 1.0f);
    self->timer = 0.0f;
}
