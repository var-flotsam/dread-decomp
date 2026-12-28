// Unit 1601 (CThermalDeviceComponent): the copy assignment of the slot that holds a callback set inline or behind a
// pointer, the callback-set array's push of a copy and its copy and move "set at index" slots, and the component's
// destructor.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/ErasedValueVector.h"
#include "base/CountedRef.h"
#include "base/global/CRntVector.h"
#include "game/CCentralUnitAIComponent.h"
#include "game/CChangeStateDoorsLogicAction.h"
#include "game/CCharClassWaterPoolComponent.h"
#include "game/CUsableComponent.h"
#include "game/UnkCallbackBase.h"
#include "game/UnkCallbackSet_7101a33fa0.h"
#include "game/UnkTU1601.h"
#include "game/UnkTU341.h"
#include "types.h"

// A value that sits inline in the slot or, with the kind 2 at +0x50, behind a pointer.
struct UnkThermalValue_b0237 {
    u8 pad_0x0[8];
    u8 list[0x28];  // 0x8, an ErasedValueVector
    u32 field_0x30;
    u8 pad_0x34[4];
    base::CountedRef handle;  // 0x38
    u32 field_0x40;
};
static_assert(__builtin_offsetof(UnkThermalValue_b0237, field_0x40) == 0x40, "UnkThermalValue_b0237 layout");

struct UnkThermalSlot_b0237 {
    u8 storage[8];
    u8 field_0x8[0x48];
    u32 kind;  // 0x50
};

static inline u32* ThermalFirst(UnkThermalSlot_b0237* slot) {
    if (slot->kind == 2)
        return *reinterpret_cast<u32**>(slot->storage);
    return reinterpret_cast<u32*>(slot->storage);
}

static inline UnkThermalValue_b0237* ThermalSecond(UnkThermalSlot_b0237* slot) {
    UnkThermalValue_b0237* inline_value = reinterpret_cast<UnkThermalValue_b0237*>(slot->field_0x8);
    if (slot->kind == 2)
        return *reinterpret_cast<UnkThermalValue_b0237**>(inline_value);
    return inline_value;
}

UnkThermalSlot_b0237* fn_7100a94ac4(UnkThermalSlot_b0237* self, UnkThermalSlot_b0237* other) {
    if (self == other)
        return self;
    u32 value = *ThermalFirst(other);
    *ThermalFirst(self) = value;
    UnkThermalValue_b0237* src = ThermalSecond(other);
    UnkThermalValue_b0237* dst = ThermalSecond(self);
    const base::CountedRef* src_handle = &src->handle;
    fn_710031d208(&dst->handle, src_handle);
    dst->field_0x30 = src->field_0x30;
    fn_710023b29c(reinterpret_cast<ErasedValueVector*>(dst->list), reinterpret_cast<ErasedValueVector*>(src->list));
    dst->field_0x40 = src->field_0x40;
    return self;
}


void fn_7100a95868(UnkCallbackSetVector_7101a33fa0* v, const UnkCallbackSetElem_7101a33fa0* value) {
    v->PushBackCopy<fn_7100a956b8>(*value);
}

struct UnkSetElem_b0237 {
    void* vtable;
    ErasedValue* list_data;  // 0x8, an ErasedValueVector written as flat members
    u32 list_count;
    u32 list_capacity;
    u32 list_step;
    bool list_grow;
    u32 list_flags;
    base::IAllocator* list_allocator;
    u32 field_0x30;
    base::CountedRef owner;  // 0x38
    u32 field_0x40;

    ErasedValueVector* List() { return reinterpret_cast<ErasedValueVector*>(&list_data); }
    const ErasedValueVector* List() const { return reinterpret_cast<const ErasedValueVector*>(&list_data); }

    void Construct() {
        vtable = reinterpret_cast<char*>(g_unk_7101a20998) + 0x10;
        list_data = nullptr;
        list_count = 0;
        list_capacity = 0;
        list_step = 10;
        list_grow = true;
        list_flags = 0xf;
        list_allocator = GetDefaultAllocator();
        field_0x30 = 0;
        vtable = reinterpret_cast<char*>(g_unk_7101a33fa0) + 0x10;
        owner.ptr = nullptr;
    }
};
static_assert(sizeof(UnkSetElem_b0237) == 0x48, "layout");


