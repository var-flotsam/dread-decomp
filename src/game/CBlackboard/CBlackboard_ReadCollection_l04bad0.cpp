// CBlackboard's unit: reads a keyed collection from the reader, with the blackboard's own steps on the target: the
// element count, then for each element its key (a map's own, else its index) and its object.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/animation/CBlendSpaceResource.h"
#include "base/global/CStrId.h"
#include "base/reflection.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReadFrame.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflObjectRead.h"
#include "game/UnkTU80.h"
#include "game/UnkTU83.h"
#include "game/UnkTU92.h"
#include "types.h"

using base::reflection::CType;
using base::reflection::TypedValueRef;
using base::reflection::UnkReflValue;
using base::reflection::UnkTypedRef;
using base::reflection::ValueType;

struct UnkReadArg_b0026;

struct UnkBlackboardReader_b0026;

struct UnkStream_l04bad0 {
    u8 pad_0x0[0x10];
    u32 field_0x10;
};

struct UnkCollectionReader_l04bad0 {
    u8 pad_0x0[0x30];
    UnkStream_l04bad0* reader;  // 0x30
    UnkReadTarget* target;      // 0x38
};

struct UnkWriter_b0202;
struct UnkWriteNode_l0edb4c;
u32 fn_71000edb14(char* p0, char* p1, u32 p2);
u32 fn_71000edb44();
s32 fn_71000edb4c(UnkWriter_b0202* self, UnkWriteNode_l0edb4c* node, const void* ref, const CType* type);
u32 fn_71000edcec();
char* fn_71000ee4d0(char* p0);
s32 fn_710104b640(UnkBlackboardReader_b0026* self, base::reflection::ReflectedObject* obj,
                  const base::reflection::CType* type);

// A reflected value that releases what it holds.
struct UnkScopedKey_l04bad0 : UnkReflValue {
    UnkScopedKey_l04bad0() {
        data = nullptr;
        type = nullptr;
        alloc_flags = 2;
        by_reference = 1;
    }
    ~UnkScopedKey_l04bad0() { fn_71000a1c60(this); }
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

// Reads the reader's next value into the `type` object at `ptr`.
static inline bool ReadTyped(void* reader, u32 kind, const CType* type, void* ptr) {
    UnkTypedRef ref = {type, ptr};
    return fn_71000ee9fc(reader, kind, reinterpret_cast<UnkReadArg_b0026*>(&ref), &base::global::CStrId::Empty());
}

static inline bool ReadInto(void* reader, UnkReflValue* value) {
    UnkTypedRef ref = {value->type, ValuePointer(value)};
    return fn_71000ee9fc(reader, 0, reinterpret_cast<UnkReadArg_b0026*>(&ref), &base::global::CStrId::Empty());
}

// Reads a map's key of `type`; an empty value when the reader has none.
static inline void ReadKey(UnkReflValue* result, void* reader, const CType* type) {
    UnkScopedKey_l04bad0 value;
    fn_71000a2014(&value, type);
    if (ReadInto(reader, &value))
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
    using AddFn = s32 (*)(UnkReadTarget*, UnkReadFrame_0108f0*, const TypedValueRef*, const CType*, u32);
    return reinterpret_cast<AddFn>(&fn_71000edb4c)(target, frame, &ref, type, version);
}

s32 fn_710104bad0(UnkCollectionReader_l04bad0* self, UnkReadFrame_0108f0* frame) {
    u32 count = 0;
    ReadTyped(self->reader, 2, ValueType<u32>(), &count);
    s32 result = reinterpret_cast<s32 (*)(UnkReadTarget*, UnkReadFrame_0108f0*, u32)>(&fn_71000edb14)(self->target, frame, count);
    if (result == 0)
        return result;
    const bool isPointer = fn_710009d50c(reinterpret_cast<const CType*>(frame->element_type->refl_GetDynamicClass()),
                                         reinterpret_cast<const CType*>(fn_710009bedc()));
    for (u32 i = 0; i < count; ++i) {
        s32 failed = 0;
        {
            UnkScopedKey_l04bad0 key;
            if (frame->kind == 2) {
                UnkReflValue read;
                ReadKey(&read, self->reader, frame->key_type);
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
                ReadTyped(self->reader, 1, ValueType<base::global::CName>(), &id);
                type = id == (u64)-1 ? nullptr
                                     : reinterpret_cast<const CType*>(fn_71000a5118(g_unk_7101d4c8d0, &id));
            } else {
                type = fn_710009c640(frame->element_type);
            }
            s32 status = AddElement(self->target, frame, &key, type,
                                    self->reader->field_0x10);
            if (status != 2) {
                if (status == 1) {
                    status = fn_710104b640(reinterpret_cast<UnkBlackboardReader_b0026*>(self), frame->element_type, type);
                    if (status == 1)
                        status = reinterpret_cast<s32 (*)(UnkReadTarget*)>(&fn_71000edcec)(self->target);
                }
                failed = status == 0;
            } else {
                reinterpret_cast<void (*)(void*, const CType*)>(&fn_71000ee4d0)(self->reader, type);
            }
        }
        if (failed)
            return 0;
    }
    return reinterpret_cast<s32 (*)(UnkReadTarget*, UnkReadFrame_0108f0*)>(&fn_71000edb44)(self->target, frame);
}
