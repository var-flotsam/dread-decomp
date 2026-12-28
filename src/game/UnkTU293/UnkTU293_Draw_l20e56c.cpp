// Unit 293: draws an item list's handles through the renderer, either the handles collected by the setup object
// or ones gathered here, with the entries two pools see from the view, then finishes the renderer.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkDrawItem_b260.h"
#include "game/UnkDrawParent_b260.h"
#include "game/UnkItemList_b260.h"
#include "game/UnkTU167.h"
#include "game/UnkXformNode.h"
#include "types.h"

struct UnkSetup_l20e56c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void Prepare(UnkDrawParent_b260* parent);                      // vf_0x20
    virtual void Collect(UnkItemList_b260* list, void*** out, bool flag);  // vf_0x28
};

struct UnkRenderer_l20e56c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void Draw(void* view, u64 a, void* b, f32 t, bool c, bool d, base::math::Vector3 v);  // vf_0x20
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void SetHandles(void** handles, u32 count);  // vf_0x38
    virtual void SetEntries(void* entries, u32 count);   // vf_0x40
    virtual void SetBoxes(void* boxes, u32 count);       // vf_0x48
    virtual void Finish();                               // vf_0x50
};

// The pool of placed entries (src/game/UnkTU270/UnkTU270_Cull_l1ec218.cpp) as far as read here.
struct UnkEntryPool_l20e56c {
    u8 pad_0x0[0x5e9ac8];
    void* seen;  // 0x5e9ac8: the entries seen from the view
    u8 pad_0x5e9ad0[0xa8];
    u32 seenCount;  // 0x5e9b78
};

struct UnkBoxPool_l20e56c {
    u8 pad_0x0[0xa810];
    u8 seen[0x1004];  // 0xa810
    u32 seenCount;    // 0xb814
};

struct UnkDrawer_l20e56c {
    u8 pad_0x0[8];
    UnkDrawParent_b260* parent;  // 0x8
    UnkSetup_l20e56c* setup;     // 0x10
    u8 pad_0x18[8];
    UnkRenderer_l20e56c* renderer;  // 0x20
    void** handles;                 // 0x28
    u32 handleCount;                // 0x30
};

struct UnkPoolView_l1ec218;
struct UnkFrustum_ovb0254;
void fn_71001ec218(UnkPoolView_l1ec218* self, UnkFrustum_ovb0254* view);
struct UnkBoxPool_l1ea5f4;
void fn_71001ea5f4(UnkBoxPool_l1ea5f4* self, void* view);

void fn_710020e56c(UnkDrawer_l20e56c* self, UnkItemList_b260* list, UnkEntryPool_l20e56c* entryPool,
                   UnkBoxPool_l20e56c* boxPool, u64 a4, void* a5, bool collect, bool flag_b, bool flag_c, bool flag_d,
                   const base::math::Vector3* position, f32 t) {
    UnkDrawParent_b260* parent = self->parent;
    void* view = parent->field_0x108;
    self->handleCount = 0;
    if (list && collect) {
        void**& collected = self->handles;
        self->setup->Prepare(parent);
        self->setup->Collect(list, &collected, flag_b);
    }

    void* entries = nullptr;
    u32 entryCount = 0;
    if (entryPool) {
        if (collect)
            fn_71001ec218(reinterpret_cast<UnkPoolView_l1ec218*>(entryPool), static_cast<UnkFrustum_ovb0254*>(view));
        entries = entryPool->seen;
        entryCount = entryPool->seenCount;
    }
    void* boxes = nullptr;
    u32 boxCount = 0;
    if (boxPool) {
        if (collect)
            fn_71001ea5f4(reinterpret_cast<UnkBoxPool_l1ea5f4*>(boxPool), view);
        boxes = boxPool->seen;
        boxCount = boxPool->seenCount;
    }
    if (!list)
        return;

    if (collect) {
        self->renderer->SetHandles(self->handles, self->handleCount);
        self->renderer->SetEntries(entries, entryCount);
        self->renderer->SetBoxes(boxes, boxCount);
        self->renderer->Draw(view, a4, a5, t, flag_c, flag_d, *position);
    } else {
        u32 zero = 0;
        void** handles = fn_7100150b50(&zero);
        u32 n = 0;
        UnkDrawItem_b260** items = list->GetItems(&n);
        u64 i = 0;
        if (n) {
            do {
                UnkDrawItem_b260* item = items[i];
                item->Prepare(1);
                handles[i] = item->GetHandle();
                ++i;
            } while (i < n);
        }
        self->renderer->SetHandles(handles, (u32)i);
        self->renderer->SetEntries(entries, entryCount);
        self->renderer->Draw(view, a4, a5, t, flag_c, flag_d, *position);
    }
    self->renderer->Finish();
}
