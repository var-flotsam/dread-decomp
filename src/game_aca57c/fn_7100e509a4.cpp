// Copy constructors of two records with arrays copied out of line (fn_710011d8b4,
// fn_71000cbae4) and a u16 array copied inline with its settings. The 0xa8-byte record resets
// its bounds at 0x30 (to an empty box) instead of copying them; the 0x80-byte one holds a string
// id at 0x10.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/UnkBounds.h"
#include "game/UnkTU108.h"
#include "game/UnkTU83.h"
#include "types.h"

struct UnkPart0 {
    u64 unk_0x0[5];

    UnkPart0(const UnkPart0& other);
};
inline UnkPart0::UnkPart0(const UnkPart0& other) { fn_710011d8b4(this, &other); }

// base::global::CRntVector's layout, copied out of line.
struct UnkPart48 {
    void* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool field_0x14;
    u32 flags;
    base::IAllocator* allocator;

    UnkPart48(const UnkPart48& other);
};
inline UnkPart48::UnkPart48(const UnkPart48& other) { fn_71000cbae4(this, &other); }

// base::global::CRntVector<u16>'s layout.
struct UnkU16Array_e509a4 {
    u16* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool field_0x14;
    u32 flags;
    base::IAllocator* allocator;

    // Takes the settings, reserves the source's capacity and copies the elements.
    UnkU16Array_e509a4(const UnkU16Array_e509a4& other)
        : data(nullptr), count(0), capacity(0), step(other.step), field_0x14(other.field_0x14),
          flags(other.flags), allocator(other.allocator) {
        u32 n = other.capacity;
        if (capacity < n) {
            u16* p = static_cast<u16*>(allocator->Allocate((u64)n * sizeof(u16), 8, flags));
            if (data) {
                __builtin_memcpy(p, data, (u64)count * sizeof(u16));
                allocator->Free(data);
            }
            data = p;
            capacity = n;
        }
        __builtin_memcpy(data, other.data, (u64)other.count * sizeof(u16));
        count = other.count;
    }
};

struct UnkRecordA8_e509a4 {
    UnkPart0 field_0x0;
    u32 field_0x28;
    bool field_0x2c;
    bool field_0x2d;
    UnkBounds field_0x30;
    u32 field_0x40;
    UnkPart48 field_0x48;
    UnkU16Array_e509a4 field_0x70;
    u32 field_0x98;
    u32 field_0x9c;
    u32 field_0xa0;
    u32 field_0xa4;

    __attribute__((always_inline)) UnkRecordA8_e509a4(const UnkRecordA8_e509a4& other)
        : field_0x0(other.field_0x0), field_0x28(other.field_0x28), field_0x2c(other.field_0x2c), field_0x2d(true),
          field_0x40(other.field_0x40), field_0x48(other.field_0x48), field_0x70(other.field_0x70),
          field_0x98(other.field_0x98), field_0x9c(other.field_0x9c), field_0xa0(other.field_0xa0),
          field_0xa4(other.field_0xa4) {}
};
static_assert(sizeof(UnkRecordA8_e509a4) == 0xa8, "UnkRecordA8_e509a4 layout");

void fn_7100e509a4(UnkRecordA8_e509a4* self, const UnkRecordA8_e509a4& other) { new (self) UnkRecordA8_e509a4(other); }

struct UnkRecord80_7100e509a4 {
    u32 field_0x0;
    u32 field_0x4;
    u32 field_0x8;
    u32 field_0xc;
    base::global::CStrId field_0x10;
    UnkPart48 field_0x18;
    UnkU16Array_e509a4 field_0x40;
    u32 field_0x68;
    u32 field_0x6c;
    u32 field_0x70;
    u32 field_0x74;
    u32 field_0x78;

    __attribute__((always_inline)) UnkRecord80_7100e509a4(const UnkRecord80_7100e509a4& other)
        : field_0x0(other.field_0x0), field_0x4(other.field_0x4), field_0x8(other.field_0x8),
          field_0xc(other.field_0xc), field_0x10(other.field_0x10), field_0x18(other.field_0x18),
          field_0x40(other.field_0x40), field_0x68(other.field_0x68), field_0x6c(other.field_0x6c),
          field_0x70(other.field_0x70), field_0x74(other.field_0x74), field_0x78(other.field_0x78) {}
};
static_assert(sizeof(UnkRecord80_7100e509a4) == 0x80, "UnkRecord80_7100e509a4 layout");

void fn_7100e5190c(UnkRecord80_7100e509a4* self, const UnkRecord80_7100e509a4& other) { new (self) UnkRecord80_7100e509a4(other); }

// Move-assignment of an array of plain values: unless assigning to itself, takes over the other's
// array and settings (the old storage is not freed) and leaves the other empty.
template <class A>
static inline void MoveAssign(A* self, A* other) {
    if (self != other) {
        self->count = 0;
        self->allocator = other->allocator;
        self->flags = other->flags;
        self->step = other->step;
        self->field_0x14 = other->field_0x14;
        self->count = other->count;
        self->capacity = other->capacity;
        self->data = other->data;
        other->data = nullptr;
        other->count = 0;
        other->capacity = 0;
    }
}

// The 0x80-byte record's move-assignment: copies the words, releases and takes over the id
// (leaving the pool's empty string), then moves the arrays.
UnkRecord80_7100e509a4* fn_7100e51a60(UnkRecord80_7100e509a4* self, UnkRecord80_7100e509a4* other) {
    self->field_0x0 = other->field_0x0;
    self->field_0x4 = other->field_0x4;
    self->field_0x8 = other->field_0x8;
    self->field_0xc = other->field_0xc;
    if (base::global::StringPool* pool = g_string_pool) {
        base::global::StringPoolEntry*& data = self->field_0x10.data;
        if (data && data != &pool->empty) {
            --data->ref_count;
            if (data->ref_count == 0) {
                StringPool_Release(pool, data);
                pool = g_string_pool;
            }
        }
        data = &pool->empty;
    }
    self->field_0x10.data = other->field_0x10.data;
    other->field_0x10.data = &g_string_pool->empty;
    MoveAssign(&self->field_0x18, &other->field_0x18);
    MoveAssign(&self->field_0x40, &other->field_0x40);
    self->field_0x68 = other->field_0x68;
    self->field_0x6c = other->field_0x6c;
    self->field_0x70 = other->field_0x70;
    self->field_0x74 = other->field_0x74;
    self->field_0x78 = other->field_0x78;
    return self;
}
