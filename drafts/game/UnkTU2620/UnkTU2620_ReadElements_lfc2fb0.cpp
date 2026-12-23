// Unit 2620 (tools/tu_map.py): the reflected-object reader's collection step: reads the number of entries, then each
// element (an 8-byte or larger value, a number, or an object of a registered type) and adds it to the collection.
// Names and layouts are placeholders.
#include "base/animation/CBlendSpaceResource.h"
#include "base/global/CStrId.h"
#include "base/reflection.h"
#include "base/reflection/CClass.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflObjectRead.h"
#include "base/reflection/UnkReflValue.h"
#include "game/UnkTU2620.h"
#include "game/UnkTU80.h"
#include "game/UnkTU83.h"
#include "types.h"

using base::global::CStrId;
using base::reflection::CType;
using base::reflection::ReflectedObject;
using base::reflection::TypedValueRef;
using base::reflection::UnkReflValue;

// A typed pointer to a value the reader fills (a CName id here).
struct UnkReadArg_b0249 {
    const base::reflection::CType* type;
    u64* value;
};
bool fn_7100fc29e8(void* reader, u32 flags, UnkReadArg_b0249* arg, const base::global::CStrId* name);
void fn_7100fc3320(const UnkParseContext* ctx, const CType* type);

// The collection being read.
struct UnkCollectionField_lfc2fb0 {
    u8 pad_0x0[0xe0];
    s32 element_kind;  // 0xe0: 2 when elements are read as whole values
    u8 pad_0xe4[0x4];
    const CType* element_type;  // 0xe8
    ReflectedObject* object;    // 0xf0
};
static_assert(__builtin_offsetof(UnkCollectionField_lfc2fb0, object) == 0xf0, "UnkCollectionField_lfc2fb0 layout");

struct UnkScriptReader_lfc2fb0 {
    u8 pad_0x0[0xc];
    u32 field_0xc;
};

// The target's side of the step (unit 94).
s32 fn_71000f17c8(UnkReadTarget* target, UnkCollectionField_lfc2fb0* field, u32 count);
s32 fn_71000f1c94(UnkReadTarget* target, UnkCollectionField_lfc2fb0* field, const TypedValueRef* value,
                  const CType* type, u32 flags);
s32 fn_71000f1c7c(UnkReadTarget* target, UnkCollectionField_lfc2fb0* field);
s32 fn_71000f21bc(UnkReadTarget* target);

// A reflected value that owns what it holds.
struct UnkOwnedValue_lfc2fb0 : UnkReflValue {
    UnkOwnedValue_lfc2fb0() {
        data = nullptr;
        type = nullptr;
        kind = 2;
        by_reference = 1;
    }
    UnkOwnedValue_lfc2fb0(UnkOwnedValue_lfc2fb0&& other) { fn_71000a179c(this, &other); }
    UnkOwnedValue_lfc2fb0& operator=(const UnkOwnedValue_lfc2fb0& other) {
        Assign(other);
        return *this;
    }
    ~UnkOwnedValue_lfc2fb0() { fn_71000a1c60(this); }

    void Assign(const UnkReflValue& other) {
        fn_71000a1ba4(reinterpret_cast<UnkAssignedRecord_a1ba4*>(this),
                      reinterpret_cast<const UnkAssignedRecord_a1ba4*>(&other));
    }
    // Where the value's data is: inline when it fits in 8 bytes, else through data.
    void* Address() {
        if (!type)
            return nullptr;
        if (by_reference == 1 || type->m_size > 8)
            return data;
        return this;
    }
    // Stores `obj` of type `t`: in place when the value already holds a compatible type, else rebuilt.
    void Set(const CType* t, const void* obj) {
        const CType* current = type;
        if (current && by_reference == 0 &&
            (current == t ? t->m_copyAssign != nullptr : fn_710009d52c(t, current))) {
            fn_71000a1cc8(this, t, obj);
        } else {
            fn_71000a1c60(this);
            fn_71000a18d4(this, t, obj, false);
        }
    }
};

// Has the script fill `value`, which already holds a value of the wanted type.
static inline bool ReadInto(void* reader, UnkOwnedValue_lfc2fb0& value) {
    UnkReadArg_b0249 arg;
    arg.type = value.type;
    arg.value = static_cast<u64*>(value.Address());
    return fn_7100fc29e8(reader, 0, &arg, &CStrId::Empty());
}

// Reads a whole value of `type` from the script; empty when that fails.
static inline UnkOwnedValue_lfc2fb0 ReadWhole(void* reader, const CType* type) {
    UnkOwnedValue_lfc2fb0 value;
    fn_71000a2014(&value, type);
    if (ReadInto(reader, value))
        return value;
    return UnkOwnedValue_lfc2fb0();
}

// Reads the element at `index` into `element`.
static inline void FillElement(UnkParseContext* self, UnkCollectionField_lfc2fb0* field,
                               const u32& index, UnkOwnedValue_lfc2fb0& element) {
    if (field->element_kind == 2) {
        element = ReadWhole(self->reader, field->element_type);
    } else if (field->element_type == base::reflection::ValueType<u32>()) {
        element.Set(base::reflection::ValueType<u32>(), &index);
    } else {
        TypedValueRef number{base::reflection::ValueType<u32>(), &index};
        UnkReflValue converted = fn_71000a1774(&number, field->element_type);
        element.Assign(converted);
        fn_71000a1c60(&converted);
    }

}

s32 fn_7100fc2fb0(UnkParseContext* self, UnkCollectionField_lfc2fb0* field) {
    u32 count = 0;
    void* reader = self->reader;
    UnkReadArg_b0249 arg;
    arg.type = base::reflection::ValueType<u32>();
    arg.value = reinterpret_cast<u64*>(&count);
    fn_7100fc29e8(reader, 2, &arg, &CStrId::Empty());
    if (!fn_71000f17c8(self->target, field, count))
        return 0;

    const bool is_pointer =
        fn_710009d50c(reinterpret_cast<const CType*>(field->object->refl_GetDynamicClass()),
                      reinterpret_cast<const CType*>(fn_710009bedc()));
    for (u32 i = 0; i < count; ++i) {
        UnkOwnedValue_lfc2fb0 element;
        FillElement(self, field, i, element);

        const CType* type;
        if (is_pointer) {
            u64 name = (u64)-1;
            void* reader = self->reader;
            UnkReadArg_b0249 arg;
            arg.type = base::reflection::ValueType<base::global::CName>();
            arg.value = &name;
            fn_7100fc29e8(reader, 1, &arg, &CStrId::Empty());
            type = name != (u64)-1
                       ? reinterpret_cast<const CType*>(fn_71000a5118(g_unk_7101d4c8d0, &name))
                       : nullptr;
        } else {
            type = fn_710009c640(field->object);
        }

        const u32 flags = reinterpret_cast<UnkScriptReader_lfc2fb0*>(self->reader)->field_0xc;
        TypedValueRef value{element.type, element.Address()};
        s32 status = fn_71000f1c94(self->target, field, &value, type, flags);
        if (status == 2) {
            fn_7100fc3320(self, type);
            continue;
        }
        if (status == 1) {
            status = fn_7100fc2700(self, type, field->object);
            if (status == 1)
                status = fn_71000f21bc(self->target);
        }
        if (status == 0)
            return 0;
    }
    return fn_71000f1c7c(self->target, field);
}
