#pragma once

// The engine's growable array, base::global::CRntVector (the name reflection gives it), and the
// allocator interface it allocates through (base::IAllocator, an inferred name: no RTTI, string or
// mercury-engine-data-structures entry names it). The layout is shared by CType+0x90 (default-constructed
// there: growth step 10, flags 0x3e) and the parameter-type list of a reflected function
// (CFunction+0x8, filled by fn_7100a19530).
//
// Names, layouts and comments in this file: (checked #1409)

#include <new>

#include "types.h"

namespace nn::os {
struct ThreadType;
}

namespace base {

// The owner-thread value that stands for any thread: all bits set. The sub-allocator starts with it,
// and the default allocator's thread-agnostic paths store and read it.
inline nn::os::ThreadType* AnyThread() {
    return reinterpret_cast<nn::os::ThreadType*>(-1);
}

// The allocator interface, its slots named from three of the implementations behind it: the default allocator
// (vtable 0x7101a1ac38, base::UnkDefaultAllocator, which GetDefaultAllocator hands out), its
// sub-allocators (vtable 0x7101a1ab48, base::UnkSubAllocator; base/UnkDefaultAllocator.h) and the block
// pool (vtable 0x7101a1a4d8, base::BlockPool; base/BlockPool.h). Others are a second sub-allocator table
// (0x7101a1bbb8) and the allocators of strings with inline storage (0x7101a194c8 and five like it); the slots'
// comments below don't speak for them. Most users reach it only through
// Allocate, Free and GetAllocationSize. The slot names are inferred.
//
// The interface has 25 slots, all declared below in table order: the default allocator's table has exactly
// 25, and it forwards slots 11 to 14, 17 to 21 and 24 to its sub-allocators at the same offsets. The
// sub-allocator and the pool add slots of their own after them.
struct IAllocator {
    // 0x0 and 0x8: the complete and the deleting destructor. Inline and empty: the derived allocators'
    // destructors (the sub-allocator's at 0x7100081328, the pool's at 0x71000755bc) call no base
    // destructor.
    virtual ~IAllocator() {}
    // Sets the allocator up over [begin, end) (the sub-allocator creates its heap there and is ready from
    // then on; the default allocator carves its four sub-allocators from it).
    virtual void Initialize(void* begin, void* end, const char* name, u64 arg);
    // Takes it down again (the sub-allocator is no longer ready; the default allocator forwards to its four).
    virtual void Finalize();
    // While set, the sub-allocator's Allocate returns null (the default allocator ignores it and reads false).
    virtual void SetAllocationDisabled(bool disabled);
    virtual bool IsAllocationDisabled();
    // The thread the allocator serves, AnyThread() (the sub-allocator's initial value) for any: the default
    // allocator's Allocate tries its third sub-allocator ("Extra") only when that one's owner is the current thread
    // or any (fn_71000813a4 compares it with nn::os::GetCurrentThread()), and doesn't ask the others' owners. The
    // default allocator ignores the set and reads AnyThread().
    virtual void SetOwnerThread(nn::os::ThreadType* thread);
    virtual nn::os::ThreadType* GetOwnerThread();
    // `size` bytes. `align` is the alignment asked for (the pool ignores it, and the default allocator uses 8 when
    // `flags` is 6 or 0x15). No implementation read tests a bit of `flags`: the default allocator compares it whole
    // with 6 and 0x15 to pick a sub-allocator, and the others ignore it, so it may be a kind and not flags.
    virtual void* Allocate(u64 size, u64 align, u32 flags);
    virtual void Free(void* ptr);
    // The usable size of an allocation.
    virtual u64 GetAllocationSize(void* ptr);
    // Slot 11 (0x58): whether `ptr` is in the memory the allocator hands out. The sub-allocator tests its
    // range, the pool its buffer, and the default allocator asks its four sub-allocators in turn. The
    // pool's Free (0x71000756d4) calls it before it returns a block to its free list.
    virtual bool Contains(const void* ptr);
    // Documented unknown: slot 12 (0x60) does nothing in the pool (0x7100075758) and the sub-allocator
    // (0x71000814c0); the default allocator (0x7100083634) calls it on its four sub-allocators under its
    // mutex. Nothing calls it on an allocator (data/documented_unknowns.csv).
    virtual void vf_0x60();
    // Documented unknown: slot 13 (0x68) has the same shape: empty in the pool (0x710007575c) and the
    // sub-allocator (0x71000814bc), forwarded to the four under the mutex by the default allocator
    // (0x71000836a0). Nothing calls it on an allocator.
    virtual void vf_0x68();
    // Documented unknown: slot 14 (0x70) is empty in the pool (0x7100075760) and the sub-allocator
    // (0x71000814fc); the default allocator (0x7100082f5c) forwards it to its first sub-allocator. When an
    // allocation fails, fn_7100082f6c calls it on each sub-allocator, before slots 21, 20, 22 and 17.
    virtual void vf_0x70();
    // Slot 15 (0x78): the pool's count of blocks in use (0x7100075764); 0 in the sub-allocator and the
    // default allocator.
    virtual u32 GetUsedBlockCount();
    // Slot 16 (0x80): the pool clears that count (0x710007576c); the sub-allocator and the default one do nothing.
    virtual void ResetUsedBlockCount();
    // Slot 17 (0x88): allocations outstanding: the pool's blocks in use (0x7100075774), the sum over the
    // default allocator's four (0x7100083374), 0 in the sub-allocator.
    virtual u32 GetAllocationCount();
    // Slot 18 (0x90): bytes still free: the pool's total less its used size (0x710007577c), the sum over the
    // default allocator's four (0x71000834b8), 0 in the sub-allocator. The graphics set-up reads the
    // default allocator's around its pools (fn_7100153f40), as does fn_710029958c with slot 17.
    virtual u64 GetFreeSize();
    // Slot 19 (0x98): the used size again in the pool (0x71000757bc tail-calls its slot 20), a sum of its own over
    // the default allocator's four (0x710008344c), 0 in the sub-allocator. What sets it apart from slot 20 isn't
    // known: "peak" is a guess.
    virtual u64 GetPeakUsedSize();
    // Slot 20 (0xa0): bytes in use: the pool's block size times its blocks in use (0x71000757c8), the sum
    // over the default allocator's four (0x71000833e0), 0 in the sub-allocator. The frame statistics report
    // the default allocator's in KiB as "DEVICE_SIZE" (fn_7100000d40).
    virtual u64 GetUsedSize();
    // Slot 21 (0xa8): bytes managed: the pool's buffer size (0x71000757d8), the sub-allocator's range size
    // (0x71000814c4), the sum over the default allocator's four (0x7100083524).
    virtual u64 GetTotalSize();
    // Documented unknown: slot 22 (0xb0) returns 0 in all three (0x71000757e0, 0x71000814ac,
    // 0x7100083624). When an allocation fails, fn_7100082f6c calls it on each sub-allocator and drops the result.
    virtual u64 vf_0xb0();
    // Documented unknown: slot 23 (0xb8) returns 0 in all three (0x71000757e8, 0x71000814b4,
    // 0x710008362c). Nothing calls it on an allocator.
    virtual u64 vf_0xb8();
    // Slot 24 (0xc0): the largest single allocation: the pool's block size (0x71000757f0). The
    // sub-allocator's (0x7100081504) is a binary search over its heap bounded by twice its free size, which it reports
    // as 0, so it gives 0, and so does the default allocator, which asks its first sub-allocator (0x7100083590).
    virtual u64 GetMaxAllocationSize();
};

}  // namespace base

