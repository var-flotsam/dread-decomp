// Unit 392: adds a record for a key unless one already refers to it, then sets the new record up from
// the key and the owner's source and makes room in the owner's pointer array.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/RefCounted.h"
#include "base/global/CRntVector.h"
#include "game/UnkTU377.h"
#include "types.h"

struct UnkRefVectorHolder_b47;
struct UnkRecord_l2c6684;
struct UnkHolder_2b6850;
struct UnkSource_2b6850;
struct UnkKey_l2c58cc;

char* fn_71002b679c(char* p0);
void fn_71002b6960(char* p0, char* p1);
void fn_71002b6850(UnkHolder_2b6850* self, const UnkSource_2b6850* source);
void fn_71002c6684(base::global::CRntVector<UnkRecord_l2c6684>* records, u32 n);

// The counted object a record refers to; it names the record's key.
struct UnkKeyed_l2c58cc : base::RefCounted {
    UnkKey_l2c58cc* key;  // 0x10
};

// A counted reference whose copy takes a new reference to the other's object.
struct UnkRecordRef_l2c58cc {
    UnkKeyed_l2c58cc* ptr;

    UnkRecordRef_l2c58cc() = default;
    UnkRecordRef_l2c58cc(const UnkRecordRef_l2c58cc& other) {
        ptr = nullptr;
        if (ptr != other.ptr) {
            UnkKeyed_l2c58cc* p = other.ptr;
            if (p)
                ++p->ref_count;
            UnkKeyed_l2c58cc* old = ptr;
            if (old && --old->ref_count == 0)
                old->Delete();
            ptr = p;
        }
    }
};

// An array of words in base::global::CRntVector's layout, copied with its settings.
struct UnkWordArray_l2c58cc {
    u32* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool field_0x14;
    u32 flags;
    base::IAllocator* allocator;

    UnkWordArray_l2c58cc() = default;
    UnkWordArray_l2c58cc(const UnkWordArray_l2c58cc& other)
        : data(nullptr), count(0), capacity(0), step(other.step), field_0x14(other.field_0x14),
          flags(other.flags), allocator(other.allocator) {
        Reserve(other.capacity);
        __builtin_memcpy(data, other.data, (u64)other.count * sizeof(u32));
        count = other.count;
    }

    void Reserve(u32 n) {
        if (capacity < n) {
            u32* p = static_cast<u32*>(allocator->Allocate((u64)n * sizeof(u32), 8, flags));
            if (data) {
                __builtin_memcpy(p, data, (u64)count * sizeof(u32));
                allocator->Free(data);
            }
            data = p;
            capacity = n;
        }
    }
};

struct UnkRecord_l2c58cc {
    UnkRecordRef_l2c58cc ref;    // 0x0
    u64 field_0x8;               // 0x8
    UnkWordArray_l2c58cc items;  // 0x10
    u32 field_0x38;              // 0x38

    UnkRecord_l2c58cc() { fn_71002b679c(reinterpret_cast<char*>(this)); }
    UnkRecord_l2c58cc(const UnkRecord_l2c58cc& other) = default;
    ~UnkRecord_l2c58cc() { fn_71002b67e8(reinterpret_cast<UnkRefVectorHolder_b47*>(this)); }

    UnkKey_l2c58cc* Key() const { return ref.ptr ? ref.ptr->key : nullptr; }
};
static_assert(sizeof(UnkRecord_l2c58cc) == 0x40, "layout");

// The records, in base::global::CRntVector's layout; it grows through fn_71002c6684.
struct UnkRecordList_l2c58cc {
    UnkRecord_l2c58cc* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool grow_on_access;
    u32 flags;
    base::IAllocator* allocator;

    void Reserve(u32 n) {
        fn_71002c6684(reinterpret_cast<base::global::CRntVector<UnkRecord_l2c6684>*>(this), n);
    }

    void PushBack(const UnkRecord_l2c58cc& value) {
        u32 n = count;
        u32 cap = capacity;
        if (cap <= n && step != 0)
            cap = (n / step + 1) * step;
        if ((s32)n >= (s32)cap)
            for (;;) {
            }
        Reserve(cap);
        new (&data[count]) UnkRecord_l2c58cc(value);
        count = count + 1;
    }

    UnkRecord_l2c58cc& At(u32 index) {
        if (index >= count) {
            if (grow_on_access) {
                u32 cap = capacity;
                if (cap <= index && step != 0)
                    cap = (index / step + 1) * step;
                Reserve(cap);
                u32 n = index + 1;
                Reserve(n);
                count = n;
            }
        }
        return data[index];
    }
};

struct UnkRecordOwner_l2c58cc {
    u8 pad_0x0[0x8];
    const UnkSource_2b6850* source;                 // 0x8
    u8 pad_0x10[0x8];
    UnkRecordList_l2c58cc records;                  // 0x18
    base::global::CRntVector<void*> pointers;       // 0x40
};
static_assert(__builtin_offsetof(UnkRecordOwner_l2c58cc, pointers) == 0x40, "layout");

bool fn_71002c58cc(UnkRecordOwner_l2c58cc* self, UnkKey_l2c58cc* key) {
    if (!key)
        return false;

    UnkRecordList_l2c58cc& records = self->records;
    bool found = false;
    UnkRecord_l2c58cc* end = records.data + records.count;
    for (UnkRecord_l2c58cc* it = records.data; it != end; ++it) {
        bool same = it->Key() == key;
        found |= same;
        if (same)
            break;
    }
    if (found)
        return false;

    {
        UnkRecord_l2c58cc record;
        u32 n = records.count;
        u32 cap = records.capacity;
        if (cap <= n && records.step != 0)
            cap = (n / records.step + 1) * records.step;
        if ((s32)n >= (s32)cap)
            for (;;) {
            }
        records.Reserve(cap);
        new (&records.data[records.count]) UnkRecord_l2c58cc(record);
        records.count = records.count + 1;
    }

    u32 n = self->records.count;
    u32 last;
    bool before_start = __builtin_sub_overflow(n, 1u, &last);
    if (before_start && self->records.grow_on_access) {
        u32 cap = self->records.capacity;
        if (cap <= last && self->records.step != 0)
            cap = (last / self->records.step + 1) * self->records.step;
        self->records.Reserve(cap);
        self->records.Reserve(0);
        self->records.count = 0;
    }
    UnkRecord_l2c58cc& added = self->records.data[last];
    self->pointers.Reserve(n);
    fn_71002b6960(reinterpret_cast<char*>(&added), reinterpret_cast<char*>(key));
    fn_71002b6850(reinterpret_cast<UnkHolder_2b6850*>(&added), self->source);
    return true;
}
