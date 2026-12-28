// From unit 41 of tools/tu_map.py (base::global::timeline::CEvent): reads an event's fields from a
// file, each as its member's hash then a value of the member's type.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/color/CColor4F.h"
#include "base/global/CName.h"
#include "base/global/CRntFile.h"
#include "base/math/CVector.h"
#include "base/math/CVector4D.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "game/UnkTU85.h"
#include "types.h"

using base::global::CRntFile;
using base::reflection::CType;
using base::reflection::UnkReflTypedPtr;

struct UnkTimelineEvent_068f5c;
struct UnkReflField;
struct UnkReflFieldObject;
struct UnkReflValueArg;
struct UnkEnumType;
struct UnkFlagsetType_b0068;

UnkEnumType* fn_7100067f5c();
UnkEnumType* fn_7100068204();
bool fn_710009a430(UnkFlagsetType_b0068* self, const UnkReflFieldObject* obj, UnkReflField* field, CRntFile* file);

// The event as read here: its class (vtable slot 0), then a word the file starts with.
struct UnkEventView_l06790c {
    virtual char* GetClass();
    u32 field_0x8;
};

// A reflected field (0xb0 bytes): its type at +0x10.
struct UnkEventField_l06790c {
    u8 pad_0x0[0x10];
    const CType* type;
    u8 pad_0x18[0x98];
};
static_assert(sizeof(UnkEventField_l06790c) == 0xb0, "");

// A class's descriptor as the lookup sees it: its class (vtable slot 0) and its fields by name hash.
struct UnkEventClass_l06790c {
    virtual const CType* GetClass();
    u8 pad_0x8[0xe0];
    UnkEventField_l06790c* fields;  // +0xe8
    u64* keys;                     // +0xf0
    u32 count;                     // +0xf8

    UnkEventField_l06790c* End() { return fields + count; }
    UnkEventField_l06790c* Find(u64 key) {
        for (u64 i = 0; i < count; ++i)
            if (keys[i] == key)
                return &fields[i];
        return End();
    }
    // The field with the name hash, or null.
    UnkEventField_l06790c* FieldNamed(u64 key) {
        UnkEventField_l06790c* field = Find(key);
        return field != End() ? field : nullptr;
    }
};

// A field's type as the cast sees it (vtable slot 0 gives its class).
struct UnkEventFieldType_l06790c {
    virtual const CType* GetClass();
    u8 pad_0x8[0x8];
    u64 kind;  // +0x10: the hash of the type's name
};

// The colour type with three components; read with all of them at 1 by default.
struct UnkColor3F_l06790c {
    f32 r;
    f32 g;
    f32 b;

    UnkColor3F_l06790c(f32 r, f32 g, f32 b) : r(r), g(g), b(b) {}
};

// A value's type and where it is.
struct UnkEventValue_l06790c {
    const void* type;
    void* value;

    UnkEventValue_l06790c() = default;
    UnkEventValue_l06790c(const void* type, void* value) { Set(type, value); }
    void Set(const void* new_type, void* new_value) {
        value = new_value;
        type = new_type;
    }
};

// A string value: its length, then its characters.
struct UnkEventText_l06790c {
    char data[0x80];

    void Read(CRntFile* file) {
        u16 length;
        CRntFile_Read(file, &length, 2, 1);
        if (length != 0)
            CRntFile_Read(file, data, length, 1);
        data[length] = '\0';
    }
};

