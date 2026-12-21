// Unit 293: draws an item list through the two renderers of a drawer, with optional pool and cull setup.
// Names and layouts are placeholders.
#include "game/UnkDrawItem_b260.h"
#include "game/UnkDrawParent_b260.h"
#include "game/UnkItemList_b260.h"
#include "game/UnkTU167.h"
#include "game/UnkXformNode.h"
#include "types.h"

struct UnkSetupRenderer_l20e56c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void Prepare();  // vf_0x20
    virtual void Collect(UnkItemList_b260* list, void** out, u32 flag);  // vf_0x28
};

struct UnkDrawRenderer_l20e56c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void Draw(void* first, u64 a, void* b, f32 t, u32 c, u32 d, base::math::Vector3* v);  // vf_0x20
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void SetHandles(void** handles, u32 count);  // vf_0x38
    virtual void SetA(void* p, u32 n);                   // vf_0x40
    virtual void SetB(void* p, u32 n);                   // vf_0x48
    virtual void Finish();                               // vf_0x50
};

struct UnkDrawerSrc_l20e56c {
    u8 pad_0x0[0x5e9ac8];
    void* field_0x5e9ac8;
    u8 pad_0x5e9ad0[0xa8];
    u32 field_0x5e9b78;
};

struct UnkDrawerDst_l20e56c {
    u8 pad_0x0[0xa810];
    u8 block_0xa810[0x1004];
    u32 field_0xb814;
};

struct UnkDrawer_l20e56c {
    u8 pad_0x0[8];
    UnkDrawParent_b260* parent;           // 0x8
    UnkSetupRenderer_l20e56c* setup;      // 0x10
    u8 pad_0x18[8];
    UnkDrawRenderer_l20e56c* renderer;    // 0x20
    void** handles;                       // 0x28
    u32 handleCount;                      // 0x30
};

void fn_71001ec218(UnkDrawerSrc_l20e56c* src, void* first);
void fn_71001ea5f4(UnkDrawerDst_l20e56c* dst, void* first);

void fn_710020e56c(UnkDrawer_l20e56c* self, UnkItemList_b260* list, UnkDrawerSrc_l20e56c* src,
                   UnkDrawerDst_l20e56c* dst, u64 a4, void* a5, bool flag_a, bool flag_b, bool flag_c, bool flag_d,
                   const base::math::Vector3* vec, f32 t) {
    void* first = self->parent->field_0x108;
    self->handleCount = 0;
    if (list && flag_a) {
        self->setup->Prepare();
        self->setup->Collect(list, (void**)&self->handles, flag_b);
    }
    void* srcBlock;
    u32 srcCount = 0;
    if (src) {
        if (flag_a)
            fn_71001ec218(src, first);
        srcBlock = src->field_0x5e9ac8;
        srcCount = src->field_0x5e9b78;
    }
    void* dstBlock = nullptr;
    u32 dstCount;
    if (dst) {
        if (flag_a)
            fn_71001ea5f4(dst, first);
        dstBlock = dst->block_0xa810;
        dstCount = dst->field_0xb814;
    }
    if (!list)
        return;
    u32 fc = flag_c;
    u32 fd = flag_d;
    const base::math::Vector3* pv = vec;
    if (flag_a) {
        self->renderer->SetHandles(self->handles, self->handleCount);
        self->renderer->SetA(srcBlock, srcCount);
        self->renderer->SetB(dstBlock, dstCount);
        base::math::Vector3 v = *pv;
        self->renderer->Draw(first, a4, a5, t, fc, fd, &v);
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
        self->renderer->SetA(srcBlock, srcCount);
        base::math::Vector3 v = *pv;
        self->renderer->Draw(first, a4, a5, t, fc, fd, &v);
    }
    self->renderer->Finish();
}
