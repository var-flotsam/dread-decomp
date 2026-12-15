// CCharClassWaterPoolComponent unit: inserts a copy of an entry (a callback set and a u32) at an index of
// the entry array, moving the later entries up one place (growing the array first); appending is
// fn_710090d1bc. Names and layouts are placeholders.
#include <new>

#include "base/ErasedValueVector.h"
#include "base/CountedRef.h"
#include "base/global/CRntVector.h"
#include "game/CCharClassWaterPoolComponent.h"
#include "types.h"

// A callback set's base: an owned array of callbacks and a count.
struct UnkPoolSetBase_l90d45c {  // vtable g_unk_7101a20998
    virtual void vf0();
    OwnedErasedValueVector callbacks;
    u32 field_0x30;

    UnkPoolSetBase_l90d45c() : field_0x30(0) {}
};

// A callback set with the refcounted owner it belongs to.
struct UnkPoolSet_l90d45c : UnkPoolSetBase_l90d45c {  // vtable g_unk_7101a33fa0
    virtual void vf8();
    base::CountedRef owner;

    UnkPoolSet_l90d45c(UnkPoolSet_l90d45c&& other);  // fn_71007b1928
    UnkPoolSet_l90d45c(const UnkPoolSet_l90d45c& other) {
        owner.ptr = nullptr;
        owner.Set(other.owner.ptr);
        field_0x30 = other.field_0x30;
        fn_710023b29c(&callbacks, &other.callbacks);
    }
    ~UnkPoolSet_l90d45c() {
        if (base::RefCounted* p = owner.ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
};

struct UnkPoolEntry_l90d45c {
    UnkPoolSet_l90d45c set;
    u32 field_0x40;
};
static_assert(sizeof(UnkPoolEntry_l90d45c) == 0x48, "layout");

using UnkPoolEntryVector_l90d45c = base::global::CRntVector<UnkPoolEntry_l90d45c>;

void fn_710090d45c(UnkPoolEntryVector_l90d45c* v, const UnkPoolEntry_l90d45c* value, u32 index) {
    if (index == v->count) {
        fn_710090d1bc(reinterpret_cast<UnkCallbackSetVector_7101a33fa0*>(v), reinterpret_cast<const UnkCallbackSetElem_7101a33fa0*>(value));
        return;
    }
    u32 n = v->capacity;
    if (n <= v->count && v->step != 0)
        n = (v->count / v->step + 1) * v->step;
    fn_710090d00c(reinterpret_cast<UnkCallbackSetVector_7101a33fa0*>(v), n);
    // The entries from the last down to the index move up one place (the index runs through -1 when it is 0).
    for (u32 i = v->count - 1; i >= index; --i) {
        UnkPoolEntry_l90d45c* from = &v->data[i];
        UnkPoolEntry_l90d45c* to = from + 1;
        new (&to->set) UnkPoolSet_l90d45c(static_cast<UnkPoolSet_l90d45c&&>(from->set));
        to->field_0x40 = from->field_0x40;
        v->data[i].~UnkPoolEntry_l90d45c();
        if (i == 0)
            break;
    }
    UnkPoolEntry_l90d45c* e = &v->data[index];
    new (&e->set) UnkPoolSet_l90d45c(value->set);
    e->field_0x40 = value->field_0x40;
    ++v->count;
}
