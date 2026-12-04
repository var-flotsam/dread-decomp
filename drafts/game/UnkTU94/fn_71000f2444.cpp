// UnkTU94: stores a reflected value into the top slot of a slot stack, or pops the slot.
// Names and layouts are placeholders.
#include "base/reflection.h"
#include "base/UnkAssignedRecord_a1ba4.h"
#include "base/reflection/CType.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "game/UnkTU80.h"

using base::reflection::CType;
using base::reflection::UnkReflValue;

struct UnkSlotOwner {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40(UnkReflValue* value);
};

struct UnkSlotItem {
    u8 pad_0x0[0x18];
};

struct UnkSlot {
    u64 field_0x0;
    UnkReflValue value;
    u64 pad_0x20;
    UnkAssignedRecord_a1ba4 record;
    u64 field_0x40;
    UnkSlotItem* items;
    u32 item_count;
    u32 field_0x54;
    u32 field_0x58;
    u8 field_0x5c;
    u8 pad_0x5d[3];
    u32 field_0x60;
    u32 pad_0x64;
    u64 field_0x68;
    u32 field_0x70;
    u8 pad_0x74[0xd0 - 0x74];
    UnkSlotOwner* owner;
};
static_assert(sizeof(UnkSlot) == 0xd8, "UnkSlot");

struct UnkTypeHolder {
    u8 pad_0x0[0xe8];
    base::reflection::ReflectedObject* target;
};

struct UnkSlotStack {
    u32 pad_0x0;
    u32 count;
    UnkSlot slots[1];

    void Resize(u32 n) {
        for (u32 i = n; i < count; i++) {
            if (slots[i].owner) {
                slots[i].owner->vf_0x40(&slots[i].value);
                slots[i].owner = nullptr;
            }
        }
        for (u32 i = count; i < n; i++) {
            slots[i].field_0x0 = 0;
            slots[i].owner = nullptr;
        }
        count = n;
    }
};

UnkSlot* fn_71000f0f38(UnkSlotStack* stack, const CType* type);

static void* ValueData(UnkSlot* slot, const char* type) {
    void* data = &slot->value.data;
    if (slot->value.by_reference == 1 || *(u64*)(type + 0x18) >= 9)
        data = slot->value.data;
    return data;
}

int fn_71000f2444(UnkSlotStack* stack, const UnkTypeHolder* holder, const CType* type, bool deref) {
    UnkSlot* top = &stack->slots[stack->count - 1];
    UnkSlot* dest;
    if (type) {
        dest = fn_71000f0f38(stack, type);
        if (type == &base::reflection::TypeObject<void>::object) {
            stack->Resize(stack->count - 1);
            return 2;
        }
    } else {
        type = fn_710009c640(holder->target);
        dest = fn_71000f0f38(stack, type);
    }

    if (top->field_0x40) {
        fn_71000a1ba4((UnkAssignedRecord_a1ba4*)&dest->record, &top->record);
        dest->field_0x40 = top->field_0x40;
        if (dest != top) {
            for (u32 i = 0; i < dest->item_count; i++)
                fn_71000a1c60((UnkReflValue*)((char*)dest->items + i * 0x18));
            dest->item_count = 0;
            dest->field_0x68 = top->field_0x68;
            dest->field_0x60 = top->field_0x60;
            dest->field_0x58 = top->field_0x58;
            dest->field_0x5c = top->field_0x5c;
            dest->item_count = top->item_count;
            dest->field_0x54 = top->field_0x54;
            dest->items = top->items;
            top->items = nullptr;
            top->item_count = 0;
        }
        dest->field_0x70 = top->field_0x70;
        return 1;
    }

    const char* vtype = top->value.type;
    if (vtype) {
        char* data = (char*)ValueData(top, vtype);
        char* cur_type = (char*)vtype;
        char* cur_data = data;
        while (cur_type) {
            char* refined = fn_710009dcd8(cur_type, cur_data);
            if (refined != cur_type || !cur_data)
                break;
            cur_data = nullptr;
            break;
        }
        if (cur_type && cur_data) {
            fn_71000a1c60(&dest->value);
            fn_71000a18d4(&dest->value, (const CType*)cur_type, cur_data, 1);
            return 1;
        }
    }

    stack->Resize(stack->count - 1);
    return 0;
}