// The free functions around the default allocator (src/base/UnkDefaultAllocatorGlobal.cpp). Their
// names are inferred (data/names.csv), except the four operators below.
//
// Creates that allocator over [mem, mem + size) the first time it is called, under the name "Default"
// (nninitStartup gives it the memory heap's first 0x4e700000 bytes).
// The name is a guess.
void InitDefaultAllocator(void* mem, u64 size);
// Returns the allocator new arrays are created with.
base::IAllocator* GetDefaultAllocator();
// Allocates `size` bytes from that allocator (its Allocate, 8-byte aligned) with the given flags: the
// single-object allocation (singletons created on first use are built in it).
void* AllocateObject(u64 size, u32 flags);
// The same, beside operator new[]; freed with operator delete[]. Callers with arrays of objects put an element
// count in front of the block; the system start-up fn_71001325d0 takes the RomFS cache with it as plain bytes
// (flags 0x16).
void* AllocateArray(u64 size, u32 flags);
// Allocates from `allocator`, or from the default allocator when it is null.
// The name is a guess.
void* AllocateFrom(u64 size, u32 flags, u64 align, base::IAllocator* allocator);
// The game's own operator new, new[], delete and delete[] (0x7100083b60, 0x7100083b80,
// 0x7100083c00, 0x7100083c30): all through the default allocator (flags 2). Spelled by address,
// because on the port the C++ names are the runtime's (port/runtime/src/heap.cpp, which comes here
// once the allocator exists).
void* fn_7100083b60(u64 size);
void* fn_7100083b80(u64 size);
void fn_7100083c00(void* ptr);
void fn_7100083c30(void* ptr);

