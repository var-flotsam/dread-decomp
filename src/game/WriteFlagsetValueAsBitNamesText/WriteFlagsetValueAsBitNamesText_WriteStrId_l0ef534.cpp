// Unit 93: the text writer for a string id: converts the typed value to a base::global::CStrId
// and copies its text into the writer's buffer; false when the value does not convert.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <string.h>

#include "base/global/CStrId.h"
#include "base/reflection.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflValue.h"
#include "types.h"

using base::global::CStrId;
using base::reflection::CType;
using base::reflection::UnkReflValue;
using base::reflection::UnkTypedRef;

struct UnkTextWriter_b0166 {
    u8 unk_0x0[0xc];
    char text[0x200];
};

UnkReflValue fn_710009da40(const CType* type, const UnkTypedRef* src, const CType* to);

namespace {

template <class T>
inline bool IsKindOf(const UnkReflValue& value) {
    const CType* type = reinterpret_cast<const CType*>(value.type);
    return type && fn_710009d50c(type, base::reflection::ValueType<T>());
}

// Copies the text of the id that `value` holds, if it holds one.
inline bool CopyIdText(char (&text)[0x200], UnkReflValue& value) {
    if (value.type) {
        CStrId id;
        if (IsKindOf<CStrId>(value)) {
            id = *base::reflection::refl_ArgValue<CStrId>(&value);
            strncpy(text, id.Text(), sizeof(text));
            return true;
        }
    }
    return false;
}

}  // namespace

bool fn_71000ef534(UnkTextWriter_b0166* self, const UnkTypedRef* value) {
    const CType* type = value->type;
    UnkTypedRef ref;
    fn_71000a174c(&ref, value);
    UnkReflValue converted = fn_710009da40(type, &ref, base::reflection::ValueType<CStrId>());
    bool copied = CopyIdText(self->text, converted);
    fn_71000a1c60(&converted);
    return copied;
}
