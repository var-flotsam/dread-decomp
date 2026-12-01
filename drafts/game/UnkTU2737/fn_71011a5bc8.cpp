#include "types.h"
#include "base/global/CRntString.h"

struct UnkScheduler_b0253;
struct UnkTimed_b0253;

void fn_71011a5958(UnkScheduler_b0253* self, UnkTimed_b0253* object);

struct UnkTimed_71011a5bc8 {
    u32 field_0x0;  // 0x0
};

struct Unk0_71011a5bc8 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48(void* node);
};

struct Unk2_71011a5bc8 {
    UnkTimed_71011a5bc8* field_0x0;  // 0x0
    Unk2_71011a5bc8* field_0x8;   // 0x8
};

struct UnkList_71011a5bc8 {
    u8 pad_0x0[0x8];
    s32 field_0x8;  // 0x8
    u8 pad_0xc[0x4];
    Unk2_71011a5bc8* field_0x10;       // 0x10
    Unk2_71011a5bc8* field_0x18;       // 0x18
    Unk0_71011a5bc8* field_0x20;  // 0x20
    u8 pad_0x28[0x8];

    // Unlinks a node (found from the head) and frees it; returns the node after it, or null
    // when the node is not in the list.
    Unk2_71011a5bc8* Erase(Unk2_71011a5bc8* node) {
        Unk2_71011a5bc8* last = nullptr;
        Unk2_71011a5bc8* it = field_0x10;
        while (it) {
            Unk2_71011a5bc8* prev = last;
            last = it;
            it = it->field_0x8;
            if (last == node) {
                if (prev) {
                    prev->field_0x8 = it;
                    if (field_0x18 == node)
                        field_0x18 = prev;
                } else {
                    field_0x10 = it;
                }
                if (--field_0x8 == 0) {
                    field_0x10 = nullptr;
                    field_0x18 = nullptr;
                }
                field_0x20->vf_0x48(node);
                return it;
            }
        }
        return it;
    }
};

struct UnkScheduler_71011a5bc8 {
    UnkList_71011a5bc8 field_0x0;   // 0x0
    UnkList_71011a5bc8 field_0x30;  // 0x30
};

// Finishes every object with the given id, then drops those still waiting from the waiting list.
void fn_71011a5bc8(UnkScheduler_71011a5bc8* self, u32 id) {
    for (Unk2_71011a5bc8* n = self->field_0x0.field_0x10; n; n = n->field_0x8) {
        if (n->field_0x0->field_0x0 == id)
            fn_71011a5958(reinterpret_cast<UnkScheduler_b0253*>(self), reinterpret_cast<UnkTimed_b0253*>(n->field_0x0));
    }
    for (Unk2_71011a5bc8* n = self->field_0x30.field_0x10; n;)
        n = n->field_0x0->field_0x0 == id ? self->field_0x30.Erase(n) : n->field_0x8;
}
