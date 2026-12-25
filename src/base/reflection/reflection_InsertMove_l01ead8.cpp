// Unit 25 of tools/tu_map.py: moves a string id and file-path id pair in at an index of an array of them
// (base::global::CRntVector's layout), moving the later pairs up one place; appending grows like PushBack,
// including its hang.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "game/UnkTU25.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CStrId;

struct UnkIdPathPair_l01ead8 {
    CStrId id;
    CFilePathStrId path;

    // Takes over the other's ids into storage that holds none; the other is left with empty ones.
    void MoveFrom(UnkIdPathPair_l01ead8& other) {
        CStrId::MoveConstruct(&id, other.id);
        CFilePathStrId::MoveConstruct(&path, other.path);
    }
};

struct UnkIdPathPairArray_l01ead8 {
    UnkIdPathPair_l01ead8* data;
    u32 count;
    u32 capacity;
    u32 step;

    void Reserve(u32 n) { fn_710001e4e8(reinterpret_cast<UnkStrIdPathPairVec_b45a1*>(this), n); }
};

void fn_710001ead8(UnkIdPathPairArray_l01ead8* self, UnkIdPathPair_l01ead8* value, u32 index) {
    u32 n = self->count;
    u32 capacity = self->capacity;
    if (n == index) {
        if (capacity <= n && self->step != 0)
            capacity = (index / self->step + 1) * self->step;
        // A capacity that does not grow past the index hangs, as in the original.
        if ((s32)capacity <= (s32)index)
            for (;;) {
            }
        self->Reserve(capacity);
        self->data[self->count].MoveFrom(*value);
    } else {
        if (capacity <= n && self->step != 0)
            capacity = (n / self->step + 1) * self->step;
        self->Reserve(capacity);
        for (u32 i = self->count - 1; i >= index; --i) {
            UnkIdPathPair_l01ead8* q = &self->data[i];
            q[1].MoveFrom(*q);
            self->data[i].~UnkIdPathPair_l01ead8();
            if (i == 0)
                break;
        }
        self->data[index].MoveFrom(*value);
    }
    ++self->count;
}
