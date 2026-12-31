// From unit 94 of tools/tu_map.py (0x71000efdb0-0x71000f3410, no class hint): binding the arguments
// of a reflected call. A callee's parameters are listed by name and type (fn_710009b050, the same
// list an enum's values give); the first may be the index or key ("uIdx" or "sKey", by the caller's
// mode) and the next the object's type ("oType"). Holds fn_71000f01d0.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflParam.h"
#include "base/reflection/UnkReflValue.h"
#include "types.h"

using base::global::CStrId;
using base::reflection::UnkReflValue;

// Appends a bound argument to the call.
void fn_71000f3030(void* call, UnkReflValue* value);

// The caller's mode at +0xe0: 1 binds by index.
struct UnkReflCallOwner {
    u8 pad_0x0[0xe0];
    s32 mode;
};

// A reflected object: its slot 0 gives its type.
struct UnkReflSelf {
    virtual const base::reflection::CType* vf_0x0();
};

// A value that refers to its data.
struct UnkValueRef_l0f01d0 : UnkReflValue {
    UnkValueRef_l0f01d0(const base::reflection::CType* value_type, const void* value, u32 flags) {
        data = nullptr;
        type = nullptr;
        alloc_flags = flags;
        fn_71000a18d4(this, value_type, value, true);
    }
    explicit UnkValueRef_l0f01d0(const UnkReflValue& other) {
        data = nullptr;
        type = nullptr;
        alloc_flags = other.alloc_flags;
        const void* value = nullptr;
        if (other.type)
            value = other.by_reference == 1 || other.type->m_size > 8 ? other.data : &other;
        fn_71000a18d4(this, other.type, value, true);
    }
    ~UnkValueRef_l0f01d0() { fn_71000a1c60(this); }
};

// Binds the leading parameters of `callee` the call can fill: the index or key from `key` (when the
// first parameter has that name and type) and then the object `self` (when the next is "oType" of
// type CType). Returns how many were bound.
u32 fn_71000f01d0(void* call, UnkReflCallOwner* owner, void*, const UnkEnumType* callee, const UnkReflValue* key,
                  UnkReflSelf* self) {
    static CStrId s_index("uIdx", true);
    static CStrId s_key("sKey", true);
    static CStrId s_type("oType", true);
    UnkEnumNames params = fn_710009b050(callee);
    u32 bound = 0;
    if (params.count != 0) {
        const UnkReflParam& param = params.data[0];
        const CStrId& first = owner->mode == 1 ? s_index : s_key;
        if (param.name.data == first.data && param.type == key->type) {
            {
                UnkValueRef_l0f01d0 value(*key);
                fn_71000f3030(call, &value);
            }
            bound = 1;
        }
        if (params.count > bound && params.data[bound].name.data == s_type.data &&
            params.data[bound].type == reinterpret_cast<const base::reflection::CType*>(fn_710009c7b8())) {
            {
                UnkValueRef_l0f01d0 value(self->vf_0x0(), self, 2);
                fn_71000f3030(call, &value);
            }
            ++bound;
        }
    }
    params.Free();
    return bound;
}
