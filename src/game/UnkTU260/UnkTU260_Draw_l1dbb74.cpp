// Unit 260 (render passes): a pass that binds the current slot target plus two more, sets slot 9's texture and
// draws in the given mode with a flag raised on the target. Names and layouts are placeholders.
#include <string.h>

#include "base/global/CStrId.h"
#include "game/UnkTU177.h"
#include "game/UnkTU179.h"
#include "game/UnkTU182.h"
#include "game/UnkTU259.h"
#include "types.h"

using base::global::CStrId;

struct UnkGfx_l1ccdd8;

extern CStrId g_unk_716e596160 __attribute__((visibility("hidden")));
extern CStrId g_unk_716e5961a8 __attribute__((visibility("hidden")));

void fn_7100160cf0(u32 index, u32 value, u32 slot);
void fn_71001ccdd8(UnkGfx_l1ccdd8* self);
void fn_71001cf5e4(UnkRenderTargetA1* target, s32 mode);

// The bound targets handed to fn_71001cdba4: a count, raw storage for the entries and a trailing pointer.
struct UnkBindSlots_l1dbb74 {
    u32 count;
    u8 storage[0x80];
    u8 pad_0x84[0x4];
    void* tail;  // 0x88

    UnkBoundTarget** Entries() { return reinterpret_cast<UnkBoundTarget**>(storage); }
};
static_assert(sizeof(UnkBindSlots_l1dbb74) == 0x90, "UnkBindSlots_l1dbb74 layout");

// The render target as this pass reads and writes it.
struct UnkRenderTargetView_1dbb74 {
    u8 pad_0x0[0xc0138];
    u32 field_0xc0138;
    u8 pad_0xc013c[0x3178170 - 0xc013c];
    u32 field_0x3178170;
    u8 pad_0x3178174[0x317ac94 - 0x3178174];
    f32 field_0x317ac94;
    u8 pad_0x317ac98[0x3183676 - 0x317ac98];
    u8 flag_0x3183676;
};

// The pass's owner as this function reads it.
struct UnkRenderPass_1dbb74 {
    u8 pad_0x0[0xf0];
    UnkRenderTargetA1* target;  // 0xf0
    u8 pad_0xf8[0x20];
    u8 block_0x118[0x1f0];  // 0x118
    UnkBindSlots_l1dbb74 list_0x308;  // 0x308
    u8 pad_0x398[0xd8];
    UnkBoundTarget* slots_0x470[3];  // 0x470
    u32 slot_index;  // 0x488
    u8 pad_0x48c[0xc];
    UnkBoundTarget* slot_0x498;  // 0x498
    u8 pad_0x4a0[0xae51 - 0x4a0];
    u8 flag_0xae51;  // 0xae51
};
static_assert(__builtin_offsetof(UnkRenderPass_1dbb74, list_0x308) == 0x308, "UnkRenderPass_1dbb74 layout");
static_assert(__builtin_offsetof(UnkRenderPass_1dbb74, slot_index) == 0x488, "UnkRenderPass_1dbb74 layout");
static_assert(__builtin_offsetof(UnkRenderPass_1dbb74, flag_0xae51) == 0xae51, "UnkRenderPass_1dbb74 layout");

// Grows the list to `count` entries; the new ones are empty.
static inline void GrowTo(UnkBindSlots_l1dbb74& list, u32 count) {
    if (list.count < count) {
        memset(list.Entries() + list.count, 0, (count - list.count) * sizeof(UnkBoundTarget*));
        list.count = count;
    }
}

void fn_71001dbb74(UnkRenderPass_1dbb74* self, s32 mode) {
    reinterpret_cast<UnkRenderTargetView_1dbb74*>(self->target)->field_0x317ac94 = 100.0f;
    fn_71001cdd6c(self->target, g_unk_716e596160);
    void* texture = fn_710015c450(self->slot_0x498);

    const auto* view = reinterpret_cast<const UnkRenderTargetView_1dbb74*>(self->target);
    // Something queued: the two counts do not cancel out.
    if (-view->field_0xc0138 != view->field_0x3178170) {
        fn_71001cdd74(self->target, self->block_0x118);
        UnkBoundTarget* current = self->slots_0x470[self->slot_index];
        if (self->list_0x308.count == 0)
            self->list_0x308.count = 1;
        self->list_0x308.Entries()[0] = current;
        GrowTo(self->list_0x308, 3);
        self->list_0x308.Entries()[2] = nullptr;
        self->list_0x308.tail = fn_710015abd0();
        fn_71001cdd6c(self->target, g_unk_716e5961a8);
        fn_71001cdba4(self->target, &self->list_0x308);
        fn_71001cb604(self->target, 0, nullptr, nullptr, nullptr, nullptr);
        fn_71001ced08(self->target, self->flag_0xae51);
        SetGraphicsSlotPointer(9, texture, true);
        fn_71001606f0(9, texture != nullptr, true);
        fn_7100160ab0(9, 1, true);
        fn_7100160990(9, 1, true);
        fn_7100160d50(9, 0, true);
        fn_7100160cf0(9, 1, true);
        fn_71001ccdd8(reinterpret_cast<UnkGfx_l1ccdd8*>(self->target));
        reinterpret_cast<UnkRenderTargetView_1dbb74*>(self->target)->flag_0x3183676 = 1;
        fn_71001cf5e4(self->target, mode);
        reinterpret_cast<UnkRenderTargetView_1dbb74*>(self->target)->flag_0x3183676 = 0;
        fn_71001cdd18(self->target);
        fn_71001cdd70(self->target);
    }
    fn_71001cde48(self->target);
    fn_71001cdd70(self->target);
}