static inline void SetField(UnkEventField_l06790c* field, const UnkReflTypedPtr* obj, UnkEventValue_l06790c* value) {
    SetReflectedFieldValue(reinterpret_cast<UnkReflField*>(field), reinterpret_cast<const UnkReflFieldObject*>(obj),
                  reinterpret_cast<UnkReflValueArg*>(value));
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_710006790c(UnkTimelineEvent_068f5c* event, CRntFile* file) {
    UnkEventView_l06790c* self = reinterpret_cast<UnkEventView_l06790c*>(event);
    UnkReflTypedPtr obj;
    obj.type = fn_710009dcd8(self->GetClass(), self);
    obj.ptr = self;
    CRntFile_Read(file, &self->field_0x8, 4, 1);
    s32 count = 0;
    CRntFile_Read(file, &count, 4, 1);
    for (s32 i = 0; i < count; i++) {
        u64 hash;
        CRntFile_Read(file, &hash, 8, 1);
        const u64 key = hash;  // the member's name hash
        UnkEventClass_l06790c* owner = reinterpret_cast<UnkEventClass_l06790c*>(obj.type);
        UnkEventClass_l06790c* cls = nullptr;
        if (owner && fn_710009d50c(owner->GetClass(), fn_7100096100()))
            cls = owner;
        UnkEventField_l06790c* field = cls->FieldNamed(key);
        if (!field)
            continue;
        UnkEventFieldType_l06790c* type = (UnkEventFieldType_l06790c*)field->type;
        switch (type->kind) {
        case 0x6A0C7BDE338B1A2B: {
            bool value;
            CRntFile_Read(file, &value, 1, 1);
            const void* value_type = base::reflection::ValueType<bool>();
            UnkEventValue_l06790c arg = {value_type, &value};
            SetField(field, &obj, &arg);
            break;
        }
        case 0xC7058CEBEE667049: {  // a flag set
            UnkFlagsetType_b0068* flagset = nullptr;
            if (type && fn_710009d50c(type->GetClass(), fn_710009a11c()))
                flagset = reinterpret_cast<UnkFlagsetType_b0068*>(type);
            fn_710009a430(flagset, reinterpret_cast<const UnkReflFieldObject*>(&obj),
                          reinterpret_cast<UnkReflField*>(field), file);
            break;
        }
        case 0xBF34F79BBA0DEAF6:
        case 0x8C2DEEC131321516: {  // a string
            UnkEventText_l06790c text;
            text.Read(file);
            UnkEventValue_l06790c arg;
            const char* str = text.data;
            arg.Set(base::reflection::ValueType<const char*>(), &str);
            SetField(field, &obj, &arg);
            break;
        }
        case 0x3B98086A3ED2623D:
        case 0xB97CD894D76CACD6: {
            u32 value;
            CRntFile_Read(file, &value, 4, 1);
            const void* value_type = base::reflection::ValueType<u32>();
            UnkEventValue_l06790c arg = {value_type, &value};
            SetField(field, &obj, &arg);
            break;
        }
        case 0x937459BA5ED68A51: {
            f32 value;
            CRntFile_Read(file, &value, 4, 1);
            const void* value_type = base::reflection::ValueType<f32>();
            UnkEventValue_l06790c arg = {value_type, &value};
            SetField(field, &obj, &arg);
            break;
        }
        case 0x291E3F130F064F1D: {
            s32 value;
            CRntFile_Read(file, &value, 4, 1);
            const void* value_type = base::reflection::ValueType<s32>();
            UnkEventValue_l06790c arg = {value_type, &value};
            SetField(field, &obj, &arg);
            break;
        }
        case 0x28230A7FDBF66651: {
            u64 name = ~0ull;
            CRntFile_Read(file, &name, 8, 1);
            const void* value_type = base::reflection::ValueType<base::global::CName>();
            UnkEventValue_l06790c arg = {value_type, &name};
            SetField(field, &obj, &arg);
            break;
        }
        case 0x0D7B335721099BF9: {
            base::math::CVector3D value;
            value.x = 0.0f;
            value.y = 0.0f;
            value.z = 0.0f;
            CRntFile_Read(file, &value, 12, 1);
            const void* value_type = base::reflection::ValueType<base::math::CVector3D>();
            UnkEventValue_l06790c arg = {value_type, &value};
            SetField(field, &obj, &arg);
            break;
        }
        case 0x7C0E083AF861F5A8: {
            UnkColor3F_l06790c value(1.0f, 1.0f, 1.0f);
            CRntFile_Read(file, &value, 12, 1);
            const void* value_type = fn_7100067f5c();
            UnkEventValue_l06790c arg = {value_type, &value};
            SetField(field, &obj, &arg);
            break;
        }
        case 0x313DF0831835525F: {
            base::math::CVector4D value = {0.0f, 0.0f, 0.0f, 0.0f};
            CRntFile_Read(file, &value, 16, 1);
            const void* value_type = base::reflection::ValueType<base::math::CVector4D>();
            UnkEventValue_l06790c arg = {value_type, &value};
            SetField(field, &obj, &arg);
            break;
        }
        case 0x4048CBEEC15D3C0E: {
            base::color::CColor4F value(1.0f, 1.0f, 1.0f, 1.0f);
            CRntFile_Read(file, &value, 16, 1);
            const void* value_type = fn_7100068204();
            UnkEventValue_l06790c arg = {value_type, &value};
            SetField(field, &obj, &arg);
            break;
        }
        case 0xFC925429C459C462: {  // an enum: the member's word is written directly
            u32 value;
            CRntFile_Read(file, &value, 4, 1);
            UnkReflTypedPtr member = GetReflectedFieldTypedPtr(reinterpret_cast<UnkReflField*>(field), &obj);
            void* target = member.ptr;
            fn_710009dcd8(member.type, target);
            *static_cast<u32*>(target) = value;
            break;
        }
        }
    }
}