namespace base::global {

template <class T>
struct CRntVector {
    using value_type = T;

    T* data = nullptr;
    u32 count = 0;
    u32 capacity = 0;
    u32 step = 10;  // capacity grows to the next multiple of this
    // Whether GrowAt grows the array to an index past its end; the name is inferred from GrowAt
    // (fn_71000305d8, fn_71002b9ed8), the only code known to test it (copies and moves pass it on).
    bool grow_on_access = true;
    u32 flags = 0x3e;  // passed to the allocator
    IAllocator* allocator = GetDefaultAllocator();

    CRntVector() = default;
    explicit CRntVector(u32 flags) : flags(flags) {}
    // With the allocation flags and the growth step.
    CRntVector(u32 flags, u32 step) : step(step), flags(flags) {}
    CRntVector(u32 flags, u32 step, bool grow_on_access) : step(step), grow_on_access(grow_on_access), flags(flags) {}
    // Empty, with another vector's settings and allocator: how a copy starts before it reserves, where the
    // reserve is out of line (the file-path ids' copies, fn_7100018450; src/base/UnkResRegistry.cpp).
    struct SettingsOf {};
    CRntVector(SettingsOf, const CRntVector& other)
        : step(other.step), grow_on_access(other.grow_on_access), flags(other.flags), allocator(other.allocator) {}

    // Takes the source's settings and allocator, reserves its capacity and appends copies of its
    // elements (fn_710001e3b4 for base::core::AssetName; fn_71000cbae4 inlines all of it).
    CRntVector(const CRntVector& other);

    // Takes over other's array, leaving it empty (fn_710001e28c for base::core::AssetName).
    CRntVector(CRntVector&& other)
        : data(other.data), count(other.count), capacity(other.capacity), step(other.step),
          grow_on_access(other.grow_on_access), flags(other.flags), allocator(other.allocator) {
        other.data = nullptr;
        other.count = 0;
        other.capacity = 0;
    }

    CRntVector& operator=(const CRntVector& other) {
        if (this != &other)
            Assign(other);
        return *this;
    }
    // Copies other's elements over this one's (fn_710001e744).
    void Assign(const CRntVector& other);

    // Equal when the counts are and every element compares equal, the other's element on the left
    // (fn_710001e1d0 for base::core::AssetName, and the pointer and number vectors' Equals).
    bool operator==(const CRntVector& other) const {
        if (count != other.count)
            return false;
        for (u32 i = 0; i < count; ++i)
            if (!(other.data[i] == data[i]))
                return false;
        return true;
    }

    // Destroys the elements from `n` on and keeps the first n (fn_710001e62c).
    void Truncate(u32 n) {
        for (u32 i = n; i < count; ++i)
            data[i].~T();
        count = n;
    }

    // Copies `value` in at `index`, shifting the elements after it up (fn_710001e870).
    void InsertCopy(const T& value, u32 index) {
        u32 n = count;
        u32 cap = capacity;
        if (n == index) {
            if (cap <= n && step != 0)
                cap = (index / step + 1) * step;
            if ((s32)cap <= (s32)index)
                for (;;) {
                }
            Reserve(cap);
            new (&data[count]) T(value);
        } else {
            if (cap <= n && step != 0)
                cap = (n / step + 1) * step;
            Reserve(cap);
            for (u32 i = count - 1; i >= index; --i) {
                new (&data[i + 1]) T(static_cast<T&&>(data[i]));
                data[i].~T();
                if (i == 0)
                    break;
            }
            new (&data[index]) T(value);
        }
        ++count;
    }

