// Unit 218 of tools/tu_map.py (the slot table behind game/UnkSlots.h and the bones' 0x98-byte records keyed by
// 8-byte keys, src/game/UnkUnit222/UnkUnit222.cpp): the per-frame step of the slot table's objects, giving every
// bone record its counterpart, and erasing a node of the string-id keyed map.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/UnkRecord_0x40.h"
#include "game/UnkSlotsInfo_ovb0176.h"
#include "game/UnkSndNode_l102a40.h"
#include "game/UnkTU222.h"
#include "game/UnkTU58.h"
#include "types.h"

using base::global::CStrId;

extern "C" [[noreturn]] void __assert_fail(const char* expr, const char* file, int line, const char* func);

void fn_7100199370(UnkSlotsInfo_ovb0176* info, f32 dt) {
    fn_710019b9c8(info->bones);
    if (dt > 0.001f) {
        u32 frame = g_unk_7101d58e48;
        if (info->frame != frame) {
            info->frame = frame;
            for (u64 i = 0; i < info->count; ++i) {
                if (UnkSlotObject_ovb0215* object = info->objects[i])
                    object->vf_0x10(dt);
            }
        }
    }
}

struct UnkRecordsByKeyHolder_7100015250;
UnkRecord_0x40* fn_7100015250(UnkRecordsByKeyHolder_7100015250* self, u64 key);

struct UnkBoneRef_ovb0215 {
    u8 pad_0x0[0x30];
    u64 key;  // 0x30
};

struct UnkBoneRecord_ovb0215 {
    u8 pad_0x0[8];
    void* field_0x8;
    u8 pad_0x10[0x58];
    UnkBoneRef_ovb0215* ref;  // 0x68
    u8 pad_0x70[0x28];
};
static_assert(sizeof(UnkBoneRecord_ovb0215) == 0x98, "layout");

struct UnkBoneRecords_ovb0215 {
    u8 pad_0x0[8];
    UnkBoneRecord_ovb0215* values;  // 0x8
    u64* keys;                      // 0x10
    u32 count;                      // 0x18

    UnkBoneRecord_ovb0215* End() { return &values[count]; }
    UnkBoneRecord_ovb0215* Find(u64 key) {
        for (u64 i = 0; i < count; ++i)
            if (keys[i] == key)
                return &values[i];
        return End();
    }
};

struct UnkBoneHost_ovb0215 {
    u8 pad_0x0[0x80];
    UnkBoneRecords_ovb0215* records;  // 0x80
};

void fn_71001952fc(UnkBoneRecord_ovb0215* record, void* other);

void fn_710019927c(UnkBoneHost_ovb0215* self, UnkRecordsByKeyHolder_7100015250* holder) {
    u64 n = self->records->count;
    for (u64 i = 0; i < n; ++i) {
        UnkBoneRecord_ovb0215* record = &self->records->values[i];
        void* other = fn_7100015250(holder, record->ref->key);
        if (!other) {
            UnkBoneRecords_ovb0215* records = self->records;
            UnkBoneRecord_ovb0215* found = records->Find(record->ref->key);
            found = found == records->End() ? nullptr : found;
            other = found->field_0x8;
        }
        fn_71001952fc(record, other);
    }
}

// The string data's hash (+0x30), as the bucket function reads it.
struct UnkStringHashView_ovb0215 {
    u8 pad_0x0[0x30];
    u64 hash;
};

struct UnkIdMap_ovb0215 {
    base::IAllocator* allocator;
    u32 flags;
    u32 count;
    UnkSndNode_l102a40<CStrId>** buckets;  // 0x10 (base::global::CRntVector)
    u32 bucket_count;                      // 0x18
    u32 bucket_capacity;                   // 0x1c
    u8 pad_0x20[0x18];
    UnkSndNode_l102a40<CStrId>* tail;  // 0x38
    UnkSndNode_l102a40<CStrId>* head;  // 0x40

    UnkSndNode_l102a40<CStrId>** At(u32 i) {
        if (!(i < bucket_count))
            __assert_fail("i < m_iSize", "..\\Base/global/RntVector.h", 0x15b, "operator[]");
        return &buckets[i];
    }
};

struct UnkIdNode_ovb0215;

UnkIdNode_ovb0215* fn_7100199be0(UnkIdMap_ovb0215* self, const CStrId* key) {
    u64 h = reinterpret_cast<const UnkStringHashView_ovb0215*>(key->data)->hash;
    UnkSndNode_l102a40<CStrId>** bucket = self->At(((u32)(h >> 32) ^ (u32)h) % self->bucket_capacity);
    UnkSndNode_l102a40<CStrId>* n = *bucket;
    if (!n)
        return nullptr;
    UnkSndNode_l102a40<CStrId>* before = nullptr;
    while (n->key.data != key->data) {
        before = n;
        n = n->chain;
        if (!n)
            return nullptr;
    }
    asm("" : "+r"(before));  // keeps &before->chain out of the search loop
    *(before ? &before->chain : bucket) = n->chain;
    if (self->head == n)
        self->head = n->next;
    if (self->tail == n)
        self->tail = n->prev;
    if (n->Prev())
        n->Prev()->next = n->next;
    UnkSndNode_l102a40<CStrId>* r = nullptr;
    if (n->next) {
        n->next->Prev() = n->Prev();
        r = n->next;
    }
    n->key.Reset();
    self->allocator->Free(n);
    --self->count;
    return reinterpret_cast<UnkIdNode_ovb0215*>(r);
}
