// A copy of fn_71002475b0 (src/game_71001e2acc/fn_71002475b0.cpp) with its own sync function and set
// class: Begin of a reflected array of callback sets without the value after each set, whose sets are
// UnkCallbackSet (vtable 0x7101a33fa0, as in src/game/CCharClassWaterPoolComponent/fn_710090dbb4.cpp;
// fn_7100d88e14). Names are placeholders.
#include "base/ErasedValueVector.h"
#include "base/global/CRntVector.h"
#include "game/UnkCallbackBase.h"
#include "game/UnkTU2523.h"

struct UnkCallbackSet : UnkCallbackBase {
    virtual void vf8();
    UnkRefCounted* owner;

    UnkCallbackSet(const UnkCallbackSet& other) : owner(nullptr) {
        UnkRefCounted* p = other.owner;
        if (p != owner) {
            if (p)
                ++p->ref_count;
            if (UnkRefCounted* old = owner) {
                if (--old->ref_count == 0)
                    old->Delete();
            }
            owner = p;
        }
        field_0x30 = other.field_0x30;
        fn_710023b29c(&callbacks, &other.callbacks);
    }

    UnkCallbackSet(UnkCallbackSet&& other);  // fn_71007b1928

    __attribute__((always_inline)) ~UnkCallbackSet() {
        if (UnkRefCounted* p = owner) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
};

struct UnkCallbackSetElem_7100d88e14 {
    UnkCallbackSet set;
};

// The cached (index, element) value: empty (0), owned (1) or referring to the iterator's (2).
struct UnkIterValue_7100d88e14 {
    struct Value {
        u32 index;
        UnkCallbackSetElem_7100d88e14 element;
    };
    alignas(8) u8 storage[sizeof(Value)];
    u32 state;

    struct Ref {
        u32* index;
        UnkCallbackSetElem_7100d88e14* element;
    };

