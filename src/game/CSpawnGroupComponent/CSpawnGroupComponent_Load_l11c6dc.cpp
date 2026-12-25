// CSpawnGroupComponent unit (tools/tu_map.py unit 2703): loads the spawn group's settings from a file
// after the base component's and sets each on its reflected field by name; the later values are
// read only while the file has more.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntFile.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflTypedPtr.h"
#include "game/CActorComponent.h"
#include "game/UnkTU56.h"
#include "game/UnkTU85.h"
#include "types.h"

using base::global::CRntFile;
using base::global::CRntString;
using base::global::StringPoolEntry;
using base::global::StringPool;
using base::global::StrIdBase;
using base::math::CVector3D;
using base::reflection::CType;
using base::reflection::UnkReflTypedPtr;

struct UnkSpawnGroupField_l11c6dc {
    u8 pad_0x0[0xb0];
};

struct UnkSpawnGroupClass_l11c6dc {
    u8 pad_0x0[0xe8];
    UnkSpawnGroupField_l11c6dc* fields;  // 0xe8
    u64* keys;                           // 0xf0
    u32 count;                           // 0xf8

    UnkSpawnGroupField_l11c6dc* End() { return fields + count; }
    UnkSpawnGroupField_l11c6dc* Find(u64 key) {
        for (u64 i = 0; i < count; ++i)
            if (keys[i] == key)
                return &fields[i];
        return End();
    }
    // The field with that name hash, null when there is none.
    UnkSpawnGroupField_l11c6dc* FindField(u64 key) {
        UnkSpawnGroupField_l11c6dc* it = Find(key);
        return it != End() ? it : nullptr;
    }
};

// A reflected object: its class is vtable slot 0.
struct UnkSpawnGroupObject_l11c6dc {
    virtual UnkSpawnGroupClass_l11c6dc* GetClass();
};

struct UnkSpawnGroupValue_l11c6dc {
    const CType* type;
    void* value;
};

// Sets the field named by `key` from the value `in` points at, of the type `Type` gives.
template <const CType* (*Type)()>
static inline void Set(UnkSpawnGroupObject_l11c6dc* obj, u64 key, void* in) {
    UnkSpawnGroupClass_l11c6dc* cls = obj->GetClass();
    UnkReflTypedPtr typed;
    typed.type = reinterpret_cast<char*>(obj->GetClass());
    typed.ptr = obj;
    UnkSpawnGroupValue_l11c6dc value = {Type(), in};
    if (UnkSpawnGroupField_l11c6dc* field = cls->FindField(key))
        SetReflectedFieldValue(reinterpret_cast<UnkReflField*>(field), reinterpret_cast<const UnkReflFieldObject*>(&typed),
                      reinterpret_cast<UnkReflValueArg*>(&value));
}

