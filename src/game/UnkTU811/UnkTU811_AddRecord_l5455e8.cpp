// UnkTU811 (CEmmyAIComponent's unit): adds the transform of the object at +0x30, with the id
// fn_7100976588 gives for it, to a ring of 100 records (+0x27724).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CStrId.h"
#include "base/math/Matrix44.h"
#include "game/CCharacterMovement.h"
#include "types.h"

using base::global::CStrId;

struct UnkMatrixRecord;
void fn_7100569e58(UnkMatrixRecord* self);

namespace {

constexpr u32 kRecordCount = 100;

// A transform, as the words it is copied by.
struct UnkMatrix_l5455e8 {
    u32 words[16];
};

// A transform and a name. An empty one (an identity matrix and the empty id) is built in place out of
// line, by fn_7100569e58.
struct UnkRecord_l5455e8 {
    UnkMatrix_l5455e8 matrix;
    CStrId name;  // 0x40
};
static_assert(sizeof(UnkRecord_l5455e8) == 0x48, "UnkRecord_l5455e8");

struct UnkRecordArray_l5455e8 {
    u32 count;
    UnkRecord_l5455e8 data[kRecordCount];  // 0x4

    void SetMatrix(const u32& index, const UnkMatrix_l5455e8& value) {
        data[index].matrix.words[0] = value.words[0];
        data[index].matrix.words[1] = value.words[1];
        data[index].matrix.words[2] = value.words[2];
        data[index].matrix.words[3] = value.words[3];
        data[index].matrix.words[4] = value.words[4];
        data[index].matrix.words[5] = value.words[5];
        data[index].matrix.words[6] = value.words[6];
        data[index].matrix.words[7] = value.words[7];
        data[index].matrix.words[8] = value.words[8];
        data[index].matrix.words[9] = value.words[9];
        data[index].matrix.words[10] = value.words[10];
        data[index].matrix.words[11] = value.words[11];
        data[index].matrix.words[12] = value.words[12];
        data[index].matrix.words[13] = value.words[13];
        data[index].matrix.words[14] = value.words[14];
        data[index].matrix.words[15] = value.words[15];
    }

    void Clear() {
        for (u32 i = 0; i < count; ++i)
            data[i].~UnkRecord_l5455e8();
        count = 0;
    }

    void PushBack(const UnkMatrix_l5455e8& matrix, const CStrId& name) {
        u32 index = count;
        SetMatrix(index, matrix);
        new (&data[index].name) CStrId(name);
        ++count;
    }

    // Builds empty records at the end until there are `new_count`, which is more than there are.
    void Grow(u32 new_count) {
        u32 i = count;
        UnkRecord_l5455e8* record = &data[i];
        do {
            fn_7100569e58(reinterpret_cast<UnkMatrixRecord*>(record));
            ++i;
            ++record;
        } while (i != new_count);
        count = new_count;
    }

    // Sets the record at `index`, with empty ones built up to it when the array is shorter.
    void Set(u32 index, const UnkMatrix_l5455e8& matrix, const CStrId& name) {
        if (index >= kRecordCount)
            Grow(index + 1);
        SetMatrix(index, matrix);
        data[index].name = name;
    }
} __attribute__((packed, aligned(4)));

struct UnkRecordRing_l5455e8 {
    UnkRecordArray_l5455e8 records;
    u32 last;  // 0x1c24

    void Add(const UnkMatrix_l5455e8& matrix, const CStrId& name) {
        if (last == ~0u) {
            records.Clear();
            records.PushBack(matrix, name);
            last = 0;
        } else if (records.count == kRecordCount) {
            u32 next = last + 1;
            last = next < kRecordCount ? next : 0;
            records.Set(last, matrix, name);
        } else {
            records.PushBack(matrix, name);
            last = records.count - 1;
        }
    }
};

struct UnkShape_l5455e8 {
    u8 pad_0x0[0x20];
    CStrId field_0x20;
};

struct UnkEntity_l5455e8 {
    u8 pad_0x0[0x38];
    base::math::Matrix44 transform;  // 0x38
    u8 pad_0x78[0x218 - 0x78];
    UnkFlagged* field_0x218;
};

}  // namespace

struct UnkEmmyAI_l5455e8 {
    u8 pad_0x0[0x30];
    UnkEntity_l5455e8* field_0x30;
    u8 pad_0x38[0x27724 - 0x38];
    UnkRecordRing_l5455e8 records;  // 0x27724
};
static_assert(__builtin_offsetof(UnkEmmyAI_l5455e8, records.last) == 0x29348, "layout");

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
bool fn_71005455e8(UnkEmmyAI_l5455e8* self) {
    UnkFlagged* source = self->field_0x30->field_0x218;
    if (!source)
        return false;
    UnkShape_l5455e8* shape = reinterpret_cast<UnkShape_l5455e8*>(fn_7100976588(source));
    if (!shape)
        return false;
    UnkMatrix_l5455e8 matrix;
    base::math::CopyMatrix(reinterpret_cast<base::math::Matrix44*>(&matrix),
                           fn_710002614c(&self->field_0x30->transform));
    CStrId name(shape->field_0x20);
    self->records.Add(matrix, name);
    return true;
}
