#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/core/CAsset.h"
#include "base/global/CRntVector.h"
#include "types.h"

extern "C" [[noreturn]] void __assert_fail(const char* expr, const char* file, int line, const char* func);

// base::global::CRntVector (the engine's growable array, base/global/CRntVector.h's layout) with its
// bounds-checked element access and its resize.
template <class T>
struct UnkFrameVector : base::global::CRntVector<T> {
    const T& operator[](u32 i) const {
        if (!(i < this->count))
            __assert_fail("i < m_iSize", "..\\Base/global/RntVector.h", 0x15b, "operator[]");
        return this->data[i];
    }

    // Grows to `n` value-initialised elements or drops the ones past `n`. Trivially copyable
    // elements are moved with memcpy and cleared with memset, others one by one.
    void Resize(u32 n) {
        if (this->count < n) {
            if constexpr (__is_trivially_copyable(T)) {
                T* p;
                if (this->capacity < n) {
                    p = static_cast<T*>(this->allocator->Allocate((u64)n * sizeof(T), 8, this->flags));
                    if (this->data) {
                        __builtin_memcpy(p, this->data, (u64)this->count * sizeof(T));
                        this->allocator->Free(this->data);
                    }
                    this->data = p;
                    this->capacity = n;
                } else {
                    p = this->data;
                }
                __builtin_memset(&p[this->count], 0, (u64)(n - this->count) * sizeof(T));
            } else {
                if (this->capacity < n) {
                    T* p = static_cast<T*>(this->allocator->Allocate((u64)n * sizeof(T), 8, this->flags));
                    if (this->data) {
                        T* src = this->data;
                        T* dst = p;
                        for (u32 i = 0; i < this->count; ++i, ++dst, ++src)
                            new (dst) T(*src);
                        this->allocator->Free(this->data);
                    }
                    this->data = p;
                    this->capacity = n;
                }
                for (u32 i = this->count; i < n; ++i)
                    new (&this->data[i]) T();
            }
            this->count = n;
        } else if (n < this->count) {
            this->count = n;
        }
    }
};

// A per-frame pair of floats.
struct UnkFramePair {
    f32 x, y;

    UnkFramePair() : x(0.0f), y(0.0f) {}
    UnkFramePair(f32 x_, f32 y_) : x(x_), y(y_) {}
    UnkFramePair(const UnkFramePair& other) {
        x = other.x;
        y = other.y;
    }
};

// The resource the source reads (base/core/CAsset.h): of kind 4, with the frame data at
// +0x70.
struct UnkFrameResource : base::core::CAsset {
    u8 pad_0x58[0x18];
    void* field_0x70;
    u32 field_0x78;
};

struct UnkFrameSource {
    u8 pad_0x0[0x78];
    UnkFrameResource* field_0x78;
    void* field_0x80;  // the resource's frame data
    u64 field_0x88;
    u32 field_0x90;
    u32 field_0x94;
    u32 field_0x98;  // the number of frames
    u16 field_0x9c;
    s16 field_0x9e;
    u16 field_0xa0;
    u16 field_0xa2;
    u8 pad_0xa4[0x4];
    UnkFrameVector<UnkFramePair> field_0xa8;
    UnkFrameVector<UnkFramePair> field_0xd0;
    UnkFrameVector<UnkFramePair> field_0xf8;
    UnkFrameVector<f32> field_0x120;
};
static_assert(__builtin_offsetof(UnkFrameSource, field_0x120) == 0x120, "UnkFrameSource placeholder layout");
