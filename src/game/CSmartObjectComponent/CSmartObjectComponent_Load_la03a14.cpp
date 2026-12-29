// CSmartObjectComponent unit (tools/tu_map.py unit 1512): loads the component's settings from a file
// after the base component's, and sets each on its reflected fields by name: sOnUseStart,
// sOnUseFailure, sOnUseSuccess, sUsableEntity, sDefaultUseAction, sDefaultAbortAction and
// bStartEnabled; two later values are read and dropped.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntFile.h"
#include "base/global/CStrId.h"
#include "base/global/UnkOneStepStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "game/CActorComponent.h"
#include "game/UnkTU56.h"
#include "game/UnkTU85.h"
#include "game/UnkTypedValue.h"
#include "types.h"

using base::global::CRntFile;
using base::global::StringPoolEntry;
using base::reflection::CType;
using base::reflection::UnkReflTypedPtr;

struct UnkSmartObjectField_la03a14 {
    u8 pad_0x0[0xb0];
};

struct UnkSmartObjectClass_la03a14 {
    u8 pad_0x0[0xe8];
    UnkSmartObjectField_la03a14* fields;  // 0xe8
    u64* keys;                            // 0xf0
    u32 count;                            // 0xf8

    UnkSmartObjectField_la03a14* End() { return fields + count; }
    UnkSmartObjectField_la03a14* Find(u64 key) {
        for (u64 i = 0; i < count; ++i)
            if (keys[i] == key)
                return &fields[i];
        return End();
    }
    // The field with that name hash, null when there is none.
    UnkSmartObjectField_la03a14* FindField(u64 key) {
        UnkSmartObjectField_la03a14* it = Find(key);
        return it != End() ? it : nullptr;
    }
};

// A reflected object: its class is vtable slot 0.
struct UnkSmartObjectObject_la03a14 {
    virtual UnkSmartObjectClass_la03a14* GetClass();
};

// Sets the field named by `key` from the value `in` points at, of the type `Type` gives.
template <const CType* (*Type)()>
static inline void Set(UnkSmartObjectObject_la03a14* obj, u64 key, void* in) {
    UnkSmartObjectClass_la03a14* cls = obj->GetClass();
    UnkReflTypedPtr typed;
    typed.type = reinterpret_cast<char*>(obj->GetClass());
    typed.ptr = obj;
    UnkTypedValue value = {Type(), in};
    if (UnkSmartObjectField_la03a14* field = cls->FindField(key))
        SetReflectedFieldValue(reinterpret_cast<UnkReflField*>(field), reinterpret_cast<const UnkReflFieldObject*>(&typed),
                      reinterpret_cast<UnkReflValueArg*>(&value));
}

void CSmartObjectComponent_LoadFromFile(UnkSmartObjectObject_la03a14* self, CRntFile* file) {
    fn_710024fc0c(reinterpret_cast<UnkPickableItem_A4_b76*>(self), file);

    bool startEnabled;
    const char* onUseStart;
    const char* onUseSuccess;
    const char* onUseFailure;
    const char* usableEntity;
    const char* defaultUseAction;
    const char* defaultAbortAction;
    CRntFile_Read(file, &startEnabled, 1, 1);
    CRntFile_ReadCString(file, &onUseStart);
    CRntFile_ReadCString(file, &onUseSuccess);
    CRntFile_ReadCString(file, &onUseFailure);
    CRntFile_ReadCString(file, &usableEntity);
    CRntFile_ReadCString(file, &defaultUseAction);
    CRntFile_ReadCString(file, &defaultAbortAction);

    {
        u64 key = StringCrc64("sOnUseStart", 11);
        UnkOneStepStrId id(onUseStart, true);
        Set<base::reflection::ValueType<base::global::CStrId>>(self, key, &id);
    }
    {
        u64 key = StringCrc64("sOnUseFailure", 13);
        UnkOneStepStrId id(onUseFailure, true);
        Set<base::reflection::ValueType<base::global::CStrId>>(self, key, &id);
    }
    {
        u64 key = StringCrc64("sOnUseSuccess", 13);
        UnkOneStepStrId id(onUseSuccess, true);
        Set<base::reflection::ValueType<base::global::CStrId>>(self, key, &id);
    }
    {
        u64 key = StringCrc64("sUsableEntity", 13);
        UnkOneStepStrId id(usableEntity, true);
        Set<base::reflection::ValueType<base::global::CStrId>>(self, key, &id);
    }
    {
        u64 key = StringCrc64("sDefaultUseAction", 17);
        UnkOneStepStrId id(defaultUseAction, true);
        Set<base::reflection::ValueType<base::global::CStrId>>(self, key, &id);
    }
    {
        u64 key = StringCrc64("sDefaultAbortAction", 19);
        UnkOneStepStrId id(defaultAbortAction, true);
        Set<base::reflection::ValueType<base::global::CStrId>>(self, key, &id);
    }
    Set<base::reflection::ValueType<bool>>(self, StringCrc64("bStartEnabled", 13), &startEnabled);

    // Two values older files no longer use: read and dropped.
    if (file->position < file->size) {
        bool unused = false;
        CRntFile_Read(file, &unused, 1, 1);
    }
    if (file->position < file->size) {
        s32 unused = -1;
        CRntFile_Read(file, &unused, 4, 1);
    }
}
