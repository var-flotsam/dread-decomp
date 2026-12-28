// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
#include "base/core/AssetName.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/UnkPooledStrId.h"

// An id whose destructor releases the string without resetting the pointer.
struct Unk3_71002ecaec {
    base::global::StringPoolEntry* field_0x0;  // 0x0

    ~Unk3_71002ecaec() {
        if (base::global::StringPool* pool = g_string_pool) {
            if (field_0x0 && field_0x0 != &pool->empty) {
                --field_0x0->ref_count;
                if (field_0x0->ref_count == 0)
                    StringPool_Release(pool, field_0x0);
            }
        }
    }
};

struct Unk1_71002ecaec {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
};

struct UnkRecord_71002ecaec {
    u8 pad_0x0[0x8];
    Unk3_71002ecaec field_0x8;  // 0x8
    u8 pad_0x10[0x20];
    Unk1_71002ecaec* field_0x30;  // 0x30

    ~UnkRecord_71002ecaec() {
        Unk1_71002ecaec* owned = field_0x30;
        field_0x30 = nullptr;
        if (owned)
            owned->vf_0x10();
    }
};

struct UnkIdTable_71002ecaec {
    UnkRecord_71002ecaec** field_0x0;  // 0x0
    base::global::CStrId* field_0x8;  // 0x8
    u32 field_0x10;  // 0x10
};

struct UnkIdTable_l2ebc18;

// Destroys the table's ids, deletes its records and empties it.
void fn_71002ecaec(UnkIdTable_l2ebc18* self) {
    UnkIdTable_71002ecaec* table = reinterpret_cast<UnkIdTable_71002ecaec*>(self);
    if (table->field_0x8) {
        for (u64 i = 0; i < table->field_0x10; ++i)
            table->field_0x8[i].~CStrId();
    }
    if (table->field_0x0) {
        for (u64 i = 0; i < table->field_0x10; ++i) {
            UnkRecord_71002ecaec* record = table->field_0x0[i];
            table->field_0x0[i] = nullptr;
            delete record;
        }
    }
    table->field_0x10 = 0;
}
