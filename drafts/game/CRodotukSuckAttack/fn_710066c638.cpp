#include "types.h"

struct Unk4_710066c638 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    s32 field_0x8;    // 0x8
    void* field_0x10; // 0x10
};

struct Unk5_710066c638 {
    Unk4_710066c638* field_0x0; // 0x0

    void* get() const { return field_0x0 ? field_0x0->field_0x10 : nullptr; }

    bool operator==(const Unk5_710066c638& other) const { return get() == other.get(); }

    ~Unk5_710066c638() {
        if (auto* held = field_0x0; held && --held->field_0x8 == 0)
            held->vf_0x10();
    }
};

struct Unk3_710066c638 {
    Unk5_710066c638 field_0x0;      // 0x0
    Unk3_710066c638* field_0x8; // 0x8
};

struct Unk0_710066c638 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48(void* ptr);
};

struct Unk2_710066c638 {
    u32 field_0x0;                       // 0x0
    Unk3_710066c638* field_0x8;    // 0x8
    Unk3_710066c638* field_0x10;   // 0x10
    Unk0_710066c638* field_0x18; // 0x18

    Unk3_710066c638* find(const Unk5_710066c638& ref) const {
        for (Unk3_710066c638* n = field_0x8; n; n = n->field_0x8) {
            if (n->field_0x0 == ref)
                return n;
        }
        return nullptr;
    }

    void erase(Unk3_710066c638* node) {
        Unk3_710066c638* prev = nullptr;
        for (Unk3_710066c638* cur = field_0x8; cur; prev = cur, cur = cur->field_0x8) {
            if (cur == node) {
                if (prev) {
                    prev->field_0x8 = cur->field_0x8;
                    if (field_0x10 == node)
                        field_0x10 = prev;
                } else {
                    field_0x8 = cur->field_0x8;
                }
                if (--field_0x0 == 0) {
                    field_0x8 = nullptr;
                    field_0x10 = nullptr;
                }
                node->field_0x0.~Unk5_710066c638();
                field_0x18->vf_0x48(node);
                return;
            }
        }
    }
};

struct UnkOwner_710066c638 {
    void** vtable;                   // 0x0
    Unk2_710066c638 field_0x8; // 0x8
};

// Removes the first node whose reference points at the same target as ref.
void fn_710066c638(UnkOwner_710066c638* self, const Unk5_710066c638& ref) {
    Unk3_710066c638* node = self->field_0x8.find(ref);
    if (node)
        self->field_0x8.erase(node);
}
