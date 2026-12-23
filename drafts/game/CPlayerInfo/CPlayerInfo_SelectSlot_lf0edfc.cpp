// CPlayerInfo unit: a reflected function that reads a name from the argument's stream, makes the slot
// with that name the Input tunable's current one and returns the int 1 as a reflected value.
// Names and layouts are placeholders.
#include "base/global/CRntString.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflValue.h"
#include "game/UnkTU56.h"
#include "game/UnkTUProperty.h"
#include "types.h"

using base::global::CRntString;
using base::reflection::UnkReflValue;

extern UnkTunable g_tunable_input_component;

struct UnkSlotNameData_lf0edfc {
    u8 pad_0x0[0x10];
    CRntString text;  // 0x10
    u8 pad_0x40[0x4];
    s32 reads;  // 0x44
};

struct __attribute__((packed)) UnkSlot_lf0edfc {
    u8 pad_0x0[8];
    UnkSlotNameData_lf0edfc* name;  // 0x8
    u8 pad_0x10[0x28];

    s64 NameKey() const {
        ++name->reads;
        return name->text.key;
    }
};
static_assert(sizeof(UnkSlot_lf0edfc) == 0x38, "placeholder layout");

struct __attribute__((packed)) UnkSlotOwner_lf0edfc {
    u8 pad_0x0[0x10];
    u32 count;  // 0x10
    UnkSlot_lf0edfc slots[1];  // 0x14

    UnkSlot_lf0edfc* End() {
        return reinterpret_cast<UnkSlot_lf0edfc*>(reinterpret_cast<u8*>(slots) + count * sizeof(UnkSlot_lf0edfc));
    }
};

struct UnkInfoOwner_lf0edfc {
    u8 pad_0x0[8];
    UnkSlotOwner_lf0edfc* target;
};

struct UnkInputTunableView_lf0edfc {
    u8 pad_0x0[0x40];
    s32 slot;
};

static inline void* PickArg_lf0edfc(UnkReflValue* src) {
    if (!src->type)
        return nullptr;
    if (src->by_reference == 1 || src->type->m_size > 8)
        return src->data;
    return src;
}


static inline UnkReflValue ReturnOne_lf0edfc(s32& one) {
    one = 1;
    const base::reflection::CType* type = base::reflection::ValueType<s32>();
    UnkReflValue r;
    r.data = nullptr;
    r.type = nullptr;
    r.kind = 2;
    fn_71000a18d4(&r, type, &one, false);
    return r;
}

UnkReflValue fn_7100f0edfc(UnkInfoOwner_lf0edfc* obj, UnkReflValue** source) {
    UnkSlotOwner_lf0edfc* owner = obj->target;
    void* stream = PickArg_lf0edfc(*source);
    char text[0x100];
    s32 one;
    CRntFile_ReadFormat(stream, "s", text);
    {
        CRntString name(text);
        UnkSlot_lf0edfc* it = owner->slots;
        for (u32 i = 0; it != owner->End(); ++it, ++i) {
            if (it->NameKey() == name.key) {
                reinterpret_cast<UnkInputTunableView_lf0edfc*>(&g_tunable_input_component)->slot = i;
                break;
            }
        }
    }
    return ReturnOne_lf0edfc(one);
}
