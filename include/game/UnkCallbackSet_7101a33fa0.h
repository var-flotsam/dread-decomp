#pragma once

// The callback set of vtable 0x7101a33fa0 and move constructor fn_71007b1928 (0x40 bytes): the shared
// base (game/UnkCallbackBase.h) and a counted owner; the 0x48-byte array element that adds a u32 after
// it; and the engine array of those elements (base::global::CRntVector's layout) with its iterator,
// whose out-of-line copies are in the CCharClassWaterPoolComponent, CChangeStateDoorsLogicAction and
// CThermalDeviceComponent units (src/game/CCharClassWaterPoolComponent/fn_710090dbb4.cpp). The address
// is in the names because the set of vtable 0x7101a20950 (game/UnkCallbackSet_7101a20950.h) has the
// same layout, and its element and array are UnkCallbackSetElem and UnkCallbackSetVector
// (game/UnkCallbackSetVector.h).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include "base/CountedRef.h"
#include "base/ErasedValueVector.h"
#include "base/global/CRntVector.h"
#include "game/UnkCallbackBase.h"

struct UnkCallbackSet_7101a33fa0 : UnkCallbackBase {  // vtable g_unk_7101a33fa0
    virtual void vf8();
    base::CountedRef owner;

    UnkCallbackSet_7101a33fa0(const UnkCallbackSet_7101a33fa0& other) {
        owner.ptr = nullptr;
        owner.Set(other.owner.ptr);
        field_0x30 = other.field_0x30;
        fn_710023b29c(&callbacks, &other.callbacks);
    }

    UnkCallbackSet_7101a33fa0(UnkCallbackSet_7101a33fa0&& other);  // fn_71007b1928

    __attribute__((always_inline)) ~UnkCallbackSet_7101a33fa0() {
        if (base::RefCounted* p = owner.ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }

    __attribute__((always_inline)) UnkCallbackSet_7101a33fa0& operator=(const UnkCallbackSet_7101a33fa0& other) {
        const base::CountedRef* from = &other.owner;  // evaluated first, as `owner = other.owner` would be
        fn_710031d208(&owner, from);
        field_0x30 = other.field_0x30;
        fn_710023b29c(&callbacks, &other.callbacks);
        return *this;
    }

    // The source is left empty: its list cleared (fn_7100ad3588) and its owner released.
    __attribute__((always_inline)) UnkCallbackSet_7101a33fa0& operator=(UnkCallbackSet_7101a33fa0&& other) {
        fn_710031d208(&owner, &other.owner);
        field_0x30 = other.field_0x30;
        fn_710023b29c(&callbacks, &other.callbacks);
        other.field_0x30 = 0;
        fn_7100ad3588(&other.callbacks);
        if (base::RefCounted* p = other.owner.ptr) {
            if (--p->ref_count == 0)
                p->Delete();
            other.owner.ptr = nullptr;
        }
        return *this;
    }
};

struct UnkCallbackSetElem_7101a33fa0 {
    UnkCallbackSet_7101a33fa0 set;
    u32 field_0x40;
};

// The cached (index, element) value: empty (0), owned (1) or referring to the iterator's (2).
struct UnkIterValue_7101a33fa0 {
    struct Value {
        u32 index;
        UnkCallbackSetElem_7101a33fa0 element;
    };
    alignas(8) u8 storage[sizeof(Value)];
    u32 state;

    struct Ref {
        u32* index;
        UnkCallbackSetElem_7101a33fa0* element;
    };

    UnkIterValue_7101a33fa0() : state(0) {}
    // An owned value either way: a reference's element is moved into a value of its own.
    __attribute__((always_inline)) void MoveFrom(UnkIterValue_7101a33fa0& other) {
        state = 0;
        Value* value = reinterpret_cast<Value*>(storage);
        if (other.state == 1) {
            state = 1;
            Value* from = reinterpret_cast<Value*>(other.storage);
            value->index = from->index;
            new (&value->element) UnkCallbackSetElem_7101a33fa0(static_cast<UnkCallbackSetElem_7101a33fa0&&>(from->element));
        } else if (other.state == 2) {
            state = 1;
            const Ref* ref = reinterpret_cast<const Ref*>(other.storage);
            UnkCallbackSetElem_7101a33fa0* element = ref->element;
            value->index = *ref->index;
            new (&value->element) UnkCallbackSetElem_7101a33fa0(static_cast<UnkCallbackSetElem_7101a33fa0&&>(*element));
        }
    }
    ~UnkIterValue_7101a33fa0() {
        if (state == 2) {
        } else if (state == 1) {
            reinterpret_cast<Value*>(storage)->~Value();
        } else {
            return;
        }
        state = 0;
    }
};

// Sync is the iterator's sync function: re-points `current` at the iterator's index and
// element, or resets it (one per copy of the collection functions).
template <void (*Sync)(void*)>
struct UnkIter_7101a33fa0 {
    u32 index;
    UnkCallbackSetElem_7101a33fa0* element;
    UnkIterValue_7101a33fa0 current;

