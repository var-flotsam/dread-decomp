// CBlendSpaceResource unit: reads a collection from the file: its size, then each element (a map's by
// its key, else by index), parsed as its own type and added. Names and layouts are placeholders.
#include "base/UnkCloneHelpers.h"
#include "base/UnkFileReader.h"
#include "base/animation/CBlendSpaceResource.h"
#include "base/global/CName.h"
#include "base/global/CRntFile.h"
#include "base/global/CStrId.h"
#include "base/reflection.h"
#include "base/reflection/CClass.h"
#include "base/reflection/CType.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflObjectRead.h"
#include "base/reflection/UnkReflValue.h"
#include "game/UnkTU80.h"
#include "game/UnkTU83.h"
#include "types.h"

using base::global::CName;
using base::global::CRntFile;
using base::reflection::CType;
using base::reflection::TypedValueRef;
using base::reflection::UnkReflValue;
using base::reflection::UnkTypedRef;
using base::reflection::ValueType;

// The collection being read.
struct UnkReadFrame_0108f0 {
    u8 pad_0x0[0xe0];
    u32 kind;                                         // 0xe0: 2 for a map
    const CType* key_type;                            // 0xe8
    base::reflection::ReflectedObject* element_type;  // 0xf0
};

bool fn_710000fbb0(CRntFile* file, u32 kind, UnkTypedRef* value, const base::global::CStrId* name);
void fn_7100010c60(const UnkParseContext* ctx, const CType* type);
s32 fn_71000f17c8(UnkReadTarget* target, UnkReadFrame_0108f0* frame, u32 count);
s32 fn_71000f1c94(UnkReadTarget* target, UnkReadFrame_0108f0* frame, const TypedValueRef* key, const CType* type,
                  u32 version);
u32 fn_71000f1c7c(char* target);
struct UnkTypedRefWriter_l0f21bc;
bool fn_71000f21bc(UnkTypedRefWriter_l0f21bc* self);

// A reflected value that releases what it holds.
struct UnkOwnedValue_0108f0 : UnkReflValue {
    UnkOwnedValue_0108f0() {
        data = nullptr;
        type = nullptr;
        kind = 2;
        by_reference = 1;
    }
    ~UnkOwnedValue_0108f0() { fn_71000a1c60(this); }
};

static inline void AssignValue(UnkReflValue* self, const UnkReflValue* other) {
    fn_71000a1ba4(reinterpret_cast<UnkAssignedRecord_a1ba4*>(self),
                  reinterpret_cast<const UnkAssignedRecord_a1ba4*>(other));
}

static inline void* ValuePointer(UnkReflValue* value) {
    if (!value->type)
        return nullptr;
    return const_cast<void*>(base::reflection::refl_ArgValue<void>(value));
}

// Reads the file's next value into the `type` object at `ptr`.
static inline bool ReadTyped(CRntFile* file, u32 kind, const CType* type, void* ptr) {
    UnkTypedRef ref = {type, ptr};
    return fn_710000fbb0(file, kind, &ref, &base::global::CStrId::Empty());
}

static inline bool ReadInto(CRntFile* file, UnkReflValue* value) {
    UnkTypedRef ref = {value->type, ValuePointer(value)};
    return fn_710000fbb0(file, 0, &ref, &base::global::CStrId::Empty());
}

// Reads a map's key of `type`; an empty value when the file has none.
static inline void ReadKey(UnkReflValue* result, CRntFile* file, const CType* type) {
    UnkOwnedValue_0108f0 value;
    fn_71000a2014(&value, type);
    if (ReadInto(file, &value))
        fn_71000a179c(result, &value);
    else
        *result = base::reflection::refl_EmptyValue();
}

// Stores the index as the key: in place when the key already holds a compatible type.
static inline void SetIndexKey(UnkReflValue* key, const u32* index) {
    const CType* type = ValueType<u32>();
    const CType* current = key->type;
    if (current && key->by_reference == 0 &&
        (current == type ? type->m_copyAssign != nullptr : fn_710009d52c(type, current))) {
        fn_71000a1cc8(key, type, index);
    } else {
        fn_71000a1c60(key);
        fn_71000a18d4(key, type, index, false);
    }
}

// Stores the index as the key, converted to the collection's key type.
static inline void ConvertIndexKey(UnkReflValue* key, const u32* index, const UnkReadFrame_0108f0* frame) {
    TypedValueRef ref = {ValueType<u32>(), index};
    UnkReflValue converted = fn_71000a1774(&ref, frame->key_type);
    AssignValue(key, &converted);
    fn_71000a1c60(&converted);
}

static inline s32 AddElement(UnkReadTarget* target, UnkReadFrame_0108f0* frame, UnkReflValue* key,
                             const CType* type, u32 version) {
    TypedValueRef ref = {key->type, ValuePointer(key)};
    return fn_71000f1c94(target, frame, &ref, type, version);
}

s32 fn_71000108f0(UnkParseContext* self, UnkReadFrame_0108f0* frame) {
    u32 count = 0;
    ReadTyped(reinterpret_cast<CRntFile*>(self->reader), 2, ValueType<u32>(), &count);
    s32 result = fn_71000f17c8(self->target, frame, count);
    if (result == 0)
        return result;
    const bool isPointer = fn_710009d50c(reinterpret_cast<const CType*>(frame->element_type->refl_GetDynamicClass()),
                                         reinterpret_cast<const CType*>(fn_710009bedc()));
    for (u32 i = 0; i < count; ++i) {
        s32 failed = 0;
        {
            UnkOwnedValue_0108f0 key;
            if (frame->kind == 2) {
                UnkReflValue read;
                ReadKey(&read, reinterpret_cast<CRntFile*>(self->reader), frame->key_type);
                AssignValue(&key, &read);
                fn_71000a1c60(&read);
            } else if (frame->key_type == ValueType<u32>()) {
                SetIndexKey(&key, &i);
            } else {
                ConvertIndexKey(&key, &i, frame);
            }
            // A pointer's element is preceded by the id of the type it points to.
            const CType* type;
            if (isPointer) {
                u64 id = (u64)-1;
                ReadTyped(reinterpret_cast<CRntFile*>(self->reader), 1, ValueType<CName>(), &id);
                type = id == (u64)-1 ? nullptr
                                     : reinterpret_cast<const CType*>(fn_71000a5118(g_unk_7101d4c8d0, &id));
            } else {
                type = fn_710009c640(frame->element_type);
            }
            s32 status = AddElement(self->target, frame, &key, type, self->reader->field_0x3c);
            if (status != 2) {
                if (status == 1) {
                    status = fn_710000f850(self, reinterpret_cast<const CType*>(frame->element_type),
                                           const_cast<CType*>(type));
                    if (status == 1)
                        status = reinterpret_cast<s32 (*)(UnkReadTarget*)>(&fn_71000f21bc)(self->target);
                }
                failed = status == 0;
            } else {
                fn_7100010c60(self, type);
            }
        }
        if (failed)
            return 0;
    }
    return reinterpret_cast<s32 (*)(UnkReadTarget*, UnkReadFrame_0108f0*)>(&fn_71000f1c7c)(self->target, frame);
}
