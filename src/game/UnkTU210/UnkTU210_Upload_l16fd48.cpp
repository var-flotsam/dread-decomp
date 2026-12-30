// A unit with no known name (unit 210): once per frame, fills the emitter's vertex buffer for its particles
// from the frame's shared vertex block, or returns its slots when it has none.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkSlot_b0235.h"
#include "game/UnkTU182.h"
#include "game/UnkTU210.h"
#include "game/UnkTU221.h"
#include "types.h"

struct UnkObj_71001541a0;

extern u32 g_unk_7101a1dbc8;
extern u32 g_unk_716e34c3dc;
extern UnkObj_71001541a0* g_unk_716e34c3b8;

void fn_7100161e10(UnkGfxBuffer252* buffer, u32 size);

struct UnkDrawInfo_16fd48 {
    u8 pad_0x0[0xc];
    u32 indexCount;  // 0xc
};

struct UnkDrawable_16fd48 {
    UnkObj_71001541a0* indexBuffer;  // 0x0
    UnkGfxBuffer252* buffer;         // 0x8
    u32 mask;                        // 0x10
    UnkDrawInfo_16fd48* drawInfo;    // 0x18
};

static inline void QueueRelease(UnkSlot_b0235* slot) {
    if (slot != nullptr) {
        const u32 queued = g_unk_716e352430;
        g_unk_716e34e430[queued] = slot;
        g_unk_716e352430 = queued + 1;
    }
}

struct UnkEmitter_16fd48 {
    u8 pad_0x0[0x220];
    UnkDrawable_16fd48 drawable;  // 0x220
    u8 pad_0x240[0x12c];
    u32 frame;  // 0x36c
    u8 pad_0x370[0x20];
    u32 count;  // 0x390
    u8 pad_0x394[0xc];
    UnkSlot_b0235* slots[2];  // 0x3a0
    u8 pad_0x3b0[0x80];
    void (*update)(UnkEmitter_16fd48* self, const void* matrix);  // 0x430
    u8 pad_0x438[0x3];
    bool enabled;  // 0x43b

    void ReleaseSlots() {
        QueueRelease(slots[0]);
        slots[0] = nullptr;
        QueueRelease(slots[1]);
        slots[1] = nullptr;
        drawable.indexBuffer = nullptr;
        drawable.buffer = nullptr;
    }
};

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_710016fd48(UnkEmitter_16fd48* self, const void* matrix) {
    UnkSlot_b0235*& current = self->slots[g_unk_716e34c3c8];
    UnkGfxBuffer252* buffer = current != nullptr ? current->resource : nullptr;
    if (self->count != 0) {
        if (self->frame == g_unk_7101a1dbc8) {
            return;
        }
        if (self->enabled) {
            self->frame = g_unk_7101a1dbc8;
            self->update(self, matrix);
            const u32 count = self->count;
            g_unk_716e34c3d8 += count;
            if (g_unk_716e34c3d8 > g_unk_716e34c3dc) {
                g_unk_716e34c3dc = g_unk_716e34c3d8;
            }
            const u32 vertices = count * 4;
            const u32 indices = count * 6;
            const u32 vertexFloats = vertices * 9;
            const u32 bytes = vertexFloats * 4;
            if (vertices == 0 || indices == 0) {
                self->ReleaseSlots();
                return;
            }
            if (bytes > 0x24000 || indices * 2 > 0x3000) {
                return;
            }
            const u64 floats = vertexFloats;
            bool fresh = false;
            if (current == nullptr) {
                fresh = true;
                const u32 top = g_unk_716e34e428;
                UnkSlot_b0235* slot = g_unk_716e34c420[top];
                slot->slot = top;
                g_unk_716e34e428 = top + 1;
                current = slot;
                buffer = slot->resource;
            }
            fn_7100161d70(buffer);
            const u32 positionBytes = vertices * 12;
            const u32 uvBytes = vertices * 8;
            const u32 colorBytes = vertices * 16;
            fn_7100161e60(buffer, 0, 0x24, 0, fn_71001622f0(3, 3), g_unk_716e34c3d0, positionBytes, 0);
            fn_7100161e60(buffer, 2, 0x24, 0xc, fn_71001622f0(2, 3), nullptr, uvBytes, 0);
            fn_7100161e60(buffer, 5, 0x24, 0x14, fn_71001622f0(4, 3), nullptr, colorBytes, 0);
            fn_7100161e10(buffer, bytes);
            self->drawable.buffer = buffer;
            if (fresh) {
                fn_710019ab0c(reinterpret_cast<UnkStruct_710019ab0c*>(&self->drawable));
            }
            self->drawable.indexBuffer = g_unk_716e34c3b8;
            self->drawable.drawInfo->indexCount = indices;
            g_unk_716e34c3d0 = static_cast<f32*>(g_unk_716e34c3d0) + floats;
            return;
        }
    }
    self->frame = 0;
    self->ReleaseSlots();
}
