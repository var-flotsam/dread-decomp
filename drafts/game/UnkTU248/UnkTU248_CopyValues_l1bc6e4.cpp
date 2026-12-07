// Unit 248: copies a looked-up array of f32 values out of the model at 0x78 into a caller buffer.
// Names and layouts are placeholders.
#include "types.h"

u64 fn_710019190c(char* p0, char* p1);
void* memcpy(void* dst, const void* src, u64 n);

struct UnkKeyInfo248 {
    u8 pad_0x0[0x30];
    s64 field_0x30;
};

struct UnkKey248 {
    UnkKeyInfo248* info;
};

struct UnkObject248 {
    u8 pad_0x0[0x78];
    char* model;
};

bool fn_71001bc6e4(UnkObject248* self, UnkKey248* key, s32 count, f32* out) {
    void* values = nullptr;
    if (out && key->info->field_0x30 != -1)
        values = (void*)fn_710019190c(self->model, (char*)key);
    if (values)
        memcpy(out, values, (s64)count * 4);
    return values != nullptr;
}
