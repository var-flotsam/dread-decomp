// CActorComponent's unit: looks up a reflected type by the id of the owner's name, and when it is
// a class derived from CActorComponent with an in-place constructor, creates one (allocation flags 5),
// constructs it and registers it with the owner.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/animation/CBlendSpaceResource.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkTU83.h"
#include "types.h"

using base::global::CStrId;
using base::reflection::CType;

extern char g_unk_717269fef8[] __attribute__((visibility("hidden")));

struct UnkNamed_l24f71c {
    u8 pad_0x0[0x10];
    CStrId name;  // 0x10
};

struct UnkNamedOwner {
    UnkNamed_l24f71c* named;
};

struct UnkNewComponent {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38(UnkNamedOwner* owner);
};

// As its caller (src/game/UnkTU341/UnkTU341_Actor_ovb0226.cpp) declares it; its views are cast to this file's.
struct UnkEntry_7100232160;
struct UnkEntryComponent_7100232160;

// Looks up the class with this name; null when there is no such type or it is not a class.
inline const CType* FindClass_l24f71c(const CStrId& name) {
    UnkVersionRegistry* registry = g_unk_7101d4c8d0;
    u64 id = name.data->Key();
    const CType* type = reinterpret_cast<const CType*>(fn_71000a5118(registry, &id));
    if (type &&
        fn_710009d50c(reinterpret_cast<const base::reflection::ReflectedObject*>(type)->refl_GetDynamicClass(),
                      fn_7100096100()))
        return type;
    return nullptr;
}

// Creates and starts a component of `type`; null when it is not a component class that can be built.
static inline UnkNewComponent* Create(const CType* type, UnkNamedOwner* owner) {
    fn_710024e3c8();
    if (!fn_710009d50c(type, reinterpret_cast<const CType*>(g_unk_717269fef8)) || !type->m_construct)
        return nullptr;
    void* p = GetDefaultAllocator()->Allocate(type->m_size, 8, 5);
    auto* component = static_cast<UnkNewComponent*>(p);
    if (p) {
        reinterpret_cast<void (*)(void*)>(type->m_construct)(p);
        component->vf_0x38(owner);
    }
    return component;
}

UnkEntryComponent_7100232160* fn_710024f71c(UnkEntry_7100232160** entry_owner) {
    UnkNamedOwner* self = reinterpret_cast<UnkNamedOwner*>(entry_owner);
    CStrId name(self->named->name);
    const CType* type = FindClass_l24f71c(name);
    if (!type)
        return nullptr;
    return reinterpret_cast<UnkEntryComponent_7100232160*>(Create(type, self));
}
