// Unit 2553 (CGameManager::CTunableGameManager): creates an entity from its class under `name` made unique: an
// actor when the class is a CCharClass, a plain entity otherwise; adds it to the manager's entity list when
// asked to.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_aca57c/UnkBufferString.h"
#include "base/UnkLinkedList.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkGameManager.h"
#include "game/UnkPtrListNode.h"
#include "game/UnkTU2553.h"
#include "reflected/CCharClass.h"
#include "types.h"

using base::global::CStrId;
using base::reflection::ReflectedObject;

struct UnkEntityState_ld77e38;
struct UnkEntity_ld77f54;
struct UnkSource_ld77f54;

void fn_7100de9c74(UnkGameManager* self, const char* name, base::global::CRntString* out);
char* fn_7100d7ce78(char* p0, char* p1, char* p2);
void fn_7100d77e38(UnkEntityState_ld77e38* self);
bool fn_7100d77f54(UnkEntity_ld77f54* self, const UnkSource_ld77f54* source);
char* fn_7100231e2c(char* p0);

// What an entity is created from: its name and its class.
struct UnkEntityInit_ldea8d0 : CStrId {
    void* char_class;  // 0x8

    UnkEntityInit_ldea8d0(const CStrId& name, void* cls) : CStrId(name), char_class(cls) {}
};

// The same for an actor, built out of line.
struct UnkActorInit_ldea8d0 : CStrId {
    void* char_class;  // 0x8
    bool field_0x10;
    bool field_0x11;

    UnkActorInit_ldea8d0(const CStrId& name, void* cls) : CStrId(BuiltOutOfLine()) {
        fn_7100d7ce78(reinterpret_cast<char*>(this), reinterpret_cast<char*>(const_cast<CStrId*>(&name)),
                      static_cast<char*>(cls));
    }
};

struct UnkEntity_ldea8d0 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30(UnkEntityInit_ldea8d0* init);
};

struct UnkEntityManager_ldea8d0 {
    u8 pad_0x0[0x2690];
    base::UnkLinkedList<UnkPtrListNode> entities;  // 0x2690

    void AddEntity(void* entity) {
        auto* node = static_cast<UnkPtrListNode*>(
            entities.allocator->Allocate(sizeof(UnkPtrListNode), 8, entities.flags));
        if (!node)
            return;
        node->value = entity;
        node->next = nullptr;
        entities.PushBackTailFirst(node);
    }
};

static inline bool IsCharClass(void* char_class) {
    return char_class && fn_710009d50c(static_cast<ReflectedObject*>(char_class)->refl_GetDynamicClass(),
                                       CCharClass::refl_GetClass());
}

void* fn_7100dea8d0(UnkGameManager* manager, const char* name, void* char_class, bool flag) {
    UnkBufferString<0x100, g_inline_string_256_allocator_vtable> unique;
    fn_7100de9c74(manager, name, unique.Str());
    UnkEntity_ldea8d0* entity;
    if (!IsCharClass(char_class)) {
        UnkEntityInit_ldea8d0 init(CStrId(*unique.Str(), true), char_class);
        entity = static_cast<UnkEntity_ldea8d0*>(AllocateObject(0x1b8, 5));
        fn_7100231e2c(reinterpret_cast<char*>(entity));
        if (entity) {
            entity->vf_0x18();
            entity->vf_0x30(&init);
        }
    } else {
        UnkActorInit_ldea8d0 init(CStrId(*unique.Str(), true), char_class);
        entity = static_cast<UnkEntity_ldea8d0*>(AllocateObject(0x3d8, 5));
        fn_7100d77e38(reinterpret_cast<UnkEntityState_ld77e38*>(entity));
        if (entity) {
            entity->vf_0x18();
            fn_7100d77f54(reinterpret_cast<UnkEntity_ld77f54*>(entity),
                          reinterpret_cast<const UnkSource_ld77f54*>(&init));
        }
    }
    if (flag)
        reinterpret_cast<UnkEntityManager_ldea8d0*>(manager)->AddEntity(entity);
    return entity;
}
