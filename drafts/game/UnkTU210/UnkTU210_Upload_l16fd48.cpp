// A unit with no known name (unit 210): once per frame, fills the emitter's vertex buffer for its
// particles from the frame's shared vertex block, or returns its slots when it has none. Names and layouts
// are placeholders.
#include "game/UnkSlot_b0235.h"
#include "game/UnkTU182.h"
#include "game/UnkTU210.h"
#include "game/UnkTU221.h"
#include "types.h"

struct UnkObj_71001541a0;

extern u32 g_unk_7101a1dbc8;
extern u32 g_unk_716e34c3dc;
extern UnkObj_71001541a0* g_unk_716e34c3b8;

void fn_7100161e10(char* p0, char* p1);

struct UnkDrawInfo_16fd48 {
    u8 pad_0x0[0xc];
    u32 indexCount;  // 0xc
};

static inline void QueueRelease(UnkSlot_b0235* slot) {
    if (slot != nullptr) {
        g_unk_716e34e430[g_unk_716e352430++] = slot;
    }
}

struct UnkEmitter_16fd48 {
    u8 pad_0x0[0x220];
    UnkObj_71001541a0* field_0x220;
    UnkGfxBuffer252* buffer;  // 0x228
    u8 pad_0x230[0x8];
    UnkDrawInfo_16fd48* drawInfo;  // 0x238
    u8 pad_0x240[0x12c];
    u32 frame;  // 0x36c
    u8 pad_0x370[0x20];
    u32 count;  // 0x390
    u8 pad_0x394[0xc];
    UnkSlot_b0235* slots[2];  // 0x3a0
    u8 pad_0x3b0[0x80];
    void (*update)(UnkEmitter_16fd48* self);  // 0x430
    u8 pad_0x438[0x3];
    bool enabled;  // 0x43b

    void ReleaseSlots() {
        QueueRelease(slots[0]);
        slots[0] = nullptr;
        QueueRelease(slots[1]);
        slots[1] = nullptr;
        field_0x220 = nullptr;
        buffer = nullptr;
    }
};

void fn_710016fd48(UnkEmitter_16fd48* self) {
    UnkSlot_b0235** current = &self->slots[g_unk_716e34c3c8];
    UnkGfxBuffer252* buffer = *current != nullptr ? (*current)->resource : nullptr;
    if (self->count != 0 && self->frame == g_unk_7101a1dbc8) {
        return;
    }
    if (self->count == 0 || !self->enabled) {
        self->frame = 0;
        self->ReleaseSlots();
        return;
    }
    self->frame = g_unk_7101a1dbc8;
    self->update(self);
    u32 count = self->count;
    u32 total = g_unk_716e34c3d8 += count;
    if (total > g_unk_716e34c3dc) {
        g_unk_716e34c3dc = total;
    }
    u32 vertices = count * 4;
    u32 indices = count * 6;
    if (vertices == 0 || indices == 0) {
        self->ReleaseSlots();
        return;
    }
    u32 floats = vertices * 9;
    u32 bytes = floats * sizeof(f32);
    if (bytes > 0x24000 || indices * sizeof(u16) > 0x3000) {
        return;
    }
    bool fresh = false;
    if (*current == nullptr) {
        fresh = true;
        u32 index = g_unk_716e34e428;
        UnkSlot_b0235* slot = g_unk_716e34c420[index];
        slot->slot = index;
        g_unk_716e34e428 = index + 1;
        *current = slot;
        buffer = slot->resource;
    }
    fn_7100161d70(buffer);
    fn_7100161e60(buffer, 0, 0x24, 0, fn_71001622f0(3, 3), g_unk_716e34c3d0, vertices * 12, 0);
    fn_7100161e60(buffer, 2, 0x24, 0xc, fn_71001622f0(2, 3), nullptr, vertices * 8, 0);
    fn_7100161e60(buffer, 5, 0x24, 0x14, fn_71001622f0(4, 3), nullptr, vertices * 16, 0);
    fn_7100161e10((char*)buffer, (char*)(u64)bytes);
    self->buffer = buffer;
    if (fresh) {
        fn_710019ab0c((UnkStruct_710019ab0c*)&self->field_0x220);
    }
    self->field_0x220 = g_unk_716e34c3b8;
    self->drawInfo->indexCount = indices;
    g_unk_716e34c3d0 = (f32*)g_unk_716e34c3d0 + floats;
}
