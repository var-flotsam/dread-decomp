// Unit 248: copies a looked-up array of f32 values out of the model at 0x78 into a caller buffer.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <cstring>

#include "game/UnkTU211.h"
#include "types.h"

struct UnkKeyInfo248 {
    u8 pad_0x0[0x30];
    s64 field_0x30;
};

struct UnkKey248 {
    UnkKeyInfo248* info;
};

struct UnkObject248_l1bc6e4 {
    u8 pad_0x0[0x78];
    char* model;
};

static inline bool CanCopy(const s64& hash, const f32* out) { return out && hash != -1; }

bool fn_71001bc6e4(UnkObject248_l1bc6e4* self, UnkKey248* key, s32 count, f32* out) {
    if (!CanCopy(key->info->field_0x30, out))
        return false;
    const void* values = reinterpret_cast<const void*>(fn_710019190c(self->model, reinterpret_cast<char*>(key)));
    if (!values)
        return false;
    std::memcpy(out, values, count * sizeof(f32));
    return true;
}