    // Inlined in fn_7100a19530. A capacity that doesn't grow past the count (no step) hangs
    // in an empty loop, as in the original. Elements are copied bitwise: the original reloads
    // `count` after storing the element, which a typed store wouldn't force.
    void PushBack(const T& value) {
        const u32 n = count;
        u32 new_capacity = capacity;
        if (new_capacity <= n && step != 0)
            new_capacity = (n / step + 1) * step;
        if ((s32)n < (s32)new_capacity) {
            if (capacity < new_capacity) {
                T* p = static_cast<T*>(allocator->Allocate((u64)new_capacity * sizeof(T), 8, flags));
                if (data) {
                    __builtin_memcpy(p, data, (u64)count * sizeof(T));
                    allocator->Free(data);
                }
                data = p;
                capacity = new_capacity;
            }
        } else {
            for (;;) {
            }
        }
        __builtin_memcpy(&data[count], &value, sizeof(T));
        ++count;
    }

    // Destroys the elements and frees the array (fn_71002b9b2c and its copies).
    void Free() {
        if (data) {
            Clear();
            allocator->Free(data);
            capacity = 0;
        }
    }

    // Destroys the elements, keeping the array.
    void Clear() { Truncate(0); }

    // The element at `index`, without growing (GrowAt grows).
    T& operator[](u32 index) { return data[index]; }
    const T& operator[](u32 index) const { return data[index]; }

    T* begin() { return data; }
    T* end() { return data + count; }
    const T* begin() const { return data; }
    const T* end() const { return data + count; }

    // The capacity a full array grows to when it holds `n` elements: the next multiple of the step
    // above n (the growth of PushBack, EmplaceBack and Insert).
    u32 GrownCapacity(u32 n) const { return (n / step + 1) * step; }

    // Grows the array to exactly `n` elements, value-initialising the new ones; a smaller `n` only
    // lowers the count (seen only for elements with nothing to destroy; the bucket array of the map constructor in
    // src/game/CPowerBombMovement/CPowerBombMovement_Map_ovb0015.cpp).
    void Resize(u32 n) {
        u32 old = count;
        if (old < n) {
            T* p;
            if (capacity >= n) {
                p = data;
            } else {
                p = MoveTo(n);
                capacity = n;
                old = count;
                data = p;
            }
            if constexpr (kTrivial) {
                __builtin_memset(p + old, 0, (u64)(n - old) * sizeof(T));
            } else {
                for (u32 i = old; i < n; ++i)
                    new (&p[i]) T();
            }
        } else if (old == n) {
            return;
        }
        count = n;
    }

    // Takes over other's array after destroying the elements (the old array is not freed;
    // fn_71002b9bbc and its copies).
    CRntVector& operator=(CRntVector&& other) {
        if (this != &other) {
            Clear();
            allocator = other.allocator;
            flags = other.flags;
            step = other.step;
            grow_on_access = other.grow_on_access;
            count = other.count;
            capacity = other.capacity;
            data = other.data;
            other.data = nullptr;
            other.count = 0;
            other.capacity = 0;
        }
        return *this;
    }

    // Destroys the element at `index` and moves the later ones down. Unverified: fn_71002b9908
    // keeps the loop counter and the source offset in separate registers.
    void EraseAt(u32 index) {
        if (index < count) {
            if constexpr (kTrivial) {
                T* p = data + index;
                __builtin_memcpy(p, p + 1, (count - index - 1) * sizeof(T));
            } else {
                data[index].~T();
                for (u32 i = index; i < count - 1; ++i) {
                    new (&data[i]) T(static_cast<T&&>(data[i + 1]));
                    data[i + 1].~T();
                }
            }
            count = count - 1;
        }
    }

