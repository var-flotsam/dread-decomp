// Unit 108: erases an 8-byte entry (two words) from an array at an index read through a pointer,
// moving the later entries down one. Names and layouts are placeholders.
#include "types.h"

struct UnkPair108 {
    u32 field_0x0;
    u32 field_0x4;

    UnkPair108& operator=(const UnkPair108& other) {
        field_0x0 = other.field_0x0;
        field_0x4 = other.field_0x4;
        return *this;
    }
};

struct UnkPairArray108 {
    UnkPair108* data;
    u32 count;  // 0x8
};

static inline void Erase(UnkPairArray108* self, u32 index) {
    if (index < self->count) {
        for (u32 i = index; i < self->count - 1; ++i) {
            UnkPair108* src = &self->data[i] + 1;
            *(src - 1) = *src;
        }
        self->count = self->count - 1;
    }
}

void fn_7100121ac4(UnkPairArray108* self, const u32* it) {
    UnkPair108* base = reinterpret_cast<UnkPair108*>(self);
    u64 offset = (u64)*it * sizeof(UnkPair108);
    UnkPair108* p = reinterpret_cast<UnkPair108*>(reinterpret_cast<char*>(base) + offset);
    Erase(self, (u32)(p - base));
}
