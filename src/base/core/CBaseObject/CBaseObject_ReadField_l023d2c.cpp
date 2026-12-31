// base::core::CBaseObject's unit (unit 29): reads one reflected field of an object from a file as the code of
// the field's type says (bytes for numbers and vectors, a string for strings and enum names, the flag set's own
// reader for flag sets) and sets the field.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/animation/CBlendSpaceResource.h"
#include "base/core/CBaseObject.h"
#include "base/global/CRntFile.h"
#include "base/global/CRntString.h"
#include "base/math/CVector.h"
#include "base/math/CVector4D.h"
#include "base/reflection/CClass.h"
#include "base/reflection/CEnumType.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "game/UnkTU56.h"
#include "game/UnkTU85.h"
#include "types.h"

using base::global::CRntFile;
using base::global::CRntString;
using base::reflection::CClass;
using base::reflection::CEnumType;
using base::reflection::CType;
using base::reflection::ReflectedObject;
using base::reflection::UnkReflTypedPtr;
using base::reflection::ValueType;

struct UnkFlagsetType_b0068;

bool fn_710009a430(UnkFlagsetType_b0068* self, const UnkReflFieldObject* obj, UnkReflField* field, CRntFile* file);
bool fn_7100099890(const CEnumType* self, const char* name, s32* out);
bool fn_71000e74bc(UnkReflField* field);  // whether a field without an accessor can be set
// Sets the enum `obj` points to.
void fn_7100099960(const CEnumType* self, const UnkReflFieldObject* obj, s32 value);

// A reflected field as read here.
struct UnkReadField_l023d2c {
    u8 pad_0x0[0x10];
    ReflectedObject* type;  // 0x10
};

// A pointer to an object or a value, with its type.
struct UnkTyped_l023d2c {
    const void* type;
    const void* ptr;

    UnkTyped_l023d2c(const void* new_type, const void* new_ptr) { Set(new_type, new_ptr); }
    explicit UnkTyped_l023d2c(ReflectedObject* object) { Set(object->refl_GetDynamicClass(), object); }
    template <class T>
    explicit UnkTyped_l023d2c(const T& value) {
        Set(ValueType<T>(), &value);
    }
    void Set(const void* new_type, const void* new_ptr) {
        ptr = new_ptr;
        type = new_type;
    }
};

static inline UnkReflField* Field(UnkReadField_l023d2c* field) {
    return reinterpret_cast<UnkReflField*>(field);
}

static inline const UnkReflFieldObject* Object(const UnkTyped_l023d2c& typed) {
    return reinterpret_cast<const UnkReflFieldObject*>(&typed);
}

static inline bool Set(UnkReadField_l023d2c* field, const UnkTyped_l023d2c& object, const UnkTyped_l023d2c& value) {
    return SetReflectedFieldValue(Field(field), Object(object),
                                  reinterpret_cast<UnkReflValueArg*>(const_cast<UnkTyped_l023d2c*>(&value)));
}

// The type if it is of the class `Get` describes, else null.
template <class T, const CClass* (*Get)()>
static inline T* CastType(ReflectedObject* type) {
    return type && fn_710009d50c(type->refl_GetDynamicClass(), Get()) ? reinterpret_cast<T*>(type) : nullptr;
}

bool fn_7100023d2c(UnkNode_ldb40dc* node, UnkNodeField* node_field, CRntFile* file) {
    ReflectedObject* self = reinterpret_cast<ReflectedObject*>(node);
    UnkReadField_l023d2c* field = reinterpret_cast<UnkReadField_l023d2c*>(node_field);
    if (!field)
        return false;

    bool result = false;
    switch (fn_7100024140(reinterpret_cast<const CType*>(field->type))) {
    case 'b': {
        bool value;
        CRntFile_Read(file, &value, sizeof(value), 1);
        result = Set(field, UnkTyped_l023d2c(self), UnkTyped_l023d2c(value));
        break;
    }
    case 'i': {
        s32 value;
        CRntFile_Read(file, &value, sizeof(value), 1);
        result = Set(field, UnkTyped_l023d2c(self), UnkTyped_l023d2c(value));
        break;
    }
    case 'u': {
        u32 value;
        CRntFile_Read(file, &value, sizeof(value), 1);
        result = Set(field, UnkTyped_l023d2c(self), UnkTyped_l023d2c(value));
        break;
    }
    case 'I': {
        s64 value;
        CRntFile_Read(file, &value, sizeof(value), 1);
        result = Set(field, UnkTyped_l023d2c(self), UnkTyped_l023d2c(fn_7100024324(), &value));
        break;
    }
    case 'U': {
        u64 value;
        CRntFile_Read(file, &value, sizeof(value), 1);
        result = Set(field, UnkTyped_l023d2c(self), UnkTyped_l023d2c(fn_7100010e58(), &value));
        break;
    }
    case 'f': {
        f32 value;
        CRntFile_Read(file, &value, sizeof(value), 1);
        result = Set(field, UnkTyped_l023d2c(self), UnkTyped_l023d2c(value));
        break;
    }
    case 'y': {
        base::math::CVector2D value = {0.0f, 0.0f};
        CRntFile_Read(file, &value, sizeof(value), 1);
        result = Set(field, UnkTyped_l023d2c(self), UnkTyped_l023d2c(value));
        break;
    }
    case 'v': {
        base::math::CVector3D value;
        value.x = 0.0f;
        value.y = 0.0f;
        value.z = 0.0f;
        CRntFile_Read(file, &value, sizeof(value), 1);
        result = Set(field, UnkTyped_l023d2c(self), UnkTyped_l023d2c(value));
        break;
    }
    case 'e': {
        const char* name;
        CRntFile_ReadCString(file, &name);
        const CEnumType* type = CastType<const CEnumType, fn_710009921c>(field->type);
        s32 value;
        if (!fn_7100099890(type, name, &value) || !fn_71000e74bc(Field(field)))
            break;
        UnkReflTypedPtr member = GetReflectedFieldTypedPtr(
            Field(field), reinterpret_cast<const UnkReflTypedPtr*>(Object(UnkTyped_l023d2c(self))));
        void* target = member.ptr;
        fn_7100099960(type,
                      Object(UnkTyped_l023d2c(fn_710009dcd8(fn_710009dcd8(member.type, target), target), target)),
                      value);
        result = true;
        break;
    }
    case 'F':
        // The reader's result is not used: the field counts as not read.
        fn_710009a430(CastType<UnkFlagsetType_b0068, fn_710009a11c>(field->type), Object(UnkTyped_l023d2c(self)),
                      Field(field), file);
        break;
    case 's': {
        const char* text;
        CRntFile_ReadCString(file, &text);
        result = Set(field, UnkTyped_l023d2c(self), UnkTyped_l023d2c(CRntString(text)));
        break;
    }
    case 'w': {
        base::math::CVector4D value = {0.0f, 0.0f, 0.0f, 0.0f};
        CRntFile_Read(file, &value, sizeof(value), 1);
        result = Set(field, UnkTyped_l023d2c(self), UnkTyped_l023d2c(value));
        break;
    }
    }
    return result;
}
