// Unit 2640: the reflected End of an array of 0x78-byte records that each hold an array of file-path records and
// an array of words. Assigning the iterator resets an owned (index, record) pair through the out-of-line pair
// destructor, while the temporary's destructor has it inlined.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/UnkTU2640.h"
#include "types.h"

// Destroys an owned (index, record) pair.

// A file-path id and 0x10 more bytes.
struct UnkPathRecord_l0025e8 {
    base::UnkStrIdMemberOf<g_file_path_pool> id;  // CFilePathStrId's pool
    u8 unk_0x8[0x10];
};

struct UnkRecord78_l0025e8 {
    u64 field_0x0;
    base::global::CRntVector<UnkPathRecord_l0025e8> records;  // 0x8
    u8 unk_0x30[0x20];
    base::global::CRntVector<u64> words;  // 0x50

    void Destroy() {
        words.Free();
        records.Free();
    }
};
static_assert(sizeof(UnkRecord78_l0025e8) == 0x78, "UnkRecord78_l0025e8 layout");

struct UnkRecordIterValue_l0025e8 {
    union {
        struct {
            u32 index;
            UnkRecord78_l0025e8 element;
        } value;
        struct {
            const u32* index;
            UnkRecord78_l0025e8* element;
        } ref;
    };
    s32 state;  // 0 empty, 1 owns `value`, 2 refers through `ref`

    UnkRecordIterValue_l0025e8() : state(0) {}
    ~UnkRecordIterValue_l0025e8() {
        if (state == 1) {
            value.element.Destroy();
        } else if (state != 2) {
            return;
        }
        state = 0;
    }
    void Reset() {
        if (state == 1) {
            fn_7100ff5b70(reinterpret_cast<char*>(this));
        } else if (state != 2) {
            return;
        }
        state = 0;
    }
    void SetRef(const u32* i, UnkRecord78_l0025e8* e) {
        Reset();
        state = 2;
        ref.index = i;
        ref.element = e;
    }
};

struct UnkRecordIter_l0025e8 {
    u32 index;
    UnkRecord78_l0025e8* element;
    UnkRecordIterValue_l0025e8 current;  // 0x10

    UnkRecordIter_l0025e8(u32 i, UnkRecord78_l0025e8* e) : index(i), element(e) {
        if (e)
            current.SetRef(&index, e);
    }
    UnkRecordIter_l0025e8& operator=(const UnkRecordIter_l0025e8& other) {
        if (this != &other) {
            index = other.index;
            element = other.element;
            if (element)
                current.SetRef(&index, element);
            else
                current.Reset();
        }
        return *this;
    }
};

void fn_71010025e8(const base::global::CRntVector<UnkRecord78_l0025e8>* v, UnkRecordIter_l0025e8* out) {
    *out = UnkRecordIter_l0025e8(v->count, v->data + v->count);
}
