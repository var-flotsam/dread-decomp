#pragma once

// Reading a reflected collection's elements: the element count, then for each element its key (a map's own, else its
// index), the id of the pointed-to object's type when the elements are pointers, and its value. Each unit that reads
// objects has its own copy over its own value reader, described by a `Format`:
//   Read(reader, kind, ref)              reads the next value into `ref`; false when there is none
//   Version(reader)                      the version of what is read
//   ReadValue(self, type, dynamic_type)  0 on failure, 1 when read
//   SkipValue(self, type)
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include "base/reflection.h"
#include "base/reflection/UnkReadFrame.h"
#include "base/reflection/UnkReadObjectFields.h"
#include "base/reflection/UnkReadTypedValue.h"
#include "base/serialization/CTypedRefWriter/SBaseContext.h"
#include "types.h"

namespace base::reflection {

inline void AssignValue(UnkReflValue* self, const UnkReflValue* other) {
    fn_71000a1ba4(reinterpret_cast<UnkAssignedRecord_a1ba4*>(self),
                  reinterpret_cast<const UnkAssignedRecord_a1ba4*>(other));
}

template <class Format>
inline bool ReadIntoValue(void* reader, UnkReflValue* value) {
    UnkTypedRef ref = {value->type, ValuePointer(value)};
    return Format::Read(reader, 0, &ref);
}

// Reads a map's key of `type`; an empty value when the reader has none.
template <class Format>
inline void ReadKey(UnkReflValue* result, void* reader, const CType* type) {
    UnkScopedReflValue value;
    fn_71000a2014(&value, type);
    if (ReadIntoValue<Format>(reader, &value))
        fn_71000a179c(result, &value);
    else
        *result = refl_EmptyValue();
}

// Stores the index as the key: in place when the key already holds a compatible type.
inline void SetIndexKey(UnkReflValue* key, const u32* index) {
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
inline void ConvertIndexKey(UnkReflValue* key, const u32* index, const UnkReadFrame_0108f0* frame) {
    TypedValueRef ref = {ValueType<u32>(), index};
    UnkReflValue converted = fn_71000a1774(&ref, frame->key_type);
    AssignValue(key, &converted);
    fn_71000a1c60(&converted);
}

inline s32 AddElement(UnkReadTarget* target, UnkReadFrame_0108f0* frame, UnkReflValue* key, const CType* type,
                      u32 version) {
    TypedValueRef ref = {key->type, ValuePointer(key)};
    return fn_71000f1c94(target, frame, &ref, type, version);
}

inline s32 EndElement(UnkReadTarget* target) {
    return reinterpret_cast<s32 (*)(UnkReadTarget*)>(&fn_71000f21bc)(target);
}

inline s32 EndCollection(UnkReadTarget* target, UnkReadFrame_0108f0* frame) {
    return reinterpret_cast<s32 (*)(UnkReadTarget*, UnkReadFrame_0108f0*)>(&fn_71000f1c7c)(target, frame);
}

template <class Format>
static inline s32 ReadCollection(UnkObjectParseContext* self, UnkReadFrame_0108f0* frame) {
    u32 count = 0;
    ReadNext<Format, u32>(self->reader, 2, &count);
    s32 result = fn_71000f17c8(self->target, frame, count);
    if (result == 0)
        return result;
    const bool is_pointer = IsPointerType(reinterpret_cast<const CType*>(frame->element_type));
    for (u32 i = 0; i < count; ++i) {
        s32 failed = 0;
        {
            UnkScopedReflValue key;
            if (frame->kind == 2) {
                UnkReflValue read;
                ReadKey<Format>(&read, self->reader, frame->key_type);
                AssignValue(&key, &read);
                fn_71000a1c60(&read);
            } else if (frame->key_type == ValueType<u32>()) {
                SetIndexKey(&key, &i);
            } else {
                ConvertIndexKey(&key, &i, frame);
            }
            // A pointer's element is preceded by the id of the type it points to.
            const CType* type;
            if (is_pointer) {
                u64 id = (u64)-1;
                ReadNext<Format, base::global::CName>(self->reader, 1, &id);
                type = id == (u64)-1 ? nullptr
                                     : reinterpret_cast<const CType*>(fn_71000a5118(g_unk_7101d4c8d0, &id));
            } else {
                type = fn_710009c640(frame->element_type);
            }
            s32 status = AddElement(self->target, frame, &key, type, Format::Version(self->reader));
            if (status != 2) {
                if (status == 1) {
                    status = Format::ReadValue(self, reinterpret_cast<const CType*>(frame->element_type), type);
                    if (status == 1)
                        status = EndElement(self->target);
                }
                failed = status == 0;
            } else {
                Format::SkipValue(self, type);
            }
        }
        if (failed)
            return 0;
    }
    return EndCollection(self->target, frame);
}

}  // namespace base::reflection
