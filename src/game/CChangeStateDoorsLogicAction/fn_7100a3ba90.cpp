#include "types.h"
#include "base/UnkCallbackSet.h"
#include "base/ErasedValueVector.h"
#include "base/global/CRntVector.h"
#include "game/CCentralUnitAIComponent.h"
#include "game/CChangeStateDoorsLogicAction.h"
#include "game/UnkCameraCallbackBase_ovb0070.h"
#include "game/UnkCallbackSetVector.h"

struct Unk0_7100a3ba90 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    s32 field_0x8;  // 0x8
};

// This array's element: its set is of the class with the vtable g_unk_7101a33fa0, not the
// UnkCallbackSet_7101a20950 that UnkCallbackSetElem (game/UnkCallbackSetVector.h) holds. That header stands
// for the array's layout alone here, as it says (a copy constructed as UnkCallbackSetElem compiles to the
// same code and names the other class's vtable). The same function for another array of these sets is
// src/game/CCharClassWaterPoolComponent/fn_710090d1bc.cpp.
struct UnkSetElem_7100a3ba90 {
    void* vtable;                 // 0x0
    ErasedValueVector field_0x8;    // 0x8
    u32 field_0x30;               // 0x30
    Unk0_7100a3ba90* field_0x38;  // 0x38
    u32 field_0x40;               // 0x40
};

// An empty callback set with no owner.
static inline void ConstructEmpty(UnkSetElem_7100a3ba90* e) {
    e->vtable = reinterpret_cast<char*>(g_unk_7101a20998) + 0x10;
    e->field_0x8.data = nullptr;
    e->field_0x8.count = 0;
    e->field_0x8.capacity = 0;
    e->field_0x8.step = 10;
    e->field_0x8.grow_on_access = true;
    e->field_0x8.flags = 0xf;
    e->field_0x8.allocator = GetDefaultAllocator();
    e->field_0x30 = 0;
    e->vtable = reinterpret_cast<char*>(g_unk_7101a33fa0) + 0x10;
    e->field_0x38 = nullptr;
}

// Reference-counted pointer assignment: takes a reference on the new object, drops the old one.
static inline void AssignRef(Unk0_7100a3ba90** dst, Unk0_7100a3ba90* const* from) {
    Unk0_7100a3ba90* p = *from;
    if (*dst == p)
        return;
    if (p)
        p->field_0x8++;
    Unk0_7100a3ba90* old = *dst;
    if (old) {
        if (--old->field_0x8 == 0)
            old->vf_0x10();
    }
    *dst = p;
}

static inline void AssignSet(UnkSetElem_7100a3ba90* e, const UnkSetElem_7100a3ba90* other) {
    AssignRef(&e->field_0x38, &other->field_0x38);
    e->field_0x30 = other->field_0x30;
    fn_710023b29c(&e->field_0x8, &other->field_0x8);
}

// Appends a copy of `value`, growing the array to the next multiple of its step when it is full.
void fn_7100a3ba90(UnkCallbackSetVector* v, const UnkCallbackSetElem* value) {
    const UnkSetElem_7100a3ba90* src = reinterpret_cast<const UnkSetElem_7100a3ba90*>(value);
    u32 n = v->count;
    u32 new_capacity = v->capacity;
    if (new_capacity <= n && v->step != 0)
        new_capacity = (n / v->step + 1) * v->step;
    if ((s32)n >= (s32)new_capacity)  // hangs, as CRntVector::PushBack does
        for (;;) {
        }
    fn_7100a3b8e0(v, new_capacity);
    UnkSetElem_7100a3ba90* e = reinterpret_cast<UnkSetElem_7100a3ba90*>(v->data) + v->count;
    ConstructEmpty(e);
    AssignSet(e, src);
    e->field_0x40 = src->field_0x40;
    ++v->count;
}
