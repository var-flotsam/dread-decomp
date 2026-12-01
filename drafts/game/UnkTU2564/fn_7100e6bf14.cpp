#include "types.h"
#include "base/core/AssetName.h"
#include "base/global/CStrId.h"
#include "game/UnkTU2564.h"
#include "base/UnkCloneCalls.h"
#include "base/UnkPooledStrId.h"

using base::global::CStrId;

// A 0xc8-byte record of the keyed array; it starts with its own id.
struct UnkRecord_7100e6bf14 {
    CStrId field_0x0;  // 0x0
    u8 pad_0x8[0xc0];
};

// The keyed array's iterator: it points at a key and its record (field_0xd0 == 2) or holds a copy of
// both in place (field_0xd0 == 1).
struct UnkKeyedIterator_7100e6bf14 {
    CStrId* field_0x0;                // 0x0
    UnkRecord_7100e6bf14* field_0x8;  // 0x8
    u8 pad_0x10[0xc0];
    u32 field_0xd0;  // 0xd0

    UnkKeyedIterator_7100e6bf14(CStrId* key, UnkRecord_7100e6bf14* value) : field_0xd0(2) {
        field_0x0 = key;
        field_0x8 = value;
    }
    ~UnkKeyedIterator_7100e6bf14() { Clear(); }

    void Clear() {
        if (field_0xd0 == 1) {
            fn_7100e6c960(reinterpret_cast<char*>(&field_0x8));
            reinterpret_cast<CStrId*>(&field_0x0)->Reset();
        } else if (field_0xd0 != 2) {
            return;
        }
        field_0xd0 = 0;
    }
    CStrId* Key() {
        if (field_0xd0 == 2)
            return field_0x0;
        return reinterpret_cast<CStrId*>(&field_0x0);
    }
    UnkRecord_7100e6bf14* Value() {
        if (field_0xd0 == 2)
            return field_0x8;
        return reinterpret_cast<UnkRecord_7100e6bf14*>(&field_0x8);
    }
    void Next() {
        ++field_0x0;
        ++field_0x8;
    }
};

struct UnkOwner_7100e6bf14 {
    u8 pad_0x0[0xa8];
    UnkRecord_7100e6bf14* field_0xa8;  // 0xa8
    CStrId* field_0xb0;                // 0xb0
    u32 field_0xb8;                    // 0xb8

    CStrId* KeysEnd() { return &field_0xb0[field_0xb8]; }
};

// Gives every record of the keyed array the id it is stored under.
void fn_7100e6bf14(UnkOwner_7100e6bf14* self) {
    UnkKeyedIterator_7100e6bf14 it(self->field_0xb0, self->field_0xa8);
    while (it.field_0x0 != self->KeysEnd()) {
        CStrId* key = it.Key();
        UnkRecord_7100e6bf14* record = it.Value();
        record->field_0x0 = *key;
        it.Next();
    }
}
