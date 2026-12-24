// CBlendSpaceResource unit: reads a value of a reflected class through the function the class's
// "sBinaryDeserialize" attribute names, which gets the file's unread bytes and their size and returns
// the number of bytes it read. Inferred names, layouts and comments are unchecked unless marked.
#include "base/UnkHashStream.h"
#include "base/animation/CBlendSpaceResource.h"
#include "base/global/CRntFile.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/global/StrIdInline.h"
#include "base/reflection.h"
#include "base/reflection/CClass.h"
#include "base/reflection/CType.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflValue.h"
#include "types.h"

using base::global::CRntFile;
using base::global::CRntVector;
using base::global::CStrId;
using base::reflection::CClass;
using base::reflection::CType;
using base::reflection::ReflectedObject;
using base::reflection::UnkReflValue;
using base::reflection::UnkTypedRef;

const CType* fn_7100010d7c();  // base::reflection::refl_GetType<void*>

namespace {

// A reflected value destroyed at the end of its scope.
struct UnkScopedValue_l010274 {
    UnkReflValue value;

    ~UnkScopedValue_l010274() { fn_71000a1c60(&value); }
};

// An argument of a reflected call: a value referring to the caller's variable.
struct UnkReflArg_l010274 {
    UnkReflValue value;

    UnkReflArg_l010274(const CType* type, const void* ptr) {
        value.kind = 2;
        value.data = nullptr;
        value.type = nullptr;
        fn_71000a18d4(&value, type, ptr, true);
    }
    UnkReflArg_l010274(UnkReflArg_l010274&& other) { fn_71000a179c(&value, &other.value); }
    ~UnkReflArg_l010274() { fn_71000a1c60(&value); }
};

struct UnkReflArgList_l010274 : CRntVector<UnkReflArg_l010274> {
    UnkReflArgList_l010274() : CRntVector<UnkReflArg_l010274>(0xf) {}
    ~UnkReflArgList_l010274() {
        if (data) {
            for (UnkReflArg_l010274& arg : *this)
                arg.~UnkReflArg_l010274();
            allocator->Free(data);
        }
    }
};

struct UnkReflArgs_l010274 {
    UnkReflArg_l010274* data;
    u64 count;
};

// A reflected function: vf_0x10 calls it on `target` with the arguments.
struct UnkReflFunction_l010274 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual UnkReflValue vf_0x10(UnkTypedRef* target, const UnkReflArgs_l010274* args, u32 flags);
};

// Whether the value holds a T or something derived from it.
template <const CType* (*Get)()>
inline bool Holds(const UnkReflValue& v) {
    return v.type && fn_710009d50c(v.type, Get());
}

}  // namespace

bool fn_7100010274(CRntFile* file, UnkTypedRef* value) {
    if (file->position >= file->size)
        return false;
    const CClass* cls = nullptr;
    if (const CType* type = value->type) {
        if (fn_710009d50c(reinterpret_cast<const ReflectedObject*>(type)->refl_GetDynamicClass(), fn_7100096100()))
            cls = static_cast<const CClass*>(type);
    }
    UnkScopedValue_l010274 attr{CType_GetAttributeValue(
        reinterpret_cast<UnkVersionEntry*>(const_cast<CType*>(value->type)),
        base::reflection::attr::sBinaryDeserialize())};
    if (cls && attr.value.type) {
        CStrId name;
        if (Holds<base::reflection::ValueType<CStrId>>(attr.value)) {
            name = *base::reflection::refl_ArgValue<CStrId>(&attr.value);
            auto* func = static_cast<UnkReflFunction_l010274*>(
                fn_71000978e4(reinterpret_cast<char*>(const_cast<CClass*>(cls)), &name));
            if (func) {
                // The function gets the file's unread bytes; the file then moves past what it read.
                u64 size = fn_710007c1a4(file) - file->position;
                u8* data = file->data + file->position;
                UnkReflArgList_l010274 args;
                args.EmplaceBack(UnkReflArg_l010274(fn_7100010d7c(), &data));
                args.EmplaceBack(UnkReflArg_l010274(fn_7100010e58(), &size));
                UnkReflArgs_l010274 span = {args.data, args.count};
                UnkScopedValue_l010274 result{func->vf_0x10(value, &span, 0)};
                if (result.value.type) {
                    u64 read;  // unset in the original when the result is not an 8-byte integer
                    if (Holds<fn_7100010e58>(result.value))
                        read = *base::reflection::refl_ArgValue<u64>(&result.value);
                    if (read != 0) {
                        CRntFile_Seek(file, read, 1);
                        return true;
                    }
                }
            }
        }
    }
    return false;
}