    // Removes the first element equal to `value`, shifting the rest down bitwise
    // (fn_71002ae87c inlines it).
    void Remove(const T& value) {
        u32 n = count;
        for (u32 i = 0; i < n; ++i) {
            if (data[i] == value) {
                __builtin_memcpy(&data[i], &data[i + 1], (u64)(n - i - 1) * sizeof(T));
                --count;
                return;
            }
        }
    }

    // The element at `index`. When grow_on_access is set, an index past the end first grows the
    // array to the next multiple of the step and then to exactly index + 1 elements,
    // value-initialising the new ones (fn_71000305d8, fn_71002b9ed8 and their copies). The
    // capacity stays in a register between the two steps. Declared `inline`, which gives it the
    // compiler's inline hint: a use whose inline cost is at or under the hint threshold (325 against
    // the plain 250) is inlined, as with a constant index or a byte array (cost 320), and a costlier
    // one stays a call to an out-of-line copy (cost 350 and up), as the original has both. Only the
    // functions that are one of those out-of-line copies, named by address, are marked
    // `__attribute__((flatten))`, to pull the body into the named wrapper.
    inline T& GrowAt(u32 index) {
        if (grow_on_access && count <= index) {
            u32 cap = capacity;
            if (cap <= index && step != 0) {
                u32 grown = (index / step + 1) * step;
                if (cap < grown) {
                    Reallocate(grown);
                    cap = grown;
                }
            }
            u32 n = index + 1;
            if (cap < n)
                Reallocate(n);
            if constexpr (kTrivial) {
                __builtin_memset(&data[count], 0, (u64)(n - count) * sizeof(T));
            } else {
                for (u32 i = count; i < n; ++i)
                    new (&data[i]) T();
            }
            count = n;
        }
        return data[index];
    }

    // Moves `value` in at `index`, shifting the elements after it up (fn_71000d37d8,
    // fn_71002b9c74 and their copies). Appending grows like PushBack, including its hang.
    void Insert(T&& value, u32 index) {
        u32 cap = capacity;
        u32 n = count;
        T* p;
        if (n == index) {
            u32 new_capacity = cap;
            if (cap <= n && step != 0)
                new_capacity = (index / step + 1) * step;
            if ((s32)new_capacity <= (s32)index)
                for (;;) {
                }
            if (cap < new_capacity) {
                p = MoveTo(new_capacity);
                index = count;
                data = p;
                capacity = new_capacity;
            } else {
                p = data;
            }
        } else {
            if (cap <= n && step != 0) {
                u32 grown = (n / step + 1) * step;
                if (cap < grown) {
                    Reallocate(grown);
                    n = count;
                }
            }
            for (u32 i = n - 1; i >= index; --i) {
                T* q = &data[i];
                new (q + 1) T(static_cast<T&&>(*q));
                data[i].~T();
                if (i == 0)
                    break;
            }
            p = data;
        }
        new (&p[index]) T(static_cast<T&&>(value));
        ++count;
    }

    // PushBack's growth with a move-constructed element.
    void EmplaceBack(T&& value) {
        u32 n = count;
        u32 old_capacity = capacity;
        u32 new_capacity = old_capacity;
        if (old_capacity <= n && step != 0)
            new_capacity = (n / step + 1) * step;
        if ((s32)n >= (s32)new_capacity)
            for (;;) {
            }
        if (old_capacity < new_capacity) {
            Reallocate(new_capacity);
            n = count;
        }
        new (&data[n]) T(static_cast<T&&>(value));
        ++count;
    }

    // EmplaceBack with a copy-constructed element.
    void PushBackCopy(const T& value) {
        u32 n = count;
        u32 old_capacity = capacity;
        u32 new_capacity = old_capacity;
        if (old_capacity <= n && step != 0)
            new_capacity = (n / step + 1) * step;
        if ((s32)n >= (s32)new_capacity)
            for (;;) {
            }
        Reserve(new_capacity);
        n = count;
        new (&data[n]) T(value);
        ++count;
    }

