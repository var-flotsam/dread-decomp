// Unit 260 (render passes): draws the owner's object lists into the current ring slot, then into its three
// colour targets with the stencil set up, and composes them.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <string.h>

#include "base/global/CStrId.h"
#include "base/math/CVector4D.h"
#include "game/UnkTU177.h"
#include "game/UnkTU259.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector4D;

struct UnkRenderTargetA1;
struct UnkBoundTarget;
struct UnkRenderOwner_b0237;
struct UnkRenderPass_1de664;

extern CStrId g_unk_716e596148 __attribute__((visibility("hidden")));
extern CStrId g_unk_716e596150 __attribute__((visibility("hidden")));

void fn_71001d0c84(UnkRenderTargetA1* target, void* p, u32 n, s32 a, s32 b);
void fn_71001d1c50(UnkRenderTargetA1* target, void* p, u32 n);
void fn_710015c3f0(UnkBoundTarget* target);
void fn_71001de554(UnkRenderOwner_b0237* self);
void fn_71001de664(UnkRenderPass_1de664* self, bool first_extra, bool second_extra);
void fn_71001dea8c(UnkRenderOwner_b0237* self);
void fn_71001debe8(UnkRenderOwner_b0237* self);

struct UnkFlags_b0237 {
    u64 a, b, c;
    u16 flags;
    UnkFlags_b0237(u8 x, u8 y) {
        b = 0;
        c = 0;
        a = 0;
        flags = static_cast<u16>(x | (y << 8));
    }
};

// A stencil state: what to compare and write, and whether the test is on.
struct UnkStencilState_l1db3b4 {
    u32 field_0x0;
    u32 field_0x4;
    u32 field_0x8;
    u32 field_0xc;
    u32 field_0x10;
    u32 field_0x14;
    u8 enabled;
    u8 field_0x19;

    UnkStencilState_l1db3b4(u32 compare, u32 mask, u32 pass, u32 fail)
        : field_0x0(0),
          field_0x4(0),
          field_0x8(compare),
          field_0xc(mask),
          field_0x10(pass),
          field_0x14(fail),
          enabled(1),
          field_0x19(0) {}
};

// A bind list that keeps its entries in raw storage and grows with empty ones.
struct UnkGrowingList_l1db3b4 {
    u32 count;
    u8 storage[16 * sizeof(UnkBoundTarget*)];
    void* tail;

    UnkBoundTarget** Entries() { return reinterpret_cast<UnkBoundTarget**>(storage); }

    void Resize(u32 size) {
        if (count < size) {
            memset(Entries() + count, 0, (size - count) * sizeof(UnkBoundTarget*));
            count = size;
        }
    }

    UnkBoundTarget*& At(u32 index) {
        UnkBoundTarget** entries = Entries();
        Resize(index + 1);
        return entries[index];
    }
};

static inline void PushStencil(const UnkStencilState_l1db3b4& state) {
    PushStencilStateAndApply(reinterpret_cast<UnkFlags_b0237*>(const_cast<UnkStencilState_l1db3b4*>(&state)));
}

struct UnkRenderOwner_l1db3b4 {
    u8 pad_0x0[0x30];
    void* field_0x30;  // 0x30
    u32 field_0x38;    // 0x38
    u8 pad_0x3c[0x1c];
    void* field_0x58;  // 0x58
    u32 field_0x60;    // 0x60
    u8 pad_0x64[0x1c];
    void* field_0x80;  // 0x80
    u32 field_0x88;    // 0x88
    u8 pad_0x8c[0x44];
    void* field_0xd0;  // 0xd0
    u32 field_0xd8;    // 0xd8
    u8 pad_0xdc[0x4];
    void* field_0xe0;  // 0xe0
    u32 field_0xe8;    // 0xe8
    u8 pad_0xec[0x4];
    UnkRenderTargetA1* target;  // 0xf0
    u8 pad_0xf8[0x20];
    u8 block_0x118[0x18];  // 0x118
    f32 floats_0x130[8];   // 0x130
    f32 field_0x150;       // 0x150
    f32 field_0x154;       // 0x154
    f32 field_0x158;       // 0x158
    u8 pad_0x15c[0x74];
    UnkGrowingList_l1db3b4 list_0x1d0;  // 0x1d0
    UnkBoundTarget* slot_0x260;         // 0x260
    UnkBoundTarget* slot_0x268;         // 0x268
    UnkBoundTarget* slot_0x270;         // 0x270
    u8 pad_0x278[0x1e8];
    UnkBoundTarget* slot_0x460;      // 0x460
    UnkBoundTarget* slot_0x468;      // 0x468
    UnkBoundTarget* slots_0x470[3];  // 0x470
    u32 slot_index;                  // 0x488
    u8 pad_0x48c[0xc];
    UnkBoundTarget* slot_0x498;  // 0x498
    u8 pad_0x4a0[0xae51 - 0x4a0];
    u8 flag_0xae51;  // 0xae51

