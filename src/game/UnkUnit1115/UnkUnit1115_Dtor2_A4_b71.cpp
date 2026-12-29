// Unit 1115 (tools/tu_map.py): the destructor of the class with vtable 0x7101a6b820: it removes the
// entries of the array at +0x68 one by one from the front (fn_71006f9148), frees plain arrays at +0x98
// and +0x68, a keyed table at +0x40, a keyed table of 0x30-byte records (each an array of arrays) at
// +0x18 and releases the string id at +8.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "base/global/CRntVector.h"
#include "game/UnkRegistry_b0255.h"
#include "game/UnkTU1115.h"
#include "types.h"

void fn_71006f9148(void* self, u32 index);  // removes the entry at index

namespace {

struct UnkU1115Tag_A4_b71;

template <class T>
struct UnkU1115Vec_A4_b71 : base::global::CRntVector<T> {
    void Release() {
        if (this->data) {
            for (u64 i = 0; i < this->count; ++i)
                this->data[i].~T();
            this->count = 0;
            this->allocator->Free(this->data);
            this->capacity = 0;
        }
    }
};

struct UnkU1115Inner_A4_b71 {
    UnkU1115Vec_A4_b71<u32> v;
    ~UnkU1115Inner_A4_b71() { v.Release(); }
};

struct UnkU1115Record_A4_b71 {
    UnkU1115Vec_A4_b71<UnkU1115Inner_A4_b71> v;
    u64 field_0x28;
};

template <class T>
struct UnkU1115Table_A4_b71 {
    T* data;
    void* buckets;
    u32 count;
    u32 field_0x14;
    u64 field_0x18;
    base::IAllocator* allocator;
};

template <u32 Offset>
struct UnkU1115PlainVec_A4_b71 {
    static void Release(char* self) { reinterpret_cast<base::global::CRntVector<u32>*>(self + Offset)->Free(); }
};

template <u32 Offset>
struct UnkU1115PlainTable_A4_b71 {
    static void Release(char* self) {
        auto* t = reinterpret_cast<UnkU1115Table_A4_b71<u32>*>(self + Offset);
        t->count = 0;
        if (t->buckets)
            t->allocator->Free(t->buckets);
        if (t->data)
            t->allocator->Free(t->data);
    }
};

template <u32 Offset>
struct UnkU1115RecordTable_A4_b71 {
    static void Release(char* self) {
        auto* t = reinterpret_cast<UnkU1115Table_A4_b71<UnkU1115Record_A4_b71>*>(self + Offset);
        if (t->data)
            for (u64 i = 0; i < t->count; ++i)
                t->data[i].v.Release();
        t->count = 0;
        if (t->buckets)
            t->allocator->Free(t->buckets);
        if (t->data)
            t->allocator->Free(t->data);
    }
};

struct UnkU1115Drain_A4_b71 {
    static void Release(char* self) {
        while (reinterpret_cast<UnkRegistry_b0255*>(self)->objects.count != 0)
            fn_71006f9148(self, 0);
    }
};

}  // namespace

template <>
struct base::UnkDtorTraits<UnkU1115Tag_A4_b71> {
    static char* vtable() { return reinterpret_cast<char*>(g_unk_7101a6b820); }
};

void fn_71006f8f24(char* self) {
    base::refl_DtorNoBase<UnkU1115Tag_A4_b71, UnkU1115Drain_A4_b71, UnkU1115PlainVec_A4_b71<0x98>,
                          UnkU1115PlainVec_A4_b71<0x68>, UnkU1115PlainTable_A4_b71<0x40>,
                          UnkU1115RecordTable_A4_b71<0x18>, base::UnkStrIdAt<8>>(self);
}
