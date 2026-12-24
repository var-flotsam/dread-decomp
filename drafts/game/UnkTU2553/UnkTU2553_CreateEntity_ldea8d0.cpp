// Unit 2553 (CGameManager::CTunableGameManager): creates an entity named `name` (made unique) from a character
// class: one kind of entity when the class is a CCharClass, another otherwise; optionally registers it in the
// manager's entity list. Inferred names, layouts and comments are unchecked unless marked.
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkGameManager.h"
#include "game/UnkPtrList.h"
#include "game/UnkTU2553.h"
#include "reflected/CCharClass.h"
#include "types.h"
#include "../../../src/game_aca57c/UnkBufferString.h"

using base::global::CRntString;
using base::global::CStrId;
using base::reflection::ReflectedObject;

void fn_7100de9c74(UnkGameManager* self, const char* name, CRntString* out);
char* fn_7100d7ce78(char* p0, char* p1, char* p2);

// What the entity is created from: the unique name's id and the class.
struct UnkSpawnRef_ldea8d0 : CStrId {
    ReflectedObject* char_class;
    void* field_0x10;

    UnkSpawnRef_ldea8d0(const CStrId& name, ReflectedObject* cls) : CStrId(name), char_class(cls) {}
    // Built by fn_7100d7ce78 from the name and the class.
    UnkSpawnRef_ldea8d0(const CStrId& name, ReflectedObject* cls, int) : CStrId(BuiltOutOfLine()) {
        fn_7100d7ce78(reinterpret_cast<char*>(this), reinterpret_cast<char*>(const_cast<CStrId*>(&name)),
                      reinterpret_cast<char*>(cls));
    }
};

struct UnkEntityA_ldea8d0 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
};

struct UnkEntityB_ldea8d0 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30(UnkSpawnRef_ldea8d0* ref);
};

void fn_7100d77e38(UnkEntityA_ldea8d0* self);
bool fn_7100d77f54(UnkEntityA_ldea8d0* self, const UnkSpawnRef_ldea8d0* ref);
char* fn_7100231e2c(char* p0);

struct UnkEntityManager_ldea8d0 {
    u8 pad_0x0[0x2688];
    UnkPtrList entities;  // 0x2688
};

void* fn_7100dea8d0(UnkGameManager* manager, const char* name, ReflectedObject* char_class, bool flag) {
    UnkBufferString<0x100, g_inline_string_256_allocator_vtable> unique;
    fn_7100de9c74(manager, name, unique.Str());
    void* entity;
    if (char_class && fn_710009d50c(char_class->refl_GetDynamicClass(), CCharClass::refl_GetClass())) {
        UnkSpawnRef_ldea8d0 ref(CStrId(*unique.Str(), true), char_class, 0);
        auto* object = static_cast<UnkEntityA_ldea8d0*>(AllocateObject(0x3d8, 5));
        fn_7100d77e38(object);
        if (object) {
            object->vf_0x18();
            fn_7100d77f54(object, &ref);
        }
        entity = object;
    } else {
        UnkSpawnRef_ldea8d0 ref(CStrId(*unique.Str(), true), char_class);
        auto* object = static_cast<UnkEntityB_ldea8d0*>(AllocateObject(0x1b8, 5));
        fn_7100231e2c(reinterpret_cast<char*>(object));
        if (object) {
            object->vf_0x18();
            object->vf_0x30(&ref);
        }
        entity = object;
    }
    if (flag)
        reinterpret_cast<UnkEntityManager_ldea8d0*>(manager)->entities.PushBack(entity);
    return entity;
}
