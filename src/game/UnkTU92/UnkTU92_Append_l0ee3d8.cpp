// Unit 92: appends an entry (a reflected value, its typed pointer and two more values) to a fixed-capacity
// list, taking over the source entry's values.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/reflection.h"
#include "base/reflection/CType.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "base/reflection/UnkReflValue.h"
#include "game/UnkTU80.h"
#include "types.h"

using base::reflection::UnkReflTypedPtr;
using base::reflection::UnkReflValue;

// A typed pointer that skips assigning itself.
struct UnkEntryTypedPtr_l0ee3d8 : UnkReflTypedPtr {
    UnkEntryTypedPtr_l0ee3d8& operator=(const UnkReflTypedPtr& other) {
        if (&other == this)
            return *this;
        char* t = other.type;
        void* p = other.ptr;
        type = t;
        ptr = p;
        return *this;
    }
};

// The value's address: through data when flagged or larger than 8 bytes, else in place.
static inline void* ValueAddress(UnkReflValue* v) {
    if (!v->type)
        return nullptr;
    if (v->by_reference == 1 || v->type->m_size > 8)
        return v->data;
    return v;
}

// The value as a typed pointer.
static inline UnkReflTypedPtr ValuePointer(UnkReflValue* v) {
    UnkReflTypedPtr pointer;
    pointer.type = reinterpret_cast<char*>(const_cast<base::reflection::CType*>(v->type));
    pointer.ptr = ValueAddress(v);
    return pointer;
}

struct UnkEntry_l0ee3d8 {
    UnkReflValue value;               // 0x0
    UnkEntryTypedPtr_l0ee3d8 target;  // 0x18
    u32 field_0x28;
    UnkReflValue value_0x30;  // 0x30
    UnkReflValue value_0x48;  // 0x48
    u64 field_0x60;

    UnkEntry_l0ee3d8(UnkEntry_l0ee3d8&& other) {
        fn_71000a179c(&value, &other.value);
        target.ptr = nullptr;
        target.type = nullptr;
        field_0x28 = other.field_0x28;
        fn_71000a179c(&value_0x30, &other.value_0x30);
        fn_71000a179c(&value_0x48, &other.value_0x48);
        field_0x60 = other.field_0x60;
        target = fn_710009c460(ValuePointer(&value));
    }
};
static_assert(sizeof(UnkEntry_l0ee3d8) == 0x68, "");

struct UnkEntryList_l0ee3d8 {
    u32 count;
    u8 storage[1];

    UnkEntry_l0ee3d8* At(u32 i) { return reinterpret_cast<UnkEntry_l0ee3d8*>(storage) + i; }
};

struct UnkEntryList_b0236;
struct UnkListEntry_b0236;

// NON_MATCHING(minor): registers only: one instruction uses another register
void fn_71000ee3d8(UnkEntryList_b0236* list, const UnkListEntry_b0236* source) {
    UnkEntryList_l0ee3d8* self = reinterpret_cast<UnkEntryList_l0ee3d8*>(list);
    UnkEntry_l0ee3d8* entry = reinterpret_cast<UnkEntry_l0ee3d8*>(const_cast<UnkListEntry_b0236*>(source));
    new (self->At(self->count)) UnkEntry_l0ee3d8(static_cast<UnkEntry_l0ee3d8&&>(*entry));
    ++self->count;
}
