// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkHandler_7100d35be4;

struct Unk1_7100d35be4 {
    UnkHandler_7100d35be4* handler;   // 0x0
    u32 mask;                         // 0x8
    Unk1_7100d35be4* next;  // 0x10
};

struct Unk2_7100d35be4 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48(Unk1_7100d35be4* node);
};

struct Unk0_7100d35be4 {
    u8 pad_0x0[0xf8];
    u32 field_0xf8;                            // 0xf8
    Unk1_7100d35be4* head;           // 0x100
    Unk1_7100d35be4* field_0x108;    // 0x108
    Unk2_7100d35be4* field_0x110;  // 0x110
    u8 pad_0x118[0x8];
    bool busy;                                 // 0x120

    s32 IndexOf(UnkHandler_7100d35be4* handler_, u32 mask_) const {
        u32 index = 0;
        Unk1_7100d35be4* node = head;
        while (node) {
            if (node->handler == handler_ && node->mask == mask_)
                return index;
            node = node->next;
            ++index;
        }
        return -1;
    }

    Unk1_7100d35be4* Find(UnkHandler_7100d35be4* handler_, u32 mask_) const {
        Unk1_7100d35be4* node = head;
        while (node) {
            if (node->handler == handler_ && node->mask == mask_)
                return node;
            node = node->next;
        }
        return nullptr;
    }

    void Remove(Unk1_7100d35be4* target) {
        if (!target)
            return;
        Unk1_7100d35be4* prev = nullptr;
        Unk1_7100d35be4* node = head;
        while (node) {
            Unk1_7100d35be4* next = node->next;
            if (node == target) {
                if (!prev) {
                    head = next;
                } else {
                    prev->next = next;
                    if (target == field_0x108)
                        field_0x108 = prev;
                }
                field_0xf8--;
                if (field_0xf8 == 0) {
                    head = nullptr;
                    field_0x108 = nullptr;
                }
                field_0x110->vf_0x48(target);
                return;
            }
            prev = node;
            node = next;
        }
    }
};

// Removes the handler registered with this mask, unless a dispatch is running.
void fn_7100d35be4(Unk0_7100d35be4* self, u32 mask, UnkHandler_7100d35be4* handler) {
    if (self->busy)
        return;
    s32 index = self->IndexOf(handler, mask);
    if (index >= 0) {
        Unk1_7100d35be4* node = self->Find(handler, mask);
        if (node)
            self->Remove(node);
    }
}
