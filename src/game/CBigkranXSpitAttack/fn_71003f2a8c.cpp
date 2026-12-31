// Two functions that fill a list of 64-bit name hashes by the height difference between two
// positions (fn_71003f2a8c, and fn_71006c26fc with one more hash). Names and layouts are
// placeholders; the hashes are kept as numbers.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "types.h"

namespace unk_hash_list {

struct UnkHash {
    u64 value;

    UnkHash(u64 value) : value(value) {}
    UnkHash(const UnkHash& other) : value(other.value) {}
};

struct UnkPos {
    float x;
    float y;
    float z;
};

struct UnkHashList : base::global::CRntVector<UnkHash> {
    void PushBack(const UnkHash& value) {
        const u32 n = count;
        u32 new_capacity = capacity;
        if (new_capacity <= n && step != 0)
            new_capacity = GrownCapacity(n);
        if ((s32)n < (s32)new_capacity) {
            Reserve(new_capacity);
        } else {
            for (;;) {
            }
        }
        new (&data[count]) UnkHash(value);
        ++count;
    }
};

}  // namespace unk_hash_list

using unk_hash_list::UnkHashList;
using unk_hash_list::UnkPos;

// The list is taken by reference: only then may the step be loaded before the first push's
// capacity test (the original selects the step when the capacity is 0).
void fn_71003f2a8c(void* self, UnkHashList& out, const UnkPos& from, const UnkPos& to) {
    out.count = 0;
    float dy = to.y - from.y;
    if (dy > 300.0f) {
        out.PushBack(0x40de2a8e03ac9d5bull);
        out.PushBack(0xe82f1dbb74c4a315ull);
        out.PushBack(0xc0aa43d5214c1213ull);
        return;
    }
    if (dy < 300.0f) {
        out.PushBack(0x6595c9ab2f29a628ull);
        out.PushBack(0xe82f1dbb74c4a315ull);
        out.PushBack(0x40de2a8e03ac9d5bull);
        out.PushBack(0xc0aa43d5214c1213ull);
        return;
    }
    out.PushBack(0xe82f1dbb74c4a315ull);
    out.PushBack(0x40de2a8e03ac9d5bull);
    out.PushBack(0x6595c9ab2f29a628ull);
    out.PushBack(0xc0aa43d5214c1213ull);
}

void fn_71006c26fc(void* self, UnkHashList& out, const UnkPos& from, const UnkPos& to) {
    out.count = 0;
    float dy = to.y - from.y;
    if (dy > 300.0f) {
        out.PushBack(0x40de2a8e03ac9d5bull);
        out.PushBack(0xe82f1dbb74c4a315ull);
        out.PushBack(0x171a1c3aacbbb314ull);
        out.PushBack(0xc0aa43d5214c1213ull);
        return;
    }
    if (dy < 300.0f) {
        out.PushBack(0x6595c9ab2f29a628ull);
        out.PushBack(0xe82f1dbb74c4a315ull);
        out.PushBack(0x40de2a8e03ac9d5bull);
        out.PushBack(0x171a1c3aacbbb314ull);
        out.PushBack(0xc0aa43d5214c1213ull);
        return;
    }
    out.PushBack(0xe82f1dbb74c4a315ull);
    out.PushBack(0x40de2a8e03ac9d5bull);
    out.PushBack(0x6595c9ab2f29a628ull);
    out.PushBack(0x171a1c3aacbbb314ull);
    out.PushBack(0xc0aa43d5214c1213ull);
}
