// Unit 90 of tools/tu_map.py (no class hint): the version writer's (UnkVersionWriter_A1_b71.cpp)
// write of one reflected value: a byte block (length and bytes), a string (as text with its end),
// or the raw bytes of any other type.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_aca57c/UnkBufferString.h"
#include "base/animation/CBlendSpaceResource.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntFile.h"
#include "base/global/CRntString.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkTU56.h"
#include "game/UnkWriter_b0202.h"
#include "types.h"
#include "base/reflection.h"
#include "base/input/CRumbleManager/CTunableRumbleManager.h"

using base::reflection::CType;
using base::reflection::UnkReflValue;
using base::reflection::TypedValueRef;

using UnkString200 = UnkBufferString<0x200, g_unk_7101a1a5a8>;

// Destroys the reflected value.
struct UnkValueGuard_b0202 {
    UnkReflValue* value;
    ~UnkValueGuard_b0202() { fn_71000a1c60(value); }
};

// A length and its bytes.
struct UnkBlob_b0202 {
    u32 length;
    u8* data;  // 0x8
};

// The part of a type descriptor this writer reads.
struct UnkTypeInfo_b0202 {
    u8 pad_0x0[0x18];
    u64 field_0x18;  // 0x18
};

void fn_71000ed480(UnkWriter_b0202* self, const TypedValueRef* ref) {
    if (fn_710009d50c(ref->type, static_cast<const CType*>(fn_710000ffd0()))) {
        const UnkBlob_b0202* blob = static_cast<const UnkBlob_b0202*>(ref->value);
        if (blob) {
            CRntFile_WriteFormat(self->file, "i", blob->length);
            CRntFile_Write(self->file, blob->data, blob->length);
            return;
        }
    }
    if (!fn_710009d52c(ref->type, base::reflection::ValueType<base::global::CRntString>())) {
        CRntFile_Write(self->file, ref->value, reinterpret_cast<const UnkTypeInfo_b0202*>(ref->type)->field_0x18);
        return;
    }
    UnkReflValue value = fn_71000a1774(ref, base::reflection::ValueType<base::global::CRntString>());
    UnkValueGuard_b0202 guard = {&value};
    UnkString200 text;
    const CType* value_type = value.type;
    if (value_type && fn_710009d50c(value_type, base::reflection::ValueType<base::global::CRntString>())) {
        const base::global::CRntString* src = nullptr;
        if (value.type)
            src = value.by_reference == 1 || value.type->m_size > 8
                      ? static_cast<const base::global::CRntString*>(value.data)
                      : reinterpret_cast<const base::global::CRntString*>(&value);
        CRntString_Assign(text.Str(), src);
        base::global::CRntFile* file = self->file;
        const char* chars = text.Str()->data;
        if (!chars)
            chars = g_empty_text;
        CRntFile_Write(file, chars, __builtin_strlen(chars) + 1);
    }
}
