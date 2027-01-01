// base::global::timeline::CTrack's unit: reads a track from a file: its start and end (tenths of a frame),
// then a count of reflected fields, each given by its name's hash and set from a value read as the
// field's type says.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/color/CColor4F.h"
#include "base/global/CName.h"
#include "base/global/CRntFile.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "game/UnkTU85.h"
#include "types.h"

using base::global::CRntFile;
using base::reflection::CClass;
using base::reflection::CType;
using base::reflection::CVariable;
using base::reflection::ReflectedObject;
using base::reflection::UnkReflTypedPtr;
using base::reflection::ValueType;

struct UnkReflField;
struct UnkReflFieldObject;
struct UnkReflValueArg;
struct UnkFlagsetType_b0068;
bool fn_710009a430(UnkFlagsetType_b0068* self, const UnkReflFieldObject* obj, UnkReflField* field, CRntFile* file);

// The colour types' descriptors.
struct UnkEnumType;
UnkEnumType* fn_7100067f5c();  // "base::color::CColor3F"
UnkEnumType* fn_7100068204();  // "base::color::CColor4F"

struct UnkTrack_06b6e4;

struct UnkTrackBody_l06afd4 {
    virtual char* GetClass();
    u8 pad_0x8[0x8];
    f32 field_0x10;  // start in frames
    f32 field_0x14;  // end in frames
};

struct UnkColor3_l06afd4 {
    f32 r;
    f32 g;
    f32 b;

    UnkColor3_l06afd4(f32 r_, f32 g_, f32 b_) : r(r_), g(g_), b(b_) {}
};

// The type if it is of the class `Get` describes, else null.
template <const CClass* (*Get)()>
static inline const CType* CastType_l06afd4(const CType* type) {
    return type && fn_710009d50c(reinterpret_cast<const ReflectedObject*>(type)->refl_GetDynamicClass(), Get())
               ? type
               : nullptr;
}

// The object's field of the name `key` hashes, or null.
static inline CVariable* FindField_l06afd4(const UnkReflTypedPtr& obj, u64 key) {
    const CType* type = reinterpret_cast<const CType*>(obj.type);
    CClass* cls = static_cast<CClass*>(const_cast<CType*>(CastType_l06afd4<fn_7100096100>(type)));
    CVariable* field = base::reflection::refl_FindFieldOrEnd(cls, key);
    return field != cls->m_fields.End() ? field : nullptr;
}

// A pointer to a value with the value's type.
static inline UnkReflTypedPtr PointTo_l06afd4(const CType* type, const void* value) {
    UnkReflTypedPtr typed;
    typed.ptr = const_cast<void*>(value);
    typed.type = reinterpret_cast<char*>(const_cast<CType*>(type));
    return typed;
}

template <class T>
static inline UnkReflTypedPtr PointTo_l06afd4(const T& value) {
    return PointTo_l06afd4(ValueType<T>(), &value);
}

static inline void SetField_l06afd4(CVariable* field, const UnkReflTypedPtr& obj, const UnkReflTypedPtr& value) {
    SetReflectedFieldValue(reinterpret_cast<UnkReflField*>(field), reinterpret_cast<const UnkReflFieldObject*>(&obj),
                           reinterpret_cast<UnkReflValueArg*>(const_cast<UnkReflTypedPtr*>(&value)));
}

