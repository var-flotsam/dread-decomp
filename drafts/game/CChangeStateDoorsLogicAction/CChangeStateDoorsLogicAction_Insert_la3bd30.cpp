// CChangeStateDoorsLogicAction unit: inserts a copy of a callback set (0x48 bytes) at an index of the set
// array, moving the later sets up one place after growing the array (fn_7100a3b8e0); at the end it appends
// (fn_7100a3ba90). Names and layouts are placeholders.
#include <new>

#include "base/ErasedValueVector.h"
#include "base/CountedRef.h"
#include "game/CCentralUnitAIComponent.h"
#include "game/CChangeStateDoorsLogicAction.h"
#include "game/CDemolitionBlockComponent.h"
#include "game/UnkTU341.h"
#include "types.h"

struct UnkDoorSetBase_la3bd30 {
    char* vtable;
    OwnedErasedValueVector callbacks;
    u32 field_0x30;

    UnkDoorSetBase_la3bd30() : vtable(reinterpret_cast<char*>(g_unk_7101a20998) + 0x10), field_0x30(0) {}
    ~UnkDoorSetBase_la3bd30() { vtable = reinterpret_cast<char*>(g_unk_7101a20998) + 0x10; }
};

// A callback set with the refcounted owner it belongs to; its move constructor is out of line
// (fn_71007b1928).
struct UnkDoorSet_la3bd30 : UnkDoorSetBase_la3bd30 {
    base::CountedRef owner;

    UnkDoorSet_la3bd30(const UnkDoorSet_la3bd30& other) {
        vtable = reinterpret_cast<char*>(g_unk_7101a33fa0) + 0x10;
        owner.ptr = nullptr;
        owner.Set(other.owner.ptr);
        field_0x30 = other.field_0x30;
        fn_710023b29c(&callbacks, &other.callbacks);
    }
    ~UnkDoorSet_la3bd30() {
        vtable = reinterpret_cast<char*>(g_unk_7101a33fa0) + 0x10;
        if (base::RefCounted* p = owner.ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
};

struct UnkDoorEntry_la3bd30 {
    UnkDoorSet_la3bd30 set;
    u32 field_0x40;
};
static_assert(sizeof(UnkDoorEntry_la3bd30) == 0x48, "entry size");

struct UnkDoorVector_la3bd30 {
    UnkDoorEntry_la3bd30* data;
    u32 count;
    u32 capacity;
    u32 step;
};

void fn_7100a3bd30(UnkDoorVector_la3bd30* self, const UnkDoorEntry_la3bd30* value, u32 index) {
    if (index == self->count) {
        fn_7100a3ba90(reinterpret_cast<UnkCallbackSetVector_7101a33fa0*>(self),
                      reinterpret_cast<const UnkCallbackSetElem_7101a33fa0*>(value));
        return;
    }
    u32 n = self->capacity;
    if (n <= self->count && self->step != 0)
        n = (self->count / self->step + 1) * self->step;
    fn_7100a3b8e0(reinterpret_cast<UnkCallbackSetVector_7101a33fa0*>(self), n);
    for (u32 i = self->count - 1; i >= index; --i) {
        UnkDoorEntry_la3bd30* from = &self->data[i];
        UnkDoorEntry_la3bd30* to = from + 1;
        fn_71007b1928(&to->set, &from->set);
        to->field_0x40 = from->field_0x40;
        self->data[i].~UnkDoorEntry_la3bd30();
        if (i == 0)
            break;
    }
    UnkDoorEntry_la3bd30* e = &self->data[index];
    new (&e->set) UnkDoorSet_la3bd30(value->set);
    e->field_0x40 = value->field_0x40;
    ++self->count;
}
