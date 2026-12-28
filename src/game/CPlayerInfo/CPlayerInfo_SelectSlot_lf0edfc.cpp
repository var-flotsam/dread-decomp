// CPlayerInfo unit: a reflected function that reads a name from the argument's stream, makes the slot
// with that name the Input tunable's current one and returns the int 1 as a reflected value.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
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

// The head of a slot; the slots are 0x38 bytes apart.
struct __attribute__((packed)) UnkSlot_lf0edfc {
    enum { kStride = 0x38 };

    u32 field_0x0;
    u32 field_0x4;
    UnkSlotNameData_lf0edfc* name;  // 0x8

    s64 NameKey() const {
        ++name->reads;
        return name->text.key;
    }
    UnkSlot_lf0edfc* Ahead(u64 count) {
        return reinterpret_cast<UnkSlot_lf0edfc*>(reinterpret_cast<u8*>(this) + count * kStride);
    }
};
static_assert(sizeof(UnkSlot_lf0edfc) == 0x10, "placeholder layout");

struct __attribute__((packed)) UnkSlotOwner_lf0edfc {
    u8 pad_0x0[0x10];
    u32 count;  // 0x10
    UnkSlot_lf0edfc first;  // 0x14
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
    r.alloc_flags = 2;
    fn_71000a18d4(&r, type, &one, false);
    return r;
}

UnkReflValue fn_7100f0edfc(UnkInfoOwner_lf0edfc* obj, UnkReflValue** source) {
    UnkSlotOwner_lf0edfc* owner = obj->target;
    void* stream = PickArg_lf0edfc(*source);
    {
        char text[0x100];
        CRntFile_ReadFormat(stream, "s", text);
        CRntString name(text);
        const s64 key = name.key;
        UnkSlot_lf0edfc* first = &owner->first;
        UnkSlot_lf0edfc* it = first;
        for (u32 i = 0; it != first->Ahead(owner->count); it = it->Ahead(1), ++i) {
            if (it->NameKey() == key) {
                reinterpret_cast<UnkInputTunableView_lf0edfc*>(&g_tunable_input_component)->slot = i;
                break;
            }
        }
    }
    s32 one;
    return ReturnOne_lf0edfc(one);
}
