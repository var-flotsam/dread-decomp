// UnkTU260 (render passes): creates the render owner's targets for a screen size, the scaled chains among
// them, and resets its three bind lists.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTU177.h"
#include "game/UnkTU179.h"
#include "types.h"

// A count, 8-byte entries kept in raw storage and a trailing pointer.
struct UnkBindList_1d9c28 {
    u32 count;
    u8 storage[16 * sizeof(UnkHandle*)];
    void* tail;

    UnkHandle** Entries() { return reinterpret_cast<UnkHandle**>(storage); }

    void PushBack(UnkHandle* handle) {
        Entries()[count] = handle;
        count++;
    }
};
static_assert(sizeof(UnkBindList_1d9c28) == 0x90, "UnkBindList_1d9c28 layout");

struct UnkRenderOwner_1d9c28 {
    u8 pad_0x0[0x1d0];
    UnkBindList_1d9c28 list_0x1d0;  // 0x1d0
    UnkHandle* slots_0x260[3];      // 0x260
    UnkBindList_1d9c28 list_0x278;  // 0x278
    UnkBindList_1d9c28 list_0x308;  // 0x308
    UnkHandle* half_0x398[4];       // 0x398
    UnkHandle* chains_0x3b8[3][4];  // 0x3b8
    UnkHandle* slot_0x418;          // 0x418
    u8 pad_0x420[0x20];
    UnkHandle* quarter_0x440[4];  // 0x440
    UnkHandle* slot_0x460;        // 0x460
    UnkHandle* slot_0x468;        // 0x468
    UnkHandle* slots_0x470[3];    // 0x470
    u8 pad_0x488[0x8];
    UnkHandle* slot_0x490;  // 0x490
    UnkHandle* slot_0x498;  // 0x498
    u8 pad_0x4a0[0xa9a8];
    UnkHandle* slot_0xae48;  // 0xae48
};
static_assert(__builtin_offsetof(UnkRenderOwner_1d9c28, half_0x398) == 0x398, "UnkRenderOwner_1d9c28 layout");
static_assert(__builtin_offsetof(UnkRenderOwner_1d9c28, slot_0x418) == 0x418, "UnkRenderOwner_1d9c28 layout");
static_assert(__builtin_offsetof(UnkRenderOwner_1d9c28, slot_0xae48) == 0xae48, "UnkRenderOwner_1d9c28 layout");

static const s32 kColorFormat = 0x12;
static const s32 kTableFormat = 0x1a;

void fn_71001d9c28(UnkRenderOwner_1d9c28* self, s32 width, s32 height) {
    // Each target's format, one 8-byte slot each in the original.
    alignas(8) s32 format_260 = kColorFormat;
    fn_710015c1e0(&self->slots_0x260[0], width, height, 3, format_260);
    alignas(8) s32 format_268 = kColorFormat;
    fn_710015c1e0(&self->slots_0x260[1], width, height, 3, format_268);
    alignas(8) s32 format_270 = kColorFormat;
    fn_710015c1e0(&self->slots_0x260[2], width, height, 3, format_270);
    alignas(8) s32 format_498 = kColorFormat;
    fn_710015c1e0(&self->slot_0x498, width, height, 5, format_498);
    alignas(8) s32 format_460 = kColorFormat;
    fn_710015c1e0(&self->slot_0x460, width, height, 11, format_460);
    alignas(8) s32 format_470;
    for (u32 i = 0; i < 3; i++) {
        format_470 = kColorFormat;
        fn_710015c1e0(&self->slots_0x470[i], width, height, 11, format_470);
    }

    alignas(8) s32 format_490 = kColorFormat;
    fn_710015c1e0(&self->slot_0x490, 960, 540, 11, format_490);
    alignas(8) s32 format_398 = kColorFormat;
    fn_710015c1e0(&self->half_0x398[0], 960, 540, 3, format_398);
    alignas(8) s32 format_3a0 = kColorFormat;
    fn_710015c1e0(&self->half_0x398[1], 960, 540, 3, format_3a0);
    alignas(8) s32 format_3a8 = kColorFormat;
    fn_710015c1e0(&self->half_0x398[2], 960, 540, 11, format_3a8);
    alignas(8) s32 format_3b0 = kColorFormat;
    fn_710015c1e0(&self->half_0x398[3], 960, 540, 11, format_3b0);
    alignas(8) s32 format_440;
    for (u32 i = 0; i < 4; i++) {
        format_440 = kColorFormat;
        fn_710015c1e0(&self->quarter_0x440[i], static_cast<u32>(width) / 2, static_cast<u32>(height) / 2, 9, format_440);
    }

    // The chains step down in size.
    static const s32 kChainSizes[3][2] = {{320, 180}, {80, 45}, {10, 6}};
    alignas(8) s32 format_chain_0;
    alignas(8) s32 format_chain_1;
    alignas(8) s32 format_chain_2;
    alignas(8) s32 format_chain_3;
    for (u32 level = 0; level < 3; level++) {
        UnkHandle** chain = self->chains_0x3b8[level];
        s32 w = kChainSizes[level][0];
        s32 h = kChainSizes[level][1];
        format_chain_0 = kColorFormat;
        fn_710015c1e0(&chain[0], w, h, 11, format_chain_0);
        format_chain_1 = kColorFormat;
        fn_710015c1e0(&chain[1], w, h, 11, format_chain_1);
        format_chain_2 = kColorFormat;
        fn_710015c1e0(&chain[2], w, h, 11, format_chain_2);
        format_chain_3 = kColorFormat;
        fn_710015c1e0(&chain[3], w, h, 11, format_chain_3);
    }

    alignas(8) s32 format_418 = kColorFormat;
    fn_710015c1e0(&self->slot_0x418, width, height, 3, format_418);

    self->list_0x1d0.count = 0;
    self->list_0x278.count = 0;
    self->list_0x308.count = 0;
    self->list_0x1d0.PushBack(self->slots_0x260[0]);
    self->list_0x1d0.PushBack(self->slots_0x260[1]);
    self->list_0x1d0.PushBack(self->slots_0x260[2]);
    self->list_0x1d0.PushBack(self->slot_0x498);
    self->list_0x1d0.PushBack(nullptr);
    self->list_0x1d0.PushBack(nullptr);
    self->list_0x1d0.PushBack(nullptr);
    self->list_0x1d0.PushBack(nullptr);
    self->list_0x1d0.tail = fn_710015abd0();
    self->list_0x278.PushBack(nullptr);
    self->list_0x308.PushBack(nullptr);
    self->list_0x308.PushBack(nullptr);

    UnkHandle** table = &self->slot_0xae48;
    alignas(8) s32 format_ae48 = kTableFormat;
    fn_710015c1e0(table, 0x200, 1, 5, format_ae48);
}