    UnkIter_7101a33fa0(u32 index, UnkCallbackSetElem_7101a33fa0* element);
    inline UnkIter_7101a33fa0& operator=(const UnkIter_7101a33fa0& other) {
        if (this != &other) {
            index = other.index;
            element = other.element;
            Sync(this);
        }
        return *this;
    }
};

template <void (*Sync)(void*)>
inline UnkIter_7101a33fa0<Sync>::UnkIter_7101a33fa0(u32 index, UnkCallbackSetElem_7101a33fa0* element)
    : index(index), element(element) {
    Sync(this);
}

// The template arguments named Reserve and PushBack are the array type's out-of-line copies of them.
struct UnkCallbackSetVector_7101a33fa0 {
    UnkCallbackSetElem_7101a33fa0* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool field_0x14;
    u32 flags;
    base::IAllocator* allocator;

    template <void (*Reserve)(UnkCallbackSetVector_7101a33fa0*, u32),
              void (*PushBack)(UnkCallbackSetVector_7101a33fa0*, const UnkCallbackSetElem_7101a33fa0*)>
    __attribute__((always_inline)) void CopyConstruct(const UnkCallbackSetVector_7101a33fa0& other) {
        data = nullptr;
        count = 0;
        capacity = 0;
        step = other.step;
        field_0x14 = other.field_0x14;
        flags = other.flags;
        allocator = other.allocator;
        Reserve(this, other.capacity);
        for (const UnkCallbackSetElem_7101a33fa0 *p = other.data, *end = p + other.count; p != end; ++p)
            PushBack(this, p);
    }

    __attribute__((always_inline)) void Reserve(u32 n) {
        if (capacity >= n)
            return;
        UnkCallbackSetElem_7101a33fa0* p = static_cast<UnkCallbackSetElem_7101a33fa0*>(
            allocator->Allocate((u64)n * sizeof(UnkCallbackSetElem_7101a33fa0), 8, flags));
        if (data) {
            UnkCallbackSetElem_7101a33fa0* src = data;
            UnkCallbackSetElem_7101a33fa0* dst = p;
            for (u32 i = 0; i < count; ++i, ++dst, ++src) {
                new (dst) UnkCallbackSetElem_7101a33fa0(static_cast<UnkCallbackSetElem_7101a33fa0&&>(*src));
                src->~UnkCallbackSetElem_7101a33fa0();
            }
            allocator->Free(data);
        }
        data = p;
        capacity = n;
    }

    __attribute__((always_inline)) void Erase(u32 index) {
        if (index >= count)
            return;
        data[index].~UnkCallbackSetElem_7101a33fa0();
        for (u64 i = index; i < count - 1; ++i) {
            UnkCallbackSetElem_7101a33fa0* e = &data[i];
            new (e) UnkCallbackSetElem_7101a33fa0(static_cast<UnkCallbackSetElem_7101a33fa0&&>(e[1]));
            (&data[i])[1].~UnkCallbackSetElem_7101a33fa0();  // not data[i + 1], which indexes differently
        }
        --count;
    }

    __attribute__((always_inline)) u32 GrownCapacity() const {
        u32 n = capacity;
        if (n <= count && step != 0)
            n = (count / step + 1) * step;
        return n;
    }

    template <void (*Reserve)(UnkCallbackSetVector_7101a33fa0*, u32)>
    __attribute__((always_inline)) void Insert(UnkCallbackSetElem_7101a33fa0&& value, u32 index) {
        if (index == count) {
            u32 n = count;
            u32 new_capacity = capacity;
            if (new_capacity <= n && step != 0)
                new_capacity = (n / step + 1) * step;
            if ((s32)n >= (s32)new_capacity)  // hangs, as CRntVector::PushBack does
                for (;;) {
                }
            Reserve(this, new_capacity);
            new (&data[count]) UnkCallbackSetElem_7101a33fa0(static_cast<UnkCallbackSetElem_7101a33fa0&&>(value));
        } else {
            Reserve(this, GrownCapacity());
            for (u32 i = count - 1; i >= index; --i) {
                UnkCallbackSetElem_7101a33fa0* e = &data[i];
                new (&e[1]) UnkCallbackSetElem_7101a33fa0(static_cast<UnkCallbackSetElem_7101a33fa0&&>(*e));
                data[i].~UnkCallbackSetElem_7101a33fa0();
                if (i == 0)
                    break;
            }
            new (&data[index]) UnkCallbackSetElem_7101a33fa0(static_cast<UnkCallbackSetElem_7101a33fa0&&>(value));
        }
        ++count;
    }

    template <void (*Reserve)(UnkCallbackSetVector_7101a33fa0*, u32)>
    __attribute__((always_inline)) void PushBackCopy(const UnkCallbackSetElem_7101a33fa0& value) {
        u32 n = count;
        u32 new_capacity = capacity;
        if (new_capacity <= n && step != 0)
            new_capacity = (n / step + 1) * step;
        if ((s32)n >= (s32)new_capacity)  // hangs, as CRntVector::PushBack does
            for (;;) {
            }
        Reserve(this, new_capacity);
        new (&data[count]) UnkCallbackSetElem_7101a33fa0(value);
        ++count;
    }

    __attribute__((always_inline)) void Truncate(u32 size) {
        for (u64 i = size; i < count; ++i)
            data[i].~UnkCallbackSetElem_7101a33fa0();
        count = size;
    }
};

template <void (*Sync)(void*)>
static inline void Begin(const UnkCallbackSetVector_7101a33fa0* v, UnkIter_7101a33fa0<Sync>* out) {
    *out = UnkIter_7101a33fa0<Sync>(0, v->data);
}
