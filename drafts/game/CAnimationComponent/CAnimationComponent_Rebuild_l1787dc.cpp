// CAnimationComponent unit: rebuilds the component's list of entries from the owner's char class,
// keeping those whose required flags the component allows, sorts it and optionally applies it.
// Names and layouts are placeholders.

#include "base/UnkCountedResource.h"
#include "base/UnkReleasedStrId.h"
#include "base/global/CRntVector.h"
#include "base/reflection/UnkReflCast.h"
#include "types.h"

const base::reflection::CClass* fn_71011abbd4();  // CCharClass::refl_GetClass

// A counted resource with the flags it requires.
struct UnkAnimEntry : UnkCountedResource {
    u8 pad_0x58[0x8];
    u32 required_flags;
};
static_assert(__builtin_offsetof(UnkAnimEntry, required_flags) == 0x60, "UnkAnimEntry layout");

// A counted reference to an entry.
struct UnkAnimEntryRef {
    UnkAnimEntry* ptr;

    UnkAnimEntryRef(const UnkAnimEntryRef& other) {
        ptr = nullptr;
        *this = other;
    }
    UnkAnimEntryRef& operator=(const UnkAnimEntryRef& other) {
        if (ptr != other.ptr) {
            UnkAnimEntry* p = other.ptr;
            if (p)
                ++p->ref_count;
            UnkAnimEntry* old = ptr;
            if (old && --old->ref_count == 0)
                fn_710001737c(old);
            ptr = p;
        }
        return *this;
    }
    ~UnkAnimEntryRef() {
        UnkAnimEntry* p = ptr;
        if (p && --p->ref_count == 0)
            fn_710001737c(p);
    }
    UnkAnimEntry* operator->() const { return ptr; }
};

// The entries under their names (a small dictionary: values and keys in parallel arrays).
struct UnkAnimEntryDict {
    UnkAnimEntryRef* values;
    UnkReleasedStrId* keys;
    u32 count;
    u32 capacity;
    u32 step;
    u32 flags;
    base::IAllocator* allocator;

    explicit UnkAnimEntryDict(const UnkAnimEntryDict& other);

    void Clear() {
        if (keys) {
            for (u64 i = 0; i < count; ++i)
                keys[i].~UnkReleasedStrId();
        }
        if (values) {
            for (u64 i = 0; i < count; ++i)
                values[i].~UnkAnimEntryRef();
        }
        count = 0;
    }
    ~UnkAnimEntryDict() {
        Clear();
        if (keys)
            allocator->Free(keys);
        if (values)
            allocator->Free(values);
    }
};

void fn_71002a6ab8(UnkAnimEntryDict* self, const UnkAnimEntryDict* other);

inline UnkAnimEntryDict::UnkAnimEntryDict(const UnkAnimEntryDict& other) {
    fn_71002a6ab8(this, &other);
}

struct UnkCharClass {
    u8 pad_0x0[0xd0];
    UnkAnimEntryDict entries;
};

struct UnkAnimOwner {
    u8 pad_0x0[0x28];
    base::reflection::ReflectedObject* char_class;
};

using UnkAnimEntryVec = base::global::CRntVector<UnkAnimEntryRef>;

struct UnkAnimComponent {
    u8 pad_0x0[0x30];
    UnkAnimOwner* owner;
    u8 pad_0x38[0x10];
    UnkAnimEntryVec entries;
    u32 allowed_flags;
};
static_assert(__builtin_offsetof(UnkAnimComponent, entries) == 0x48, "UnkAnimComponent layout");
static_assert(__builtin_offsetof(UnkAnimComponent, allowed_flags) == 0x70, "UnkAnimComponent layout");

void fn_710117c2e4(UnkAnimEntryVec* vec, u32 capacity);  // reserve
void fn_710117c430(UnkAnimEntryRef* begin, UnkAnimEntryRef* end);  // sort
void fn_7101178b00(UnkAnimComponent* self, bool flag, f32 value);

inline void PushEntry(UnkAnimEntryVec* vec, const UnkAnimEntryRef& entry) {
    u32 n = vec->count;
    u32 new_capacity = vec->capacity;
    if (new_capacity <= n && vec->step != 0)
        new_capacity = (n / vec->step + 1) * vec->step;
    if ((s32)n >= (s32)new_capacity)
        for (;;) {
        }
    fn_710117c2e4(vec, new_capacity);
    new (&vec->data[vec->count]) UnkAnimEntryRef(entry);
    ++vec->count;
}

void fn_71011787dc(UnkAnimComponent* self, bool apply) {
    self->entries.Clear();

    base::reflection::ReflectedObject* obj = self->owner->char_class;
    UnkCharClass* char_class = nullptr;
    if (obj)
        char_class = fn_710009d50c(obj->refl_GetDynamicClass(), fn_71011abbd4())
                         ? reinterpret_cast<UnkCharClass*>(obj)
                         : nullptr;

    UnkAnimEntryDict all(char_class->entries);
    UnkAnimEntryRef* values = all.values;
    if (u64 i = all.count) {
        do {
            UnkAnimEntryRef entry = values[i - 1];
            if ((~self->allowed_flags & entry->required_flags) == 0)
                PushEntry(&self->entries, entry);
        } while (--i != 0);
    }
    fn_710117c430(self->entries.begin(), self->entries.end());
    if (apply)
        fn_7101178b00(self, true, -1.0f);
}