// A string id as this loader builds it for a field: its destructor releases the string as CStrId's
// does, but decrements and tests the count in one step.
struct UnkFieldId_l11c6dc : StrIdBase {
    using StrIdBase::StrIdBase;
    ~UnkFieldId_l11c6dc() {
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

void fn_710111c6dc(UnkSpawnGroupObject_l11c6dc* self, CRntFile* file) {
    fn_710024fc0c(reinterpret_cast<UnkPickableItem_A4_b76*>(self), file);

    bool isGenerator;
    bool isInfinite;
    s32 maxToGenerate;
    s32 maxSimultaneous;
    f32 generateEvery;
    const char* onBeforeGenerateEntity;
    const char* onEntityGenerated;
    const char* onEnable;
    const char* onDisable;
    const char* onMaxSimultaneous;
    const char* onMaxGenerated;
    const char* onEntityDead;
    const char* onEntityDamaged;
    const char* onAllEntitiesDead;
    CRntFile_Read(file, &isGenerator, 1, 1);
    CRntFile_Read(file, &isInfinite, 1, 1);
    CRntFile_Read(file, &maxToGenerate, 4, 1);
    CRntFile_Read(file, &maxSimultaneous, 4, 1);
    CRntFile_Read(file, &generateEvery, 4, 1);
    CRntFile_ReadCString(file, &onBeforeGenerateEntity);
    CRntFile_ReadCString(file, &onEntityGenerated);
    CRntFile_ReadCString(file, &onEnable);
    CRntFile_ReadCString(file, &onDisable);
    CRntFile_ReadCString(file, &onMaxSimultaneous);
    CRntFile_ReadCString(file, &onMaxGenerated);
    CRntFile_ReadCString(file, &onEntityDead);
    CRntFile_ReadCString(file, &onEntityDamaged);
    CRntFile_ReadCString(file, &onAllEntitiesDead);

    Set<base::reflection::ValueType<bool>>(self, StringCrc64("bIsGenerator", 12), &isGenerator);
    Set<base::reflection::ValueType<bool>>(self, StringCrc64("bIsInfinite", 11), &isInfinite);
    Set<base::reflection::ValueType<s32>>(self, StringCrc64("iMaxToGenerate", 14), &maxToGenerate);
    Set<base::reflection::ValueType<s32>>(self, StringCrc64("iMaxSimultaneous", 16), &maxSimultaneous);
    Set<base::reflection::ValueType<f32>>(self, StringCrc64("fGenerateEvery", 14), &generateEvery);
    {
        u64 key = StringCrc64("sOnBeforeGenerateEntity", 23);
        CRntString str(onBeforeGenerateEntity);
        Set<base::reflection::ValueType<CRntString>>(self, key, &str);
    }
    {
        u64 key = StringCrc64("sOnEntityGenerated", 18);
        CRntString str(onEntityGenerated);
        Set<base::reflection::ValueType<CRntString>>(self, key, &str);
    }
    {
        u64 key = StringCrc64("sOnEnable", 9);
        CRntString str(onEnable);
        Set<base::reflection::ValueType<CRntString>>(self, key, &str);
    }
    {
        u64 key = StringCrc64("sOnDisable", 10);
        CRntString str(onDisable);
        Set<base::reflection::ValueType<CRntString>>(self, key, &str);
    }
    {
        u64 key = StringCrc64("sOnMaxSimultaneous", 18);
        CRntString str(onMaxSimultaneous);
        Set<base::reflection::ValueType<CRntString>>(self, key, &str);
    }
    {
        u64 key = StringCrc64("sOnMaxGenerated", 15);
        CRntString str(onMaxGenerated);
        Set<base::reflection::ValueType<CRntString>>(self, key, &str);
    }
    {
        u64 key = StringCrc64("sOnEntityDead", 13);
        CRntString str(onEntityDead);
        Set<base::reflection::ValueType<CRntString>>(self, key, &str);
    }
    {
        u64 key = StringCrc64("sOnEntityDamaged", 16);
        CRntString str(onEntityDamaged);
        Set<base::reflection::ValueType<CRntString>>(self, key, &str);
    }
    {
        u64 key = StringCrc64("sOnAllEntitiesDead", 18);
        CRntString str(onAllEntitiesDead);
        Set<base::reflection::ValueType<CRntString>>(self, key, &str);
    }

    // Values newer files add, read only while the file has more.
    if (file->position < file->size) {
        bool automanaged = false;
        CRntFile_Read(file, &automanaged, 1, 1);
        Set<base::reflection::ValueType<bool>>(self, StringCrc64("bAutomanaged", 12), &automanaged);
    }
    if (file->position < file->size) {
        bool autoenabled = false;
        CRntFile_Read(file, &autoenabled, 1, 1);
        Set<base::reflection::ValueType<bool>>(self, StringCrc64("bAutoenabled", 12), &autoenabled);
    }
    const char* shapeId;
    if (file->position < file->size) {
        CRntFile_ReadCString(file, &shapeId);
        u64 key = StringCrc64("sLogicCollisionShapeID", 22);
        UnkFieldId_l11c6dc id(shapeId, true);
        Set<base::reflection::ValueType<base::global::CStrId>>(self, key, &id);
    }

    CVector3D areaOffset;
    areaOffset.x = 0.0f;
    areaOffset.y = 0.0f;
    areaOffset.z = 0.0f;
    CVector3D areaSize;
    areaSize.x = 10000.0f;
    areaSize.y = 10000.0f;
    areaSize.z = 10000.0f;
    if (file->position < file->size) {
        CRntFile_Read(file, &areaOffset, 12, 1);
        CRntFile_Read(file, &areaSize, 12, 1);
        Set<base::reflection::ValueType<CVector3D>>(self, StringCrc64("vActiveAreaOffset", 17), &areaOffset);
        Set<base::reflection::ValueType<CVector3D>>(self, StringCrc64("vActiveAreaSize", 15), &areaSize);
    }
    // A flag older versions read and no longer use.
    if (file->position < file->size) {
        bool unused = false;
        CRntFile_Read(file, &unused, 1, 1);
    }
    if (file->position < file->size) {
        f32 unused;  // a second value after the probability, read and dropped
        f32 dropAmmoProb = 0.0f;
        CRntFile_Read(file, &dropAmmoProb, 4, 1);
        CRntFile_Read(file, &unused, 4, 1);
        Set<base::reflection::ValueType<f32>>(self, StringCrc64("fDropAmmoProb", 13), &dropAmmoProb);
    }
    if (file->position < file->size) {
        s32 initToGenerate = 0;
        CRntFile_Read(file, &initToGenerate, 4, 1);
        Set<base::reflection::ValueType<s32>>(self, StringCrc64("iInitToGenerate", 15), &initToGenerate);
    }
    if (file->position < file->size) {
        const char* arenaId;
        CRntFile_ReadCString(file, &arenaId);
        u64 key = StringCrc64("sArenaId", 8);
        UnkFieldId_l11c6dc id(arenaId, true);
        Set<base::reflection::ValueType<base::global::CStrId>>(self, key, &id);
    }
    if (file->position < file->size) {
        bool checkActiveDrops = false;
        CRntFile_Read(file, &checkActiveDrops, 1, 1);
        Set<base::reflection::ValueType<bool>>(self, StringCrc64("bCheckActiveDrops", 17), &checkActiveDrops);
    }
}
