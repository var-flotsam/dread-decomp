// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct Unk0_71010401e0 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void* vf_0x40(u64 size, u32 align, u32 flags);
    virtual void vf_0x48(void* p);
};

// The value of a map node (everything between the key and the list link).
struct Unk3_71010401e0 {
    u8 pad_0x0[0x5d0];
};

struct Unk2_71010401e0 {
    u64 field_0x0;                    // 0x0
    Unk3_71010401e0 field_0x8;    // 0x8
    Unk2_71010401e0* field_0x5d8;  // 0x5d8
};

struct UnkMap_71010401e0 {
    u8 pad_0x0[0x40];
    Unk2_71010401e0* field_0x40;  // 0x40
};

template <typename T>
struct UnkVector_71010401e0 {
    T* field_0x0;                         // 0x0
    u32 field_0x8;                        // 0x8
    u32 field_0xc;                        // 0xc
    u32 field_0x10;                       // 0x10
    u8 pad_0x14[4];
    u32 field_0x18;                       // 0x18
    u8 pad_0x1c[4];
    Unk0_71010401e0* field_0x20;  // 0x20

    // Makes room for n elements.
    void Reserve(int n) {
        while ((int)field_0x8 >= n) {
        }
        if (field_0xc < (u32)n) {
            T* p = static_cast<T*>(field_0x20->vf_0x40(sizeof(T) * (u32)n, 8, field_0x18));
            if (field_0x0) {
                __builtin_memcpy(p, field_0x0, sizeof(T) * field_0x8);
                field_0x20->vf_0x48(field_0x0);
            }
            field_0x0 = p;
            field_0xc = n;
        }
    }

    void PushBack(const T& value) {
        int n = field_0xc;
        if (field_0xc <= field_0x8 && field_0x10 != 0)
            n = (field_0x8 / field_0x10 + 1) * field_0x10;
        Reserve(n);
        field_0x0[field_0x8] = value;
        field_0x8++;
    }
};

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_71010401e0(UnkMap_71010401e0* self, UnkVector_71010401e0<Unk3_71010401e0*>* out) {
    for (Unk2_71010401e0* n = self->field_0x40; n; n = n->field_0x5d8)
        out->PushBack(&n->field_0x8);
}
