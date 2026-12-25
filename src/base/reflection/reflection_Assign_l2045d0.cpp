// Unit 281 ("base::reflection"): the rectangle-entry owner's copy assignment (the owner
// src/base/reflection/reflection_rects_ovb0061.cpp constructs), member by member.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/reflection.h"
#include "base/reflection/UnkRectEntries_ovb0061.h"
#include "types.h"

// A pointer array, assigned by copying the other's pointers in.
struct UnkRectPtrList_l2045d0 : UnkRectPtrArray_ovb0061 {
    UnkRectPtrList_l2045d0& operator=(const UnkRectPtrList_l2045d0& other) {
        if (this != &other) {
            count = 0;
            Reserve(other.capacity);
            __builtin_memcpy(data, other.data, (u64)other.count * sizeof(void*));
            count = other.count;
        }
        return *this;
    }
};

struct UnkRectColor_l2045d0 {
    f32 r, g, b, a;

    UnkRectColor_l2045d0& operator=(const UnkRectColor_l2045d0& o) {
        r = o.r;
        g = o.g;
        b = o.b;
        a = o.a;
        return *this;
    }
};

struct UnkRectName_l2045d0 {
    base::global::CRntString str;

    UnkRectName_l2045d0& operator=(const UnkRectName_l2045d0& o) {
        CRntString_Assign(&str, &o.str);
        return *this;
    }
};

struct UnkRectParent_ovb0061;
struct UnkRectView_ovb0061;

// The fallback rectangle, the parent stack and the view: copied as one block.
struct UnkRectLayout_l2045d0 {
    UnkRectValue_ovb0061 fallback;    // +0x0
    UnkRectParent_ovb0061* stack[8];  // +0x18
    u32 depth;                        // +0x58
    u64 field_0x60;
    u64 field_0x68;
    UnkRectView_ovb0061* context;     // +0x70
};
static_assert(sizeof(UnkRectLayout_l2045d0) == 0x78, "UnkRectLayout_l2045d0 layout");

struct UnkRectDisplay_l2045d0 {
    u32 field_0x0;
    u32 field_0x4;
};

struct UnkRectFlags_l2045d0 {
    bool field_0x0;
    bool enabled;
    bool field_0x2;
    bool field_0x3;
    bool field_0x4;
};

struct UnkRectOwner_l2045d0 {
    u32 field_0x0;
    UnkRectEntries_ovb0061 entries;    // +0x8
    UnkRectLayout_l2045d0 layout;      // +0x30
    UnkRectPtrList_l2045d0 field_0xa8;
    UnkRectDisplay_l2045d0 display;    // +0xd0
    UnkRectColor_l2045d0 color;        // +0xd8
    UnkRectPtrList_l2045d0 items;      // +0xe8
    UnkRectName_l2045d0 name;          // +0x110
    UnkRectFlags_l2045d0 flags;        // +0x140
};
static_assert(__builtin_offsetof(UnkRectOwner_l2045d0, name) == 0x110, "UnkRectOwner_l2045d0 layout");
static_assert(__builtin_offsetof(UnkRectOwner_l2045d0, flags) == 0x140, "UnkRectOwner_l2045d0 layout");

// Copy assignment of the entries: emptied, reserved to the other's capacity, and each appended.
static inline void AssignEntries(UnkRectEntries_ovb0061* self, const UnkRectEntries_ovb0061* other) {
    if (self != other) {
        self->count = 0;
        u32 capacity = other->capacity;
        if (self->capacity < capacity)
            self->Reallocate(other->capacity);
        for (const UnkRectEntry_ovb0061 *e = other->data, *end = e + other->count; e != end; ++e)
            fn_7100204460(self, e);
    }
}

UnkRectOwner_l2045d0* fn_71002045d0(UnkRectOwner_l2045d0* self, const UnkRectOwner_l2045d0* other) {
    self->field_0x0 = other->field_0x0;
    AssignEntries(&self->entries, &other->entries);
    self->layout = other->layout;
    self->field_0xa8 = other->field_0xa8;
    self->display = other->display;
    self->color = other->color;
    self->items = other->items;
    self->name = other->name;
    self->flags = other->flags;
    return self;
}
