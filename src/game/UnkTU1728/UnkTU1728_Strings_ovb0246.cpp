// Unit 1728 (no reliable name): string ids read from a file, a vector growth and a destructor.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntFile.h"
#include "base/global/CStrId.h"
#include "game/UnkTU1728.h"
#include "types.h"
#include <new>
#include "base/core/CAsset.h"
#include "base/global/CRntVector.h"
#include "game_s2/UnkOwnedList.h"

using base::global::CFilePathStrId;
using base::global::CRntFile;
using base::global::StringPoolEntry;

u64 fn_7100b89f84(CRntFile* file, CFilePathStrId* out) {
    u16 length;
    u64 total = CRntFile_Read(file, &length, 2, 1);
    if (length != 0) {
        char buffer[0x80];
        u64 read = CRntFile_Read(file, buffer, length, 1);
        u64 size = length;
        buffer[size] = 0;
        u64 hash = StringCrc64(buffer, size);
        if (!g_file_path_pool)
            base::global::EnsureFilePathPool();
        StringPoolEntry* data = StringPool_Find(g_file_path_pool, hash);
        if (data)
            ++data->ref_count;
        else
            data = StringPool_Insert(g_file_path_pool, hash, buffer, size, true);
        total += read;
        base::global::FilePathStrIdBase raw;
        raw.data = data;
        *out = static_cast<CFilePathStrId&&>(reinterpret_cast<CFilePathStrId&>(raw));
    }
    return total;
}

using base::global::CStrId;
using base::global::CRntFile;
using base::global::StringPoolEntry;

u64 ReadLengthPrefixedStrIdFromFile(CRntFile* file, CStrId* out) {
    u16 length;
    u64 total = CRntFile_Read(file, &length, 2, 1);
    if (length != 0) {
        char buffer[0x80];
        u64 read = CRntFile_Read(file, buffer, length, 1);
        u64 size = length;
        buffer[size] = 0;
        u64 hash = StringCrc64(buffer, size);
        if (!g_string_pool)
            base::global::EnsureStringPool();
        StringPoolEntry* data = StringPool_Find(g_string_pool, hash);
        if (data)
            ++data->ref_count;
        else
            data = StringPool_Insert(g_string_pool, hash, buffer, size, true);
        total += read;
        struct {
            StringPoolEntry* data;
        } raw;
        raw.data = data;
        out->ReleaseAndTake(reinterpret_cast<CStrId&>(raw));
    }
    return total;
}

namespace {

// A growable array's fields, moved by taking its settings and storage.
struct UnkRawVec_b0246 {
    u8* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool field_0x14;
    u32 flags;
    base::IAllocator* allocator;

    UnkRawVec_b0246(UnkRawVec_b0246&& other) {
        data = other.data;
        count = other.count;
        capacity = other.capacity;
        step = other.step;
        field_0x14 = other.field_0x14;
        flags = other.flags;
        allocator = other.allocator;
        other.data = nullptr;
        other.count = 0;
        other.capacity = 0;
    }
    ~UnkRawVec_b0246() {
        if (data) {
            count = 0;
            allocator->Free(data);
            capacity = 0;
        }
    }
};

struct UnkCountedRef_b0246 {
    base::core::CAsset* ptr;

    UnkCountedRef_b0246(UnkCountedRef_b0246&& other) {
        ptr = nullptr;
        if (ptr != other.ptr) {
            base::core::CAsset* p = other.ptr;
            if (p)
                ++p->ref_count;
            base::core::CAsset* old = ptr;
            if (old && --old->ref_count == 0)
                fn_710001737c(old);
            ptr = p;
        }
    }
    ~UnkCountedRef_b0246() {
        base::core::CAsset* p = ptr;
        if (p && --p->ref_count == 0)
            fn_710001737c(p);
    }
};

struct UnkElem_b0246 {
    u64 field_0x0;
    UnkRawVec_b0246 first;   // 0x8
    UnkRawVec_b0246 second;  // 0x30
    UnkCountedRef_b0246 ref;  // 0x58

    UnkElem_b0246(UnkElem_b0246&& other)
        : field_0x0(other.field_0x0), first(static_cast<UnkRawVec_b0246&&>(other.first)),
          second(static_cast<UnkRawVec_b0246&&>(other.second)), ref(static_cast<UnkCountedRef_b0246&&>(other.ref)) {}
};
static_assert(sizeof(UnkElem_b0246) == 0x60, "UnkElem_b0246 layout");

}  // namespace

void fn_7100b8a5d8(base::global::CRntVector<u8>* vector, u32 capacity) {
    using T = UnkElem_b0246;
    auto* self = reinterpret_cast<base::global::CRntVector<T>*>(vector);
    if (self->capacity < capacity) {
        auto* p = static_cast<T*>(self->allocator->Allocate((u64)capacity * sizeof(T), 8, self->flags));
        if (self->data) {
            T* src = self->data;
            T* dst = p;
            for (u32 i = 0; i < self->count; ++i, ++dst, ++src) {
                new (dst) T(static_cast<T&&>(*src));
                src->~T();
            }
            self->allocator->Free(self->data);
        }
        self->data = p;
        self->capacity = capacity;
    }
}

void fn_7100c95a68(void* element);

struct UnkElem28_b0246 {
    u8 unk_0x0[0x28];
    ~UnkElem28_b0246() { fn_7100c95a68(this); }
};

struct UnkTimelineThing_b0246 {
    base::global::CStrId name;  // 0x0
    base::global::CRntVector<UnkElem28_b0246> elements;  // 0x8
    u8 field_0x30[0xc8];
    UnkOwnedList owned;  // 0xf8
};

void fn_7100b8b7e8(UnkTimelineThing_b0246* self) {
    self->owned.~UnkOwnedList();
    fn_7100b8aa94(self->field_0x30);
    self->elements.Free();
    self->name.Reset();
}
