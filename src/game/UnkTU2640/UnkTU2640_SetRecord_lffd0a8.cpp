// Unit 2640: the "set by copy at index" slot of an array of 0x50-byte records (a word, an array of file-path
// records and a block of settings). An index past the end of a growable array grows it first.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "../UnkUnit2601/UnkUnit2601_VecCopy_b56.h"
#include "base/global/CRntVector.h"
#include "game/UnkRecord50Array.h"
#include "game/UnkTU2640.h"
#include "types.h"

// The block of settings after the path records, copied as one 0x1d-byte run.
struct __attribute__((packed)) UnkSettings_lffd0a8 {
    u64 field_0x0 = 0;
    f32 field_0x8 = 1.0f;
    f32 field_0xc = 1.0f;
    u64 field_0x10 = 0;
    u32 field_0x18;
    bool field_0x1c = false;
};

struct UnkRecord50_lffd0a8 {
    u32 field_0x0;
    base::global::CRntVector<UnkPathRecord18_b56> records{0xf};
    UnkSettings_lffd0a8 settings;

    UnkRecord50_lffd0a8& operator=(const UnkRecord50_lffd0a8& other) {
        field_0x0 = other.field_0x0;
        fn_7100ffbad8(reinterpret_cast<UnkPartFfca00*>(&records), reinterpret_cast<const UnkPartFfca00*>(&other.records));
        settings = other.settings;
        return *this;
    }
};
static_assert(sizeof(UnkRecord50_lffd0a8) == 0x50);

struct UnkRecord50Array_lffd0a8;  // a UnkRecord50Array

static inline void Grow_lffd0a8(UnkRecord50Array<UnkRecord50_lffd0a8>* self, u32 index) {
    u32 capacity = self->capacity;
    if (capacity <= index && self->step != 0)
        capacity = (index / self->step + 1) * self->step;
    fn_7100f85d24(reinterpret_cast<UnkRecord50Vec_b56*>(self), capacity);
    u32 n = index + 1;
    fn_7100f85d24(reinterpret_cast<UnkRecord50Vec_b56*>(self), n);
    for (u32 i = self->count; i < n; ++i)
        new (&self->data[i]) UnkRecord50_lffd0a8();
    self->count = n;
}

void fn_7100ffd0a8(UnkRecord50Array_lffd0a8* array, const u32* index, const UnkRecord50_lffd0a8* value) {
    auto* self = reinterpret_cast<UnkRecord50Array<UnkRecord50_lffd0a8>*>(array);
    u32 i = *index;
    if (self->autoGrow && self->count <= i)
        Grow_lffd0a8(self, i);
    self->data[i] = *value;
}
