// From unit 1728 of tools/tu_map.py (0x7100b892d4-0x7100b8bb94, no class hint): an array of 12-byte
// keys (two words and a value that defaults to 30) read from a file. Holds fn_7100b8948c.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CRntFile.h"
#include "types.h"

struct UnkKey12 {
    u32 field_0x0 = 0;
    u32 field_0x4 = 0;
    f32 field_0x8 = 30.0f;
};
static_assert(sizeof(UnkKey12) == 0xc, "UnkKey12 placeholder layout");

struct UnkKey12Array : base::global::CRntVector<UnkKey12> {
    // Grows the array to exactly n elements' room, copying the old ones over.
    void Grow(u32 n) {
        auto* p = static_cast<UnkKey12*>(allocator->Allocate((u64)n * sizeof(UnkKey12), 8, flags));
        if (data) {
            UnkKey12* dst = p;
            const UnkKey12* src = data;
            for (u32 i = 0; i < count; ++i)
                __builtin_memcpy(dst++, src++, sizeof(UnkKey12));
            allocator->Free(data);
        }
        data = p;
        capacity = n;
    }
};

// Reads the key count, then each key's 12 bytes into a new default key at the end.
void fn_7100b8948c(UnkKey12Array* self, base::global::CRntFile* file) {
    u32 n;
    CRntFile_Read(file, &n, 4, 1);
    u32 want = n;
    if (self->capacity < want)
        self->Grow(want);
    for (u32 i = 0; i < n; ++i) {
        u32 c = self->count + 1;
        if (self->capacity < c)
            self->Grow(c);
        for (u32 k = self->count; k < c; ++k)
            new (&self->data[k]) UnkKey12();
        self->count = c;
        // The last key (the array's back(), which allows for an empty array).
        UnkKey12* end = self->data + self->count;
        CRntFile_Read(file, self->count == 0 ? end : end - 1, sizeof(UnkKey12), 1);
    }
}
