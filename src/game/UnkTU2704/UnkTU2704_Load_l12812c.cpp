// UnkTU2704 (CSpawnPointComponent's unit): loads the spawn point's settings from a file after the base
// component's and sets each on its reflected field by name; the later groups only while the file has more.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntFile.h"
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "game/CActorComponent.h"
#include "game/CSpawnPointComponent.h"
#include "game/UnkTU56.h"
#include "game/UnkTU85.h"
#include "types.h"

using base::global::CRntFile;
using base::global::StringPool;
using base::global::StrIdBase;
using base::reflection::CType;
using base::reflection::UnkReflTypedPtr;

struct UnkSpawnPointField_l12812c {
    u8 pad_0x0[0xb0];
};

struct UnkSpawnPointClass_l12812c {
    u8 pad_0x0[0xe8];
    UnkSpawnPointField_l12812c* fields;  // 0xe8
    u64* keys;                           // 0xf0
    u32 count;                           // 0xf8

    UnkSpawnPointField_l12812c* End() { return fields + count; }
    UnkSpawnPointField_l12812c* Find(u64 key) {
        for (u64 i = 0; i < count; ++i)
            if (keys[i] == key)
                return &fields[i];
        return End();
    }
    // The field with that name hash, null when there is none.
    UnkSpawnPointField_l12812c* FindField(u64 key) {
        UnkSpawnPointField_l12812c* it = Find(key);
        return it != End() ? it : nullptr;
    }
};

// The component as a reflected object: its class is vtable slot 0 (the base component's layout has its
// vtable as a plain member, so the component is seen through this view to call it).
struct UnkSpawnPointObject_l12812c {
    virtual UnkSpawnPointClass_l12812c* GetClass();
};

struct UnkSpawnPointValue_l12812c {
    const CType* type;
    void* value;
};

// Sets the field named by `key` from the value `in` points at, of the type `Type` gives.
template <const CType* (*Type)()>
static inline void Set(UnkSpawnPointObject_l12812c* obj, u64 key, void* in) {
    UnkSpawnPointClass_l12812c* cls = obj->GetClass();
    UnkReflTypedPtr typed;
    typed.type = reinterpret_cast<char*>(obj->GetClass());
    typed.ptr = obj;
    UnkSpawnPointValue_l12812c value = {Type(), in};
    if (UnkSpawnPointField_l12812c* field = cls->FindField(key))
        SetReflectedFieldValue(reinterpret_cast<UnkReflField*>(field), reinterpret_cast<const UnkReflFieldObject*>(&typed),
                      reinterpret_cast<UnkReflValueArg*>(&value));
}

// A string id as this loader builds it for a field: its destructor decrements and tests the count in one
// step.
struct UnkFieldId_l12812c : StrIdBase {
    using StrIdBase::StrIdBase;
    ~UnkFieldId_l12812c() {
        if (StringPool* pool = g_string_pool) {
            if (data && data != &pool->empty) {
                if (--data->ref_count == 0) {
                    StringPool_Release(pool, data);
                    pool = g_string_pool;
                }
            }
            data = &pool->empty;
        }
    }
};

static inline bool HasMore(CRntFile* file) { return file->position < file->size; }

void fn_710112812c(CSpawnPointComponent* component, CRntFile* file) {
    fn_710024fc0c(reinterpret_cast<UnkPickableItem_A4_b76*>(component), file);
    auto* self = reinterpret_cast<UnkSpawnPointObject_l12812c*>(component);

    const char* unused;  // read and skipped
    const char* startAnimation;
    const char* onBeforeGenerate;
    const char* onEntityGenerated;
    const char* charClass;
    bool spawnOnFloor = false;
    CRntFile_ReadCString(file, &unused);
    CRntFile_ReadCString(file, &charClass);
    CRntFile_ReadCString(file, &startAnimation);
    CRntFile_ReadCString(file, &onBeforeGenerate);
    CRntFile_ReadCString(file, &onEntityGenerated);
    CRntFile_Read(file, &spawnOnFloor, 1, 1);

    {
        u64 key = StringCrc64("sCharClass", 10);
        UnkFieldId_l12812c id(charClass, true);
        Set<base::reflection::ValueType<base::global::CStrId>>(self, key, &id);
    }
    {
        u64 key = StringCrc64("sOnBeforeGenerate", 17);
        UnkFieldId_l12812c id(onBeforeGenerate, true);
        Set<base::reflection::ValueType<base::global::CStrId>>(self, key, &id);
    }
    {
        u64 key = StringCrc64("sOnEntityGenerated", 18);
        UnkFieldId_l12812c id(onEntityGenerated, true);
        Set<base::reflection::ValueType<base::global::CStrId>>(self, key, &id);
    }
    {
        u64 key = StringCrc64("sStartAnimation", 15);
        UnkFieldId_l12812c id(startAnimation, true);
        Set<base::reflection::ValueType<base::global::CStrId>>(self, key, &id);
    }
    {
        u64 key = StringCrc64("bSpawnOnFloor", 13);
        Set<base::reflection::ValueType<bool>>(self, key, &spawnOnFloor);
    }
    if (HasMore(file)) {
        bool checkCollisions;
        CRntFile_Read(file, &checkCollisions, 1, 1);
        u64 key = StringCrc64("bCheckCollisions", 16);
        Set<base::reflection::ValueType<bool>>(self, key, &checkCollisions);
    }
    if (HasMore(file)) {
        f32 timeToActivate;
        s32 maxNumToGenerate;
        CRntFile_Read(file, &timeToActivate, 4, 1);
        CRntFile_Read(file, &maxNumToGenerate, 4, 1);
        u64 key = StringCrc64("fTimeToActivate", 15);
        Set<base::reflection::ValueType<f32>>(self, key, &timeToActivate);
        key = StringCrc64("iMaxNumToGenerate", 17);
        Set<base::reflection::ValueType<s32>>(self, key, &maxNumToGenerate);
    }
    if (HasMore(file)) {
        const char* sceneShapeId;
        CRntFile_ReadCString(file, &sceneShapeId);
        u64 key = StringCrc64("sSceneShapeId", 13);
        UnkFieldId_l12812c id(sceneShapeId, true);
        Set<base::reflection::ValueType<base::global::CStrId>>(self, key, &id);
    }
    if (HasMore(file)) {
        const char* collisionSceneShapeId;
        CRntFile_ReadCString(file, &collisionSceneShapeId);
        u64 key = StringCrc64("sCollisionSceneShapeId", 22);
        UnkFieldId_l12812c id(collisionSceneShapeId, true);
        Set<base::reflection::ValueType<base::global::CStrId>>(self, key, &id);
    }
    if (HasMore(file)) {
        bool startEnabled;
        bool automanaged;
        CRntFile_Read(file, &startEnabled, 1, 1);
        CRntFile_Read(file, &automanaged, 1, 1);
        u64 key = StringCrc64("bStartEnabled", 13);
        Set<base::reflection::ValueType<bool>>(self, key, &startEnabled);
        key = StringCrc64("bAutomanaged", 12);
        Set<base::reflection::ValueType<bool>>(self, key, &automanaged);
    }
    if (HasMore(file)) {
        const char* navigableShape;
        CRntFile_ReadCString(file, &navigableShape);
        u64 key = StringCrc64("sNavigableShape", 15);
        UnkFieldId_l12812c id(navigableShape, true);
        Set<base::reflection::ValueType<base::global::CStrId>>(self, key, &id);
    }
}
