// Unit 2566 (CMinimapManager): finds the record for an id in the owner's buckets (+0xd64210), or adds one;
// in mode 3 a new record takes the id paired with the key in the table at +0x68. Returns the record's
// value.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/UnkTU2566.h"
#include "types.h"

using base::global::CStrId;

struct UnkKeyObject_b0200 {
    u8 pad_0x0[0x30];
    u32 hash_a;
    u32 hash_b;
};

struct UnkKeyRecord_b0200 {
    UnkKeyObject_b0200* key;
    u8 value[0x15f0];  // 0x8
    UnkKeyRecord_b0200* next;  // 0x15f8
};

struct UnkKeyBuckets_b0200 {
    UnkKeyRecord_b0200** data;
    u32 count;
    u32 capacity;
};

struct UnkKeyIter_b0200 {
    UnkKeyRecord_b0200* node;
    u64 field_0x8;
    u64 field_0x10;
    u64 field_0x18;
    UnkKeyIter_b0200(const UnkKeyIter_b0200& o)
        : node(o.node), field_0x8(o.field_0x8), field_0x10(o.field_0x10), field_0x18(o.field_0x18) {}
};

// The record as this function sees it: the id it takes in mode 3 sits at the end of the value.
struct UnkIdRecord_e94724 {
    UnkKeyObject_b0200* key;
    u8 value[0x15e8];  // 0x8
    CStrId id;  // 0x15f0
    UnkIdRecord_e94724* next;  // 0x15f8
};

// Ids by key (8-byte keys): values, keys and count.
struct UnkIdTable_e94724 {
    u8 pad_0x0[0x62d0];
    CStrId* values;
    CStrId* keys;
    u32 count;

    CStrId* End() { return &values[count]; }
    CStrId* Find(const CStrId* key) {
        for (u64 i = 0; i < count; ++i)
            if (keys[i].data == key->data)
                return values + i;
        return values + count;
    }
};

struct UnkIdOwner_e94724 {
    u8 pad_0x0[0x68];
    UnkIdTable_e94724* table;  // 0x68
    u8 pad_0x70[0xd64210 - 0x70];
    UnkKeyBuckets_b0200 records;  // 0xd64210
};

void* fn_7100e94724(UnkIdOwner_e94724* self, const CStrId* key, s32 mode) {
    UnkKeyBuckets_b0200* buckets = &self->records;
    if (buckets->count) {
        UnkKeyObject_b0200* object = reinterpret_cast<UnkKeyObject_b0200*>(key->data);
        u32 hash = object->hash_a ^ object->hash_b;
        u32 i = hash % buckets->capacity;
        if (i < buckets->count) {
            UnkIdRecord_e94724* node = *reinterpret_cast<UnkIdRecord_e94724**>(
                fn_7100eb3814(reinterpret_cast<UnkRecordBuckets*>(buckets), i));
            for (; node; node = node->next)
                if (node->key == reinterpret_cast<UnkKeyObject_b0200*>(key->data))
                    return node->value;
        }
    }
    UnkIdRecord_e94724* node = reinterpret_cast<UnkIdRecord_e94724*>(fn_7100eb39f0(buckets, key).node);
    if (mode == 3) {
        UnkIdTable_e94724* table = self->table;
        CStrId* id = table->Find(key);
        if (id != table->End())
            node->id = *id;
    }
    return node->value;
}