struct UnkSetVector_b0237 {
    UnkSetElem_b0237* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool growable;
    u32 flags;
    base::IAllocator* allocator;

    inline void GrowTo(u32 index) {
        if (growable && count <= index) {
            u32 n = capacity;
            if (n <= index && step != 0)
                n = (index / step + 1) * step;
            fn_7100a956b8(reinterpret_cast<UnkCallbackSetVector_7101a33fa0*>(this), n);
            fn_7100a956b8(reinterpret_cast<UnkCallbackSetVector_7101a33fa0*>(this), index + 1);
            for (u32 i = count; i < index + 1; ++i)
            {
                UnkSetElem_b0237* e = &data[i];
                __builtin_memset(e, 0, sizeof(UnkSetElem_b0237));
                e->Construct();
            }
            count = index + 1;
        }
    }
};

void fn_7100a9514c(UnkSetVector_b0237* self, const u32* index, const UnkSetElem_b0237* value) {
    u32 i = *index;
    self->GrowTo(i);
    const base::CountedRef* src = &value->owner;
    UnkSetElem_b0237* e = &self->data[i];
    fn_710031d208(&e->owner, src);
    e->field_0x30 = value->field_0x30;
    fn_710023b29c(e->List(), value->List());
    e->field_0x40 = value->field_0x40;
}

// The move slot: the given entry's list is emptied (fn_7100ad3588) and its owner released after the assignment.
void fn_7100a952b8(UnkSetVector_b0237* self, const u32* index, UnkSetElem_b0237* value) {
    u32 i = *index;
    self->GrowTo(i);
    UnkSetElem_b0237* data = self->data;
    const base::CountedRef* src = &value->owner;
    UnkSetElem_b0237* e = &data[i];
    fn_710031d208(&e->owner, src);
    ErasedValueVector* list = value->List();
    e->field_0x30 = value->field_0x30;
    fn_710023b29c(e->List(), list);
    value->field_0x30 = 0;
    fn_7100ad3588(list);
    if (base::RefCounted* p = value->owner.ptr) {
        if (--p->ref_count == 0)
            p->Delete();
        value->owner.ptr = nullptr;
    }
    data[i].field_0x40 = value->field_0x40;
}

#include "base/global/CStrId.h"

using base::global::CStrId;

struct UnkThermalComp_b0237 {
    void** vtable;
    u8 pad_0x8[0x540];
    union {
        UnkCallbackSetVector_7101a33fa0 devices;  // 0x548
        struct {
            UnkCallbackSetElem_7101a33fa0* devices_data;  // the same array written as flat members
            u32 devices_count;
            u32 devices_capacity;
            u32 devices_step;
            bool devices_grow;
            u32 devices_flags;
            base::IAllocator* devices_allocator;
        };
    };
    CStrId id_0x570;
    CStrId id_0x578;
    CStrId id_0x580;
    CStrId id_0x588;
    CStrId id_0x590;
    u32 field_0x598;
    u8 pad_0x59c[1];
    u8 field_0x59d;
};
static_assert(__builtin_offsetof(UnkThermalComp_b0237, id_0x570) == 0x570, "UnkThermalComp_b0237 layout");

void fn_7100a91f00(UnkThermalComp_b0237* self) {
    self->vtable = g_unk_7101a92ed0 + 2;
    self->id_0x590.Reset();
    self->id_0x588.Reset();
    self->id_0x580.Reset();
    self->id_0x578.Reset();
    self->id_0x570.Reset();
    if (self->devices.data) {
        fn_7100a959a0(&self->devices, 0);
        self->devices.allocator->Free(self->devices.data);
        self->devices.capacity = 0;
    }
    fn_7100a9e6bc(reinterpret_cast<char*>(self));
}
