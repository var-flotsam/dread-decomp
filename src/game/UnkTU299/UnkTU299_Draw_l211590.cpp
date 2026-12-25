// Unit 299: draws an item list's handles through the renderer, as unit 293 does (UnkTU293_Draw_l20e56c.cpp), with
// the shadows of the frame's lights rendered first and the graphics system's shadow scale set afterwards.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/UnkDrawItem_b260.h"
#include "game/UnkDrawParent_b260.h"
#include "game/UnkGlobal_710b372a98.h"
#include "game/UnkItemList_b260.h"
#include "game/UnkTU167.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::global::CRntVector;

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

struct UnkBoundObj_l1ea1e8;

struct UnkDrawer_l211590 {
    u8 pad_0x0[8];
    UnkDrawParent_b260* parent;  // 0x8
    UnkSetup_l20e56c* setup;     // 0x10
    u8 pad_0x18[8];
    UnkRenderer_l20e56c* renderer;  // 0x20
    void** handles;                 // 0x28
    u32 handleCount;                // 0x30
    u8 pad_0x34[0x44];
    CRntVector<UnkBoundObj_l1ea1e8*> kept_lights;  // 0x78
    u8 pad_0xa0[0x78];
    bool shadows;  // 0x118
};
static_assert(__builtin_offsetof(UnkDrawer_l211590, shadows) == 0x118, "layout");

// The graphics system's shadow settings.
struct UnkGfx_l211590 {
    u8 pad_0x0[0x3183654];
    f32 shadow_scale;  // 0x3183654
    u8 pad_0x3183658[0x8];
    bool field_0x3183660;
    u8 pad_0x3183661[0x19];
    bool field_0x318367a;
};
static_assert(__builtin_offsetof(UnkGfx_l211590, field_0x318367a) == 0x318367a, "layout");

struct UnkBinder_l1ea1e8;
struct UnkHandlePool_b0169;
struct UnkObjectSource_l210a04;
struct UnkScene_l210a04;
struct UnkShadows_l210a04;
__attribute__((visibility("hidden"))) extern char g_unk_716e598ed0[];  // the targets kept between frames
__attribute__((visibility("hidden"))) extern f32 g_unk_7101a20088;
void fn_71001e9ffc(UnkHandlePool_b0169* self, bool flag);
void fn_71001ea094(UnkHandlePool_b0169* self);
void fn_71001ea1e8(UnkBinder_l1ea1e8& self, const CRntVector<UnkBoundObj_l1ea1e8*>* objs);
bool fn_7100210a04(UnkShadows_l210a04* self, UnkObjectSource_l210a04* source, UnkScene_l210a04* scene);

struct UnkPoolView_l1ec218;
struct UnkFrustum_ovb0254;
void fn_71001ec218(UnkPoolView_l1ec218* self, UnkFrustum_ovb0254* view);
struct UnkBoxPool_l1ea5f4;
void fn_71001ea5f4(UnkBoxPool_l1ea5f4* self, void* view);

void fn_7100211590(UnkDrawer_l211590* self, UnkItemList_b260* list, UnkEntryPool_l20e56c* entryPool,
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

    fn_71001e9ffc(reinterpret_cast<UnkHandlePool_b0169*>(g_unk_716e598ed0), false);
    if (self->shadows) {
        const bool rendered =
            fn_7100210a04(reinterpret_cast<UnkShadows_l210a04*>(self), reinterpret_cast<UnkObjectSource_l210a04*>(list),
                          reinterpret_cast<UnkScene_l210a04*>(entryPool));
        if (!rendered) {
            self->kept_lights.count = 0;
            fn_71001ea1e8(reinterpret_cast<UnkBinder_l1ea1e8&>(g_unk_716e598ed0), &self->kept_lights);
        }
    }
    if (list) {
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
    fn_71001ea094(reinterpret_cast<UnkHandlePool_b0169*>(g_unk_716e598ed0));

    g_unk_7101a20088 = 0.25f;
    UnkGfx_l211590* gfx = reinterpret_cast<UnkGfx_l211590*>(g_unk_710b372a98);
    if (gfx->field_0x3183660 && !gfx->field_0x318367a)
        g_unk_7101a20088 = 1.0f;
    gfx->shadow_scale = g_unk_7101a20088;
}