// Reads a string: its length, then its characters.
static inline void ReadText_l06afd4(CRntFile* file, char* text) {
    u16 length;
    CRntFile_Read(file, &length, 2, 1);
    if (length)
        CRntFile_Read(file, text, length, 1);
    text[length] = '\0';
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_710006afd4(UnkTrack_06b6e4* track, CRntFile* file) {
    UnkTrackBody_l06afd4* self = reinterpret_cast<UnkTrackBody_l06afd4*>(track);
    u32 start;
    u32 length;
    CRntFile_Read(file, &start, 4, 1);
    CRntFile_Read(file, &length, 4, 1);
    self->field_0x10 = start * 0.1f;
    self->field_0x14 = length * 0.1f;

    UnkReflTypedPtr obj;
    obj.type = fn_710009dcd8(self->GetClass(), self);
    obj.ptr = self;

    s32 count = 0;
    CRntFile_Read(file, &count, 4, 1);
    for (s32 i = 0; i < count; ++i) {
        u64 hash;
        CRntFile_Read(file, &hash, 8, 1);
        CVariable* field = FindField_l06afd4(obj, hash);
        if (!field)
            continue;

        const CType* type = field->type;
        switch (static_cast<s64>(type->m_kind)) {
        case static_cast<s64>(0x6a0c7bde338b1a2bull): {
            bool value;
            CRntFile_Read(file, &value, 1, 1);
            SetField_l06afd4(field, obj, PointTo_l06afd4(value));
            break;
        }
        case static_cast<s64>(0x3b98086a3ed2623dull):
        case static_cast<s64>(0xf6d656c06a983519ull):
        case static_cast<s64>(0xb97cd894d76cacd6ull): {
            u32 value;
            CRntFile_Read(file, &value, 4, 1);
            SetField_l06afd4(field, obj, PointTo_l06afd4(value));
            break;
        }
        case static_cast<s64>(0x28230a7fdbf66651ull): {
            base::global::CName value(base::global::PrecomputedHash{}, ~0ull);
            CRntFile_Read(file, &value, 8, 1);
            SetField_l06afd4(field, obj, PointTo_l06afd4(value));
            break;
        }
        case static_cast<s64>(0xbf34f79bba0deaf6ull):
        case static_cast<s64>(0x8c2deec131321516ull): {
            char text[0x140];
            ReadText_l06afd4(file, text);
            SetField_l06afd4(field, obj, PointTo_l06afd4<const char*>(text));
            break;
        }
        case static_cast<s64>(0x0d7b335721099bf9ull): {
            base::math::CVector3D value;
            value.x = 0.0f;
            value.y = 0.0f;
            value.z = 0.0f;
            CRntFile_Read(file, &value, 0xc, 1);
            SetField_l06afd4(field, obj, PointTo_l06afd4(value));
            break;
        }
        case static_cast<s64>(0x291e3f130f064f1dull): {
            s32 value;
            CRntFile_Read(file, &value, 4, 1);
            SetField_l06afd4(field, obj, PointTo_l06afd4(value));
            break;
        }
        case static_cast<s64>(0x7c0e083af861f5a8ull): {
            UnkColor3_l06afd4 value(1.0f, 1.0f, 1.0f);
            CRntFile_Read(file, &value, 0xc, 1);
            SetField_l06afd4(field, obj, PointTo_l06afd4(reinterpret_cast<const CType*>(fn_7100067f5c()), &value));
            break;
        }
        case static_cast<s64>(0x937459ba5ed68a51ull): {
            f32 value;
            CRntFile_Read(file, &value, 4, 1);
            SetField_l06afd4(field, obj, PointTo_l06afd4(value));
            break;
        }
        case static_cast<s64>(0x4048cbeec15d3c0eull): {
            base::color::CColor4F value(1.0f, 1.0f, 1.0f, 1.0f);
            CRntFile_Read(file, &value, 0x10, 1);
            SetField_l06afd4(field, obj, PointTo_l06afd4(reinterpret_cast<const CType*>(fn_7100068204()), &value));
            break;
        }
        case static_cast<s64>(0x313df0831835525full): {
            base::math::CVector4D value = {};
            CRntFile_Read(file, &value, 0x10, 1);
            SetField_l06afd4(field, obj, PointTo_l06afd4(value));
            break;
        }
        case static_cast<s64>(0xfc925429c459c462ull): {
            // An enum: its value is stored straight into the member.
            u32 value;
            CRntFile_Read(file, &value, 4, 1);
            UnkReflTypedPtr member = GetReflectedFieldTypedPtr(reinterpret_cast<UnkReflField*>(field), &obj);
            u32* target = static_cast<u32*>(member.ptr);
            fn_710009dcd8(member.type, target);
            *target = value;
            break;
        }
        case static_cast<s64>(0xc7058cebee667049ull): {
            const CType* flags = CastType_l06afd4<fn_710009a11c>(type);
            fn_710009a430(reinterpret_cast<UnkFlagsetType_b0068*>(const_cast<CType*>(flags)),
                          reinterpret_cast<const UnkReflFieldObject*>(&obj), reinterpret_cast<UnkReflField*>(field),
                          file);
            break;
        }
        }
    }
}
