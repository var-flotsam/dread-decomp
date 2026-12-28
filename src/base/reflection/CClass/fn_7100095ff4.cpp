// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
#include "base/reflection.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflValue.h"

struct Unk0_7100095ff4 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void* vf_0x40(u64 size, u32 align, u32 flags);
    virtual void vf_0x48(void* ptr);
};

struct Unk1_7100095ff4 {
    base::reflection::UnkReflValue* field_0x0;  // 0x0
    u32 field_0x8;                              // 0x8
    u32 field_0xc;                              // 0xc
    u8 pad_0x10[8];
    u32 field_0x18;  // 0x18
    u8 pad_0x1c[4];
    Unk0_7100095ff4* field_0x20;  // 0x20
};

// Grows the storage to `capacity` elements, moving the existing values into it.
static inline void ReserveReflValues(Unk1_7100095ff4* self, u32 capacity) {
    if (self->field_0xc >= capacity)
        return;
    base::reflection::UnkReflValue* data = static_cast<base::reflection::UnkReflValue*>(
        self->field_0x20->vf_0x40(static_cast<u64>(capacity) * sizeof(base::reflection::UnkReflValue), 8,
                                  self->field_0x18));
    if (self->field_0x0) {
        base::reflection::UnkReflValue* dst = data;
        base::reflection::UnkReflValue* src = self->field_0x0;
        for (u32 i = 0; i < self->field_0x8; ++i) {
            fn_71000a179c(dst, src);
            fn_71000a1c60(src);
            ++dst;
            ++src;
        }
        self->field_0x20->vf_0x48(self->field_0x0);
    }
    self->field_0x0 = data;
    self->field_0xc = capacity;
}

// Resizes a vector of reflected values; the new elements are empty values.
void fn_7100095ff4(Unk1_7100095ff4* self, u32 count) {
    ReserveReflValues(self, count);
    for (u32 i = self->field_0x8; i < count; ++i) {
        base::reflection::UnkReflValue* v = &self->field_0x0[i];
        v->data = nullptr;
        v->type = nullptr;
        v->alloc_flags = 2;
        v->by_reference = 1;
    }
    self->field_0x8 = count;
}
