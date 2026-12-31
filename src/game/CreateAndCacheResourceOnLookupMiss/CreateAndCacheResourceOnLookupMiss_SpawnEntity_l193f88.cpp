// Unit 2729: creates an entity from a character class (or takes one from the sub-area cache), runs the
// character class components' on-create functions and the spawn flags' steps.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "base/global/CRntFile.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflObjectRead.h"
#include "game/CBombGun.h"
#include "game/CScenario.h"
#include "game/ComponentFunction.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkSubAreaGuiCache.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2668.h"
#include "game/UnkTU2729.h"
#include "game/UnkTU2734.h"
#include "game/UnkTU341.h"
#include "game/UnkTU56.h"
#include "reflected/CCharClassComponent.h"
#include "reflected/CEntity.h"
#include "types.h"

using base::global::CRntString;
using base::math::Vector3;
using base::reflection::CType;

struct UnkObjectSet;
struct UnkSetObject;

struct UnkTypedObject {
    const CType* type;
    void* object;
};

bool fn_71000edda0(const base::global::CRntFile* source, const UnkTypedObject* object, u32 mode, u32 flags,
                   const UnkParseCallbacks* callbacks);
extern UnkParseCallbacks g_unk_7172a0ba80 __attribute__((visibility("hidden")));
void* fn_710119db5c(UnkSubAreaGuiCache* cache, const base::UnkStrIdMember* id);
void fn_7100dea774(UnkGameManager* manager, void* object);
struct UnkActor_7100232160;
void fn_71002337c4(UnkActor_7100232160* self, bool flag);

struct UnkEntityComponentSlot {
    u8 pad_0x0[0x10];
    CActorComponentDef* component;  // 0x10
};

struct UnkSpawnedEntity {
    virtual const CType* vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60();
    virtual void vf_0x68();
    virtual void vf_0x70();
    virtual void vf_0x78();
    virtual void vf_0x80();
    virtual void vf_0x88();
    virtual void vf_0x90();
    virtual void vf_0x98();
    virtual void vf_0xa0();
    virtual void vf_0xa8();
    virtual void vf_0xb0();
    virtual void vf_0xb8();
    virtual void vf_0xc0();
    virtual void vf_0xc8();
    virtual void vf_0xd0(const Vector3* value, bool flag);
    virtual void vf_0xd8(const Vector3* value, bool flag);

    u8 pad_0x8[0x98 - 0x8];
    base::UnkStrIdMember id;  // 0x98
    UnkEntityComponentSlot** components;  // 0xa0
    u8 pad_0xa8[0xb0 - 0xa8];
    u32 component_count;  // 0xb0
    u8 pad_0xb4[0x1b0 - 0xb4];
    bool field_0x1b0;
    u8 pad_0x1b1[3];
    bool field_0x1b4;
    u8 pad_0x1b5[0x3d0 - 0x1b5];
    bool field_0x3d0;
};

static inline UnkSubAreaGuiCache* Cache() {
    if (!g_unk_71727254f8) {
        auto* cache = static_cast<UnkSubAreaGuiCache*>(AllocateObject(0x48, 0x3f));
        fn_710119d484(cache);
        g_unk_71727254f8 = cache;
    }
    return g_unk_71727254f8;
}

// The string of an id, counting the read.
static inline const CRntString& StringOf(const base::global::CStrId& id) {
    ++id.data->reads;
    return id.data->String();
}

// Whether `string` is the one `wanted` holds, by key.
static inline bool Matches(const CRntString& wanted, const CRntString& string) {
    const s64 key = wanted.key;
    return string.key == key;
}

// Sends the on-create functions of the entity's character class components.
static void SendCreateFunctions(UnkSpawnedEntity* entity) {
    char text[0x200];
    for (s32 i = entity->component_count - 1; i >= 0; --i) {
        CActorComponentDef* def = entity->components[static_cast<u32>(i)]->component;
        if (!def)
            continue;
        if (!fn_710009d50c(def->refl_GetDynamicClass(), CCharClassComponent::refl_GetClass()))
            continue;
        auto* component = static_cast<CCharClassComponent*>(def);
        for (ComponentFunction *it = component->functions.data, *end = it + component->functions.count; it != end;) {
            ComponentFunction& function = *it++;
            if (function.not_on_create)
                continue;
            ComponentMessage& message = function.message;
            void* stream = &message.stream;
            CRntFile_Seek(&message.stream, function.stream_start, 0);
            fn_7100233a38(entity, &message);
            if (message.stream.position < message.stream.size &&
                Matches(StringOf(GameManagerIdTable().field_0x2058), StringOf(message.function)))
                CRntFile_ReadFormat(static_cast<base::global::CRntFile*>(stream), "s", text);
        }
    }
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void* fn_7101193f88(UnkActorDefFactory* factory, const CRntString* name, void* char_class,
                    const UnkSpawnFlags_le0014c& flags, void* extra) {
    if (!char_class)
        return char_class;
    UnkSpawnedEntity* entity = nullptr;
    auto* object = static_cast<UnkSpawnedEntity*>(char_class);
    bool cached = false;
    if (flags.bits & 0x10) {
        if (fn_710119daa0(reinterpret_cast<UnkObjectSet*>(Cache()),
                          reinterpret_cast<UnkSetObject* const*>(&object->id))) {
            entity = static_cast<UnkSpawnedEntity*>(fn_710119db5c(Cache(), &object->id));
            cached = true;
        }
    }
    if (!cached) {
        entity = static_cast<UnkSpawnedEntity*>(
            fn_7100dea8d0(g_unk_7101d47310, name->data ? name->data : g_empty_text, char_class, false));
        fn_71002337c4(reinterpret_cast<UnkActor_7100232160*>(entity), (flags.bits >> 6) & 1);
        fn_71002324f0(entity);
        SendCreateFunctions(entity);
        if (flags.bits & 4)
            fn_71002325f8(entity);
        if (flags.bits & 8)
            fn_710023272c(entity);
    }
    if (!entity) {
        fn_710109d0a0();
        return entity;
    }
    if (extra) {
        UnkTypedObject typed = {entity->vf_0x0(), entity};
        fn_71000edda0(static_cast<const base::global::CRntFile*>(extra), &typed, 5, 2, &g_unk_7172a0ba80);
        entity->vf_0x48();
    }
    if (flags.bits & 2)
        fn_7100dea774(g_unk_7101d47310, entity);
    if (flags.bits & 0x100)
        fn_7100232864(reinterpret_cast<UnkEntityState*>(entity), false);
    {
        Vector3 zero(0, 0, 0);
        entity->vf_0xd0(&zero, true);
    }
    {
        Vector3 zero(0, 0, 0);
        entity->vf_0xd8(&zero, true);
    }
    if (!(flags.bits & 0x80)) {
        if (!entity->field_0x1b0 && entity->field_0x1b4)
            fn_7100233910(reinterpret_cast<UnkActor_7100233910*>(entity), true);
    } else if (UnkGameManagerSub_0x608* points = g_unk_7101d47310->field_0x608) {
        fn_71011a2770(points, entity);
    }
    if (fn_710009d50c(entity->vf_0x0(), CEntity::refl_GetClass()))
        entity->field_0x3d0 = (flags.bits >> 5) & 1;
    fn_710109d0a0();
    return entity;
}
