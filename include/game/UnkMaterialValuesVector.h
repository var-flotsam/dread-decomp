#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/UnkMaterialValuesData.h"

extern char unk_7101a1e4d8[];  // the named value block's vtable

struct UnkMaterialValues {
    char* vtable;
    base::global::CStrId id;
    UnkMaterialValuesData d;

    UnkMaterialValues(const UnkMaterialValues& other) : vtable(unk_7101a1e4d8 + 0x10), id(other.id), d(other.d) {}

    void Destroy() { reinterpret_cast<void (*)(UnkMaterialValues*)>(reinterpret_cast<void**>(vtable)[1])(this); }
};

// The array (base/global/CRntVector.h's layout); fn_71001a9bd0 resizes it.
struct UnkMaterialValuesVector : base::global::CRntVector<UnkMaterialValues> {
    // Grows the array to hold n elements, copying them over and destroying the old ones.
    void Reserve(u32 n) {
        if (capacity < n) {
            UnkMaterialValues* p =
                static_cast<UnkMaterialValues*>(allocator->Allocate((u64)n * sizeof(UnkMaterialValues), 8, flags));
            if (data) {
                UnkMaterialValues* src = data;
                UnkMaterialValues* dst = p;
                for (u32 i = 0; i < count; ++i, ++dst, ++src) {
                    new (dst) UnkMaterialValues(*src);
                    src->Destroy();
                }
                allocator->Free(data);
            }
            data = p;
            capacity = n;
        }
    }
    // The last element (the first when there is none).
    UnkMaterialValues* Back() {
        u32 n = count;
        UnkMaterialValues* end = data + n;
        return n ? end - 1 : end;
    }
};
