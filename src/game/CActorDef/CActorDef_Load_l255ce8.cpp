// CActorDef's unit (tools/tu_map.py unit 345): loads an actor definition from its file (the "actordef"
// category and the path `key`): reads its name (used when the caller
// gives none) and its class, then loads the given object, or a new one of that class, through a load
// request. Returns the object, or null when it fails to load.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CActorDef.h"

#include "base/UnkCache.h"
#include "base/UnkHashStream.h"
#include "base/UnkStrIdPathPair.h"
#include "base/UnkStrPair.h"
#include "base/animation/CBlendSpaceResource.h"
#include "base/core/CAsset.h"
#include "base/file/CThreadSafeDevice.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntFile.h"
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/CClass.h"
#include "base/reflection/ReflectedClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkTU2527.h"
#include "game/UnkTU56.h"
#include "game/UnkTU83.h"
#include "reflected/CActorDef.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CRntFile;
using base::global::CRntString;
using base::global::CStrId;
using base::reflection::CType;

struct UnkFileReader;

extern char g_unk_7101a20c58[];
// The class's description, getter and dynamic getter, as tools/gen_reflection.py writes them; the unit's functions
// below use the getter's result, which the compiler folds to the class object.
struct CActorDef::refl_Description : base::reflection::ClassDescription {
    static constexpr u64 size = sizeof(CActorDef);
    static constexpr auto equals = &refl_Equals;
    static constexpr auto hash = &refl_Hash;
    static constexpr auto type_of = &refl_TypeOf;
    static constexpr auto construct = &refl_Construct;
    static constexpr auto destroy = &refl_Destroy;
};
DREAD_REFLECTED_DECLARED_CLASS(CActorDef, base::core::CDefinition);
const base::reflection::CClass* CActorDef::refl_GetDynamicClass() const { return refl_GetClass(); }

// The object an actor definition is loaded into.
struct UnkActorDefObject_l255ce8 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
};

// The class an object is created from: its size and constructor.
struct UnkActorDefClass_l255ce8 {
    virtual const base::reflection::CClass* vf_0x0() const;
    u8 pad_0x8[0x10];
    u64 size;                         // 0x18
    u8 pad_0x20[0x8];
    void (*construct)(void* object);  // 0x28
};

// The file a definition is read from: its category and its path.
struct UnkActorDefFileId_l255ce8 {
    CStrId category;
    CFilePathStrId path;

    UnkActorDefFileId_l255ce8(const CStrId& category, CFilePathStrId path) : category(category), path(path) {}
};

// The plain load request, as base/UnkCache.h builds it: its own vtable, then the fields.
struct UnkRequestBase_l255ce8 : base::UnkLoadRequest {
    UnkRequestBase_l255ce8(u32 a, void* b) : base::UnkLoadRequest{g_unk_7101a19610 + 0x10, 0, a, b} {}
};

// The derived request's vtable goes in once the base is built.
struct UnkNamedRequestHead_l255ce8 : UnkRequestBase_l255ce8 {
    UnkNamedRequestHead_l255ce8() : UnkRequestBase_l255ce8(2, nullptr) { vtable = g_unk_7101a20c58 + 0x10; }
};

// The request an object is loaded with: the definition's name and the open file.
struct UnkActorDefLoadRequest_l255ce8 : UnkNamedRequestHead_l255ce8 {
    CStrId name;     // 0x20
    CRntFile* file;  // 0x28

    UnkActorDefLoadRequest_l255ce8(const CStrId& name, CRntFile* file) : name(name), file(file) {}
    ~UnkActorDefLoadRequest_l255ce8() { vtable = g_unk_7101a20c58 + 0x10; }
};

// A new object of the class `cls`, or null when it is not a CActorDef or cannot be made.
static inline UnkActorDefObject_l255ce8* CreateObject_l255ce8(UnkActorDefClass_l255ce8* cls) {
    if (!fn_710009d50c(reinterpret_cast<const CType*>(cls), CActorDef::refl_GetClass()) ||
        !cls->construct)
        return nullptr;
    void* object = GetDefaultAllocator()->Allocate(cls->size, 8, 5);
    if (!object)
        return nullptr;
    cls->construct(object);
    return static_cast<UnkActorDefObject_l255ce8*>(object);
}

// The class `registry` holds under `hash`, or null when there is none or it is not a class.
static inline UnkActorDefClass_l255ce8* FindClass_l255ce8(UnkVersionRegistry* registry, u64 hash) {
    auto* cls = reinterpret_cast<UnkActorDefClass_l255ce8*>(fn_71000a5118(registry, &hash));
    if (cls)
        cls = fn_710009d50c(reinterpret_cast<const CType*>(cls->vf_0x0()),
                            reinterpret_cast<const CType*>(fn_7100096100()))
                  ? cls
                  : nullptr;
    return cls;
}

UnkCounted_71011934b0* fn_7100255ce8(const base::global::CStrId& name, UnkKey_71011934b0* const* key,
                                     UnkActorDefObject_l255ce8* object) {
    const CFilePathStrId* path = reinterpret_cast<const CFilePathStrId*>(key);
    UnkActorDefFileId_l255ce8 fileId(reinterpret_cast<const CStrId&>(g_unk_71727b9530), *path);
    UnkScopedRntFile file(0x16, nullptr);
    bool opened;
    {
        UnkStrPair_0x10 s;
        fn_710008d2ec(&s, path);
        {
            CRntString mode("rb");
            opened = fn_710007c1ac(reinterpret_cast<UnkFileReader*>(&file), &s, &mode);
        }
        fn_710008d8e8(reinterpret_cast<UnkStrIdPathPair*>(&s));
    }
    UnkActorDefObject_l255ce8* result = nullptr;
    if (opened) {
        CRntFile_Seek(&file, 8, 0);
        CStrId id = name;
        const char* str;
        CRntFile_ReadCString(&file, &str);
        if (id == g_empty_str_id)
            id = CStrId(str, true);
        CRntFile_ReadCString(&file, &str);
        CStrId className(str, true);
        UnkActorDefClass_l255ce8* cls = FindClass_l255ce8(g_unk_7101d4c8d0, className.data->Key());
        UnkActorDefLoadRequest_l255ce8 request(id, &file);
        bool loaded = false;
        if (object) {
            loaded = fn_7100017390(reinterpret_cast<UnkRefCounted_2f7324*>(object), &request);
        } else if (cls) {
            object = CreateObject_l255ce8(cls);
            if (object)
                loaded = fn_71000171a0(object, reinterpret_cast<const char*>(&fileId), &request);
        }
        if (object && !loaded) {
            object->vf_0x28();
            object->vf_0x10();
        } else {
            result = object;
        }
    }
    return reinterpret_cast<UnkCounted_71011934b0*>(result);
}
