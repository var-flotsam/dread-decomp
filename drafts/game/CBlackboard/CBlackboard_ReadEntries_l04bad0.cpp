// CBlackboard unit: reads the elements of a reflected container from the blackboard's reader, one key
// and one object per element, each object read as its own type or as the type the reader names.
// Names and layouts are placeholders.
#include "base/UnkAssignedRecord_a1ba4.h"
#include "base/animation/CBlendSpaceResource.h"
#include "base/global/CStrId.h"
#include "base/reflection.h"
#include "base/reflection/CClass.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflValue.h"
#include "game/UnkTU80.h"
#include "game/UnkTU83.h"
#include "game/UnkTU92.h"
#include "types.h"

using base::reflection::CType;
using base::reflection::ReflectedObject;
using base::reflection::TypedValueRef;
using base::reflection::UnkReflValue;

// A typed pointer to a value the reader fills.
struct UnkReadArg_b0026 {
    const base::reflection::CType* type;
    u64* value;
};

struct UnkBlackboardReader_b0026;
s32 fn_710104b640(UnkBlackboardReader_b0026* self, base::reflection::ReflectedObject* obj, const base::reflection::CType* type);

// The serialization reader (only the field read here is named).
struct UnkSerialReader_bad0 {
    u8 pad_0x0[0x10];
    u32 version;  // 0x10
};

struct UnkContainerStore_bad0;

// The container being read: how its keys are given and the object its elements are read into.
struct UnkContainerEntry_bad0 {
    u8 pad_0x0[0xe0];
    u32 key_kind;              // 0xe0: 2 when the keys are read, else the index is the key
    const CType* key_type;     // 0xe8
    ReflectedObject* element;  // 0xf0
};

struct UnkBlackboardLoader_bad0 {
    u8 pad_0x0[0x30];
    UnkSerialReader_bad0* reader;   // 0x30
    UnkContainerStore_bad0* store;  // 0x38
};

s32 fn_71000edb14(UnkContainerStore_bad0* self, UnkContainerEntry_bad0* entry, u32 count);
s32 fn_71000edb4c(UnkContainerStore_bad0* self, UnkContainerEntry_bad0* entry, const TypedValueRef* key,
                  const CType* type, u32 version);
s32 fn_71000edcec(UnkContainerStore_bad0* self);
s32 fn_71000edb44(UnkContainerStore_bad0* self, UnkContainerEntry_bad0* entry);
void fn_71000ee4d0(UnkSerialReader_bad0* self, const CType* type);

// A reflected value this function owns: empty until set, destroyed at the end of its scope.
struct UnkOwnedValue_bad0 : UnkReflValue {
    UnkOwnedValue_bad0() {
        data = nullptr;
        type = nullptr;
        kind = 2;
        by_reference = 1;
    }
    UnkOwnedValue_bad0(const UnkOwnedValue_bad0& other) { fn_71000a179c(this, &other); }
    ~UnkOwnedValue_bad0() { fn_71000a1c60(this); }
    UnkOwnedValue_bad0& operator=(const UnkReflValue& other) {
        fn_71000a1ba4(reinterpret_cast<UnkAssignedRecord_a1ba4*>(this),
                      reinterpret_cast<const UnkAssignedRecord_a1ba4*>(&other));
        return *this;
    }

    // Where the value's data is: inline when it fits in 8 bytes, else through `data`.
    void* Address() {
        if (!type)
            return nullptr;
        if (by_reference == 1 || type->m_size > 8)
            return data;
        return this;
    }

    // Makes the value the given one of `t`, in place when it already holds a compatible type.
    void Set(const CType* t, const void* value) {
        if (type && by_reference == 0 && (type == t ? t->m_copyAssign != nullptr : fn_710009d52c(t, type))) {
            fn_71000a1cc8(this, t, value);
        } else {
            fn_71000a1c60(this);
            fn_71000a18d4(this, t, value, false);
        }
    }
};

// Has the reader fill the value of `type` at `value`.
static inline bool Read(UnkSerialReader_bad0* reader, u32 flags, const CType* type, void* value) {
    UnkReadArg_b0026 arg;
    arg.type = type;
    arg.value = static_cast<u64*>(value);
    return fn_71000ee9fc(reader, flags, &arg, &base::global::CStrId::Empty());
}

// A value of `type` read from the reader, or an empty one when the read fails.
static inline UnkOwnedValue_bad0 ReadValue(UnkSerialReader_bad0* reader, const CType* type) {
    UnkOwnedValue_bad0 value;
    fn_71000a2014(&value, type);
    if (Read(reader, 0, value.type, value.Address()))
        return value;
    return UnkOwnedValue_bad0();
}

s32 fn_710104bad0(UnkBlackboardLoader_bad0* self, UnkContainerEntry_bad0* entry) {
    u32 count = 0;
    Read(self->reader, 2, base::reflection::ValueType<u32>(), &count);
    s32 ok = fn_71000edb14(self->store, entry, count);
    if (!ok)
        return ok;

    bool is_pointer = fn_710009d50c(reinterpret_cast<const CType*>(entry->element->refl_GetDynamicClass()),
                                    reinterpret_cast<const CType*>(fn_710009bedc()));
    for (u32 i = 0; i < count; i++) {
        UnkOwnedValue_bad0 key;
        if (entry->key_kind == 2) {
            key = ReadValue(self->reader, entry->key_type);
        } else if (entry->key_type != base::reflection::ValueType<u32>()) {
            TypedValueRef index = {base::reflection::ValueType<u32>(), &i};
            UnkReflValue converted = fn_71000a1774(&index, entry->key_type);
            key = converted;
            fn_71000a1c60(&converted);
        } else {
            key.Set(base::reflection::ValueType<u32>(), &i);
        }

        const CType* type;
        if (is_pointer) {
            u64 id = (u64)-1;
            Read(self->reader, 1, base::reflection::ValueType<base::global::CName>(), &id);
            if (id != (u64)-1)
                type = reinterpret_cast<const CType*>(fn_71000a5118(g_unk_7101d4c8d0, &id));
            else
                type = nullptr;
        } else {
            type = fn_710009c640(entry->element);
        }

        TypedValueRef key_ref = {key.type, key.Address()};
        s32 result = fn_71000edb4c(self->store, entry, &key_ref, type, self->reader->version);
        if (result == 2) {
            // The element is skipped.
            fn_71000ee4d0(self->reader, type);
        } else {
            if (result == 1 &&
                fn_710104b640(reinterpret_cast<UnkBlackboardReader_b0026*>(self), entry->element, type) == 1)
                result = fn_71000edcec(self->store);
            if (result == 0)
                return 0;
        }
    }
    return fn_71000edb44(self->store, entry);
}