    // Makes room for n elements (the capacity becomes n; the count stays), moving the elements over and freeing the
    // old array
    // (fn_710001e4e8 for base::core::AssetName; fn_7100c77cd0 inlines it).
    void Reserve(u32 n) {
        if (capacity < n) {
            T* p = static_cast<T*>(allocator->Allocate((u64)n * sizeof(T), 8, flags));
            if (data) {
                if constexpr (kTrivial) {
                    __builtin_memcpy(p, data, (u64)count * sizeof(T));
                } else {
                    T* src = data;
                    T* dst = p;
                    for (u32 i = 0; i < count; ++i, ++dst, ++src) {
                        new (dst) T(static_cast<T&&>(*src));
                        src->~T();
                    }
                }
                allocator->Free(data);
            }
            data = p;
            capacity = n;
        }
    }

    // InsertCopy with a moved element (fn_710001ead8). Trial name: Insert above grows inline.
    void InsertMove(T&& value, u32 index) {
        u32 n = count;
        u32 cap = capacity;
        if (n == index) {
            if (cap <= n && step != 0)
                cap = (index / step + 1) * step;
            if ((s32)cap <= (s32)index)
                for (;;) {
                }
            Reserve(cap);
            new (&data[count]) T(static_cast<T&&>(value));
        } else {
            if (cap <= n && step != 0)
                cap = (n / step + 1) * step;
            Reserve(cap);
            for (u32 i = count - 1; i >= index; --i) {
                new (&data[i + 1]) T(static_cast<T&&>(data[i]));
                data[i].~T();
                if (i == 0)
                    break;
            }
            new (&data[index]) T(static_cast<T&&>(value));
        }
        ++count;
    }

private:
    static constexpr bool kTrivial = __is_trivially_copyable(T);

    // Trivially copyable elements are copied with memcpy; others are moved one by one and the
    // old ones destroyed.
    // Allocates new_capacity elements and moves the elements over, freeing the old array.
    T* MoveTo(u32 new_capacity) {
        T* p = static_cast<T*>(allocator->Allocate((u64)new_capacity * sizeof(T), 8, flags));
        if (data) {
            if constexpr (kTrivial) {
                __builtin_memcpy(p, data, (u64)count * sizeof(T));
            } else {
                T* src = data;
                T* dst = p;
                for (u32 i = 0; i < count; ++i, ++dst, ++src) {
                    new (dst) T(static_cast<T&&>(*src));
                    src->~T();
                }
            }
            allocator->Free(data);
        }
        return p;
    }

    T* Reallocate(u32 new_capacity) {
        T* p = MoveTo(new_capacity);
        data = p;
        capacity = new_capacity;
        return p;
    }

public:
};
static_assert(sizeof(CRntVector<void*>) == 0x28, "CRntVector layout");

template <class T>
CRntVector<T>::CRntVector(const CRntVector& other)
    : step(other.step), grow_on_access(other.grow_on_access), flags(other.flags), allocator(other.allocator) {
    Reserve(other.capacity);
    if constexpr (kTrivial) {
        __builtin_memcpy(data, other.data, (u64)other.count * sizeof(T));
        count = other.count;
    } else if (other.count != 0) {
        const T* end = other.data + other.count;
        for (const T* p = other.data; p != end; ++p) {
            u32 n = count;
            u32 new_capacity = capacity;
            if (new_capacity <= n && step != 0)
                new_capacity = (n / step + 1) * step;
            if ((s32)n >= (s32)new_capacity)
                for (;;) {
                }
            Reserve(new_capacity);
            new (&data[count]) T(*p);
            ++count;
        }
    }
}


template <class T>
void CRntVector<T>::Assign(const CRntVector& other) {
    Clear();
    Reserve(other.capacity);
    if constexpr (kTrivial) {
        __builtin_memcpy(data, other.data, (u64)other.count * sizeof(T));
        count = other.count;
    } else if (other.count != 0) {
        const T* end = other.data + other.count;
        for (const T* p = other.data; p != end; ++p) {
            u32 n = count;
            u32 new_capacity = capacity;
            if (new_capacity <= n && step != 0)
                new_capacity = (n / step + 1) * step;
            if ((s32)n >= (s32)new_capacity)
                for (;;) {
                }
            Reserve(new_capacity);
            new (&data[count]) T(*p);
            ++count;
        }
    }
}

}  // namespace base::global