    void DrawExtras() {
        fn_71001d1880(target, field_0xd0, field_0xd8, 0);
        fn_71001d1c50(target, field_0xe0, field_0xe8);
    }
};
static_assert(__builtin_offsetof(UnkRenderOwner_l1db3b4, slot_0x260) == 0x260, "layout");
static_assert(__builtin_offsetof(UnkRenderOwner_l1db3b4, slot_0x498) == 0x498, "layout");
static_assert(__builtin_offsetof(UnkRenderOwner_l1db3b4, flag_0xae51) == 0xae51, "layout");

void fn_71001db3b4(UnkRenderOwner_b0237* owner, bool a, bool b) {
    UnkRenderOwner_l1db3b4* self = reinterpret_cast<UnkRenderOwner_l1db3b4*>(owner);
    const u8& flag = self->flag_0xae51;

    // First pass: the current ring slot, with the slot of 0x498 behind it.
    self->slot_0x468 = self->slots_0x470[self->slot_index];
    fn_71001cdd6c(self->target, g_unk_716e596150);
    self->list_0x1d0.At(0) = self->slots_0x470[self->slot_index];
    self->list_0x1d0.At(1) = self->slot_0x498;
    self->list_0x1d0.At(2) = nullptr;
    self->list_0x1d0.At(3) = nullptr;
    self->list_0x1d0.At(4) = nullptr;
    self->list_0x1d0.At(5) = nullptr;
    self->list_0x1d0.At(6) = nullptr;
    self->list_0x1d0.At(7) = nullptr;
    self->list_0x1d0.tail = fn_710015abd0();
    fn_71001d09a8(self->target, *reinterpret_cast<const CVector4D*>(self->floats_0x130));
    fn_71001d09b8(self->target, self->field_0x150, self->field_0x154);
    fn_71001ced08(self->target, flag);
    fn_71001d09d0(self->target, self->field_0x158);
    fn_71001cdba4(self->target, &self->list_0x1d0);
    fn_71001cdd74(self->target, self->block_0x118);
    {
        UnkStencilState_l1db3b4 state(2, 0, 3, 2);
        PushStencil(state);
        fn_71001cb604(self->target, 1, nullptr, nullptr, nullptr, nullptr);
        fn_71001ce704(self->target, 0x10);
        PopStateStackAndApplyNewTop(true);
    }
    fn_71001cde48(self->target);
    fn_71001cdd18(self->target);
    fn_71001cb604(self->target, 0, nullptr, nullptr, nullptr, nullptr);

    // Second pass: the three colour targets, the slot just drawn among the inputs.
    self->list_0x1d0.At(0) = self->slot_0x260;
    self->list_0x1d0.At(1) = self->slot_0x268;
    self->list_0x1d0.At(2) = self->slot_0x270;
    self->list_0x1d0.At(3) = self->slot_0x498;
    self->list_0x1d0.At(4) = self->slot_0x468;
    self->list_0x1d0.At(5) = self->slot_0x460;
    self->list_0x1d0.At(6) = nullptr;
    self->list_0x1d0.At(7) = nullptr;
    fn_71001cdd70(self->target);
    fn_71001cdd6c(self->target, g_unk_716e596148);
    UnkStencilState_l1db3b4 state(0, 3, 3, 2);
    PushStencil(state);
    fn_71001d0ae4(self->target);
    fn_71001d0c84(self->target, self->field_0x80, self->field_0x88, -1, -1);
    self->DrawExtras();
    fn_71001de554(owner);
    fn_710015c3f0(self->slot_0x498);
    fn_71001de664(reinterpret_cast<UnkRenderPass_1de664*>(self), false, true);
    fn_71001dea8c(owner);
    {
        UnkFlags_b0237 no_stencil(0, 0);
        PushStencilStateAndApply(&no_stencil);
        fn_71001d0ae4(self->target);
        fn_71001d0c84(self->target, self->field_0x58, self->field_0x60, -1, -1);
        fn_71001de554(owner);
        PopStateStackAndApplyNewTop(true);
    }
    fn_71001d0ae4(self->target);
    fn_71001d0c84(self->target, self->field_0x30, self->field_0x38, -1, -1);
    self->DrawExtras();
    fn_71001de664(reinterpret_cast<UnkRenderPass_1de664*>(self), true, false);
    fn_71001debe8(owner);
    PopStateStackAndApplyNewTop(true);
    fn_71001cdd70(self->target);
}
