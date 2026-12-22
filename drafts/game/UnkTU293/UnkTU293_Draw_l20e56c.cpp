// Unit 293: draws an item list's handles through the renderer, either the handles collected by the setup object
// or ones gathered here, then finishes the renderer. Names and layouts are placeholders.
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
    virtual void Prepare();                                                  // vf_0x20
    virtual void Collect(UnkItemList_b260* list, void*** out, bool flag);    // vf_0x28
};

struct UnkRenderer_l20e56c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void Draw(void* first, u64 a, void* b, f32 t, bool c, bool d, base::math::Vector3 v);  // vf_0x20
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void SetHandles(void** handles, u32 count);  // vf_0x38
    virtual void SetSource(void* data, u32 count);       // vf_0x40
    virtual void SetTarget(void* data, u32 count);       // vf_0x48
    virtual void Finish();                               // vf_0x50
};

struct UnkSourceBlock_l20e56c {
    void* data;
    u8 pad_0x8[0xa8];
    u32 count;  // 0xb0
};

struct UnkSource_l20e56c {
    u8 pad_0x0[0x5e9ac8];
    UnkSourceBlock_l20e56c block;  // 0x5e9ac8
};

struct UnkTargetBlock_l20e56c {
    u8 data[0x1004];
};

struct UnkTarget_l20e56c {
    u8 pad_0x0[0xa810];
    UnkTargetBlock_l20e56c block;  // 0xa810
    u32 count;                     // 0xb814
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

void fn_71001ec218(UnkSource_l20e56c* source, void* first);
void fn_71001ea5f4(UnkTarget_l20e56c* target, void* first);

void fn_710020e56c(UnkDrawer_l20e56c* self, UnkItemList_b260* list, UnkSource_l20e56c* source,
                   UnkTarget_l20e56c* target, u64 a4, void* a5, bool flag_a, bool flag_b, bool flag_c, bool flag_d,
                   const base::math::Vector3* vec, f32 t) {
    void* first = self->parent->field_0x108;
    self->handleCount = 0;
    if (list && flag_a) {
        void**& collected = self->handles;
        self->setup->Prepare();
        self->setup->Collect(list, &collected, flag_b);
    }
    u32 sourceCount = 0;
    void* sourceData = nullptr;
    if (source) {
        UnkSourceBlock_l20e56c& block = source->block;
        if (flag_a)
            fn_71001ec218(source, first);
        sourceData = block.data;
        sourceCount = block.count;
    }
    void* targetData = nullptr;
    u32 targetCount = 0;
    if (target) {
        if (flag_a)
            fn_71001ea5f4(target, first);
        targetData = &target->block;
        targetCount = target->count;
    }
    if (list) {
        if (flag_a) {
            self->renderer->SetHandles(self->handles, self->handleCount);
            self->renderer->SetSource(sourceData, sourceCount);
            self->renderer->SetTarget(targetData, targetCount);
            self->renderer->Draw(first, a4, a5, t, flag_c, flag_d, *vec);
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
            self->renderer->SetSource(sourceData, sourceCount);
            self->renderer->Draw(first, a4, a5, t, flag_c, flag_d, *vec);
        }
        self->renderer->Finish();
    }
}