    UnkIterValue_7100d88e14() : state(0) {}
    // An owned value either way: a reference's element is moved into a value of its own.
    __attribute__((always_inline)) void MoveFrom(UnkIterValue_7100d88e14& other) {
        state = 0;
        Value* value = reinterpret_cast<Value*>(storage);
        if (other.state == 1) {
            state = 1;
            Value* from = reinterpret_cast<Value*>(other.storage);
            value->index = from->index;
            new (&value->element) UnkCallbackSetElem_7100d88e14(static_cast<UnkCallbackSetElem_7100d88e14&&>(from->element));
        } else if (other.state == 2) {
            state = 1;
            const Ref* ref = reinterpret_cast<const Ref*>(other.storage);
            UnkCallbackSetElem_7100d88e14* element = ref->element;
            value->index = *ref->index;
            new (&value->element) UnkCallbackSetElem_7100d88e14(static_cast<UnkCallbackSetElem_7100d88e14&&>(*element));
        }
    }
    ~UnkIterValue_7100d88e14() {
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
struct UnkIter {
    u32 index;
    UnkCallbackSetElem_7100d88e14* element;
    UnkIterValue_7100d88e14 current;

    UnkIter(u32 index, UnkCallbackSetElem_7100d88e14* element);
    inline UnkIter& operator=(const UnkIter& other) {
        if (this != &other) {
            index = other.index;
            element = other.element;
            Sync(this);
        }
        return *this;
    }
};

template <void (*Sync)(void*)>
inline UnkIter<Sync>::UnkIter(u32 index, UnkCallbackSetElem_7100d88e14* element) : index(index), element(element) {
    Sync(this);
}

struct UnkCallbackSetVector_7100d88e14 {
    UnkCallbackSetElem_7100d88e14* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool field_0x14;
    u32 flags;
    base::IAllocator* allocator;

    template <void (*Reserve)(UnkCallbackSetVector_7100d88e14*, u32),
              void (*PushBack)(UnkCallbackSetVector_7100d88e14*, const UnkCallbackSetElem_7100d88e14*)>
    void CopyConstruct(const UnkCallbackSetVector_7100d88e14& other) {
        data = nullptr;
        count = 0;
        capacity = 0;
        step = other.step;
        field_0x14 = other.field_0x14;
        flags = other.flags;
        allocator = other.allocator;
        Reserve(this, other.capacity);
        for (const UnkCallbackSetElem_7100d88e14 *p = other.data, *end = p + other.count; p != end; ++p)
            PushBack(this, p);
    }

    void Reserve(u32 n) {
        if (capacity >= n)
            return;
        UnkCallbackSetElem_7100d88e14* p =
            static_cast<UnkCallbackSetElem_7100d88e14*>(allocator->Allocate((u64)n * sizeof(UnkCallbackSetElem_7100d88e14), 8, flags));
        if (data) {
            UnkCallbackSetElem_7100d88e14* src = data;
            UnkCallbackSetElem_7100d88e14* dst = p;
            for (u32 i = 0; i < count; ++i, ++dst, ++src) {
                new (dst) UnkCallbackSetElem_7100d88e14(static_cast<UnkCallbackSetElem_7100d88e14&&>(*src));
                src->~UnkCallbackSetElem_7100d88e14();
            }
            allocator->Free(data);
        }
        data = p;
        capacity = n;
    }

    void Erase(u32 index) {
        if (index >= count)
            return;
        data[index].~UnkCallbackSetElem_7100d88e14();
        for (u64 i = index; i < count - 1; ++i) {
            UnkCallbackSetElem_7100d88e14* e = &data[i];
            new (e) UnkCallbackSetElem_7100d88e14(static_cast<UnkCallbackSetElem_7100d88e14&&>(e[1]));
            (&data[i])[1].~UnkCallbackSetElem_7100d88e14();  // not data[i + 1], which indexes differently
        }
        --count;
    }

    u32 GrownCapacity() const {
        u32 n = capacity;
        if (n <= count && step != 0)
            n = (count / step + 1) * step;
        return n;
    }

    // Reserve is this array type's out-of-line copy of Reserve.
    template <void (*Reserve)(UnkCallbackSetVector_7100d88e14*, u32)>
    void Insert(UnkCallbackSetElem_7100d88e14&& value, u32 index) {
        if (index == count) {
            u32 n = count;
            u32 new_capacity = capacity;
            if (new_capacity <= n && step != 0)
                new_capacity = (n / step + 1) * step;
            if ((s32)n >= (s32)new_capacity)  // hangs, as CRntVector::PushBack does
                for (;;) {
                }
            Reserve(this, new_capacity);
            new (&data[count]) UnkCallbackSetElem_7100d88e14(static_cast<UnkCallbackSetElem_7100d88e14&&>(value));
        } else {
            Reserve(this, GrownCapacity());
            for (u32 i = count - 1; i >= index; --i) {
                UnkCallbackSetElem_7100d88e14* e = &data[i];
                new (&e[1]) UnkCallbackSetElem_7100d88e14(static_cast<UnkCallbackSetElem_7100d88e14&&>(*e));
                data[i].~UnkCallbackSetElem_7100d88e14();
                if (i == 0)
                    break;
            }
            new (&data[index]) UnkCallbackSetElem_7100d88e14(static_cast<UnkCallbackSetElem_7100d88e14&&>(value));
        }
        ++count;
    }

    void Truncate(u32 size) {
        for (u64 i = size; i < count; ++i)
            data[i].~UnkCallbackSetElem_7100d88e14();
        count = size;
    }
};

template <void (*Sync)(void*)>
static inline void Begin(const UnkCallbackSetVector_7100d88e14* v, UnkIter<Sync>* out) {
    *out = UnkIter<Sync>(0, v->data);
}

void fn_7100d88e14(const UnkCallbackSetVector_7100d88e14* v, UnkIter<fn_7100d80b84>* out) {
    Begin(v, out);
}
