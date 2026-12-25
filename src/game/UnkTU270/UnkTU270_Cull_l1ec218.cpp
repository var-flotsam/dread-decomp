// Unit 270: the pool's per-view pass: rebuilds the box tree when it changed, lists the entries seen from the view,
// tells the seen objects (scaled by the frame time) and sorts the seen entries.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkNoArg.h"
#include "base/global/CRntVector.h"
#include "game/GetScaledBoneChainMatrixById.h"
#include "game/UnkGlobal_710b372a98.h"
#include "game/UnkTU0.h"
#include "game/UnkTU302.h"
#include "types.h"

struct UnkPool_ovb0254;
struct UnkPoolEntry_ovb0254;
struct UnkFrustum_ovb0254;
struct UnkKeyed_ovb0254;
struct UnkSlots;
struct UnkTree_l1ec378;
struct UnkTreeEntry_l1ec378;

void fn_71001ec09c(UnkPool_ovb0254* self, UnkFrustum_ovb0254* view, UnkPoolEntry_ovb0254** out1, UnkNoArg, void** out2, UnkNoArg,
                   u32* count1, u32* count2);
void fn_71001ea860(s32 left, s32 right, UnkKeyed_ovb0254** items);
void fn_71001ec378(UnkTree_l1ec378* self, UnkTreeEntry_l1ec378** entries, u32 count, u64* scratch, u32 depth);

constexpr u32 kPoolSize_l1ec218 = 25000;

// The pool as the cull reads it.
struct UnkPoolView_l1ec218 {
    u8 pad_0x0[0x588048];
    UnkTreeEntry_l1ec378* tableA[kPoolSize_l1ec218];  // 0x588048
    UnkTreeEntry_l1ec378* tableB[kPoolSize_l1ec218];  // 0x5b8d88
    UnkPoolEntry_ovb0254** seen;                      // 0x5e9ac8
    void* seenObjects[20];                            // 0x5e9ad0
    u32 seenObjectCount;                              // 0x5e9b70
    u32 slotCount;                                    // 0x5e9b74
    u32 seenCount;                                    // 0x5e9b78
    u32 countA;                                       // 0x5e9b7c
    u32 countB;                                       // 0x5e9b80
    bool disabled;                                    // 0x5e9b84
    bool useTables;                                   // 0x5e9b85
    bool enabled;                                     // 0x5e9b86
    u8 changed;                                       // 0x5e9b87
    base::global::CRntVector<UnkTreeNode_l1eaca8> tree;  // 0x5e9b88
};
static_assert(__builtin_offsetof(UnkPoolView_l1ec218, seen) == 0x5e9ac8, "pool layout");
static_assert(__builtin_offsetof(UnkPoolView_l1ec218, tree) == 0x5e9b88, "pool layout");

void fn_71001ebe80(UnkPool_ovb0254* self, UnkFrustum_ovb0254* view, UnkPoolEntry_ovb0254** out1, u32 capacity,
                   void** out2, UnkNoArg, u32* count1, u32* count2);

// The frame timer's frame length and the global time scale.
struct UnkFrameTimer_l1ec218 {
    u8 pad_0x0[0x30];
    f32 frameTime;  // 0x30
};
struct UnkTimeScale_l1ec218 {
    u8 pad_0x0[0x38];
    f32 scale;  // 0x38
};

void fn_71001ec218(UnkPoolView_l1ec218* self, UnkFrustum_ovb0254* view) {
    if (self->disabled)
        return;
    self->seenCount = 0;
    self->seenObjectCount = 0;
    if (!self->enabled)
        return;
    if (self->changed) {
        fn_710021273c(&self->tree);
        u64 scratch;
        fn_71001ec378(reinterpret_cast<UnkTree_l1ec378*>(&self->tree), self->tableA, self->countA,
                      &scratch, 8);
        self->changed = 0;
    }
    if (self->useTables) {
        fn_71001ec09c(reinterpret_cast<UnkPool_ovb0254*>(self), view, self->seen, UnkNoArg(), self->seenObjects, UnkNoArg(),
                      &self->seenCount, &self->seenObjectCount);
    } else {
        fn_71001ebe80(reinterpret_cast<UnkPool_ovb0254*>(self), view, self->seen, kPoolSize_l1ec218, self->seenObjects, UnkNoArg(), &self->seenCount,
                      &self->seenObjectCount);
    }
    u32 n = self->seenObjectCount;
    if (n != 0) {
        f32 dt = reinterpret_cast<UnkFrameTimer_l1ec218*>(g_unk_7101d47328)->frameTime *
                 reinterpret_cast<UnkTimeScale_l1ec218*>(g_unk_710b372a98)->scale;
        u32 left = n;
        for (u32 i = 0; left != 0; ++i, --left)
            fn_71001c31f0(static_cast<UnkSlots*>(self->seenObjects[i]), 1, dt);
    }
    fn_71001ea860(0, self->seenCount - 1, reinterpret_cast<UnkKeyed_ovb0254**>(self->seen));
}
