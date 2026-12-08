// Unit 2553 (CGameManager::CTunableGameManager): returns the game manager's second entity, creating it from its
// character class first (turned a quarter turn and switched off) when the weak reference to it is empty.
// Names and layouts are placeholders.
#include "base/core/CAsset.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/global/StringPool.h"
#include "base/math/Vector3.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkSpawnDefRef_b52.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2729.h"
#include "game/UnkTU341.h"
#include "game/UnkTU344.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;

struct UnkActorParts_b52;
void fn_71002328dc(UnkActorParts_b52* self);

// The creation flags fn_7101193f88 takes.
struct alignas(8) UnkSpawnFlags_le0014c {
    u32 bits;
};

// Creates an entity named `name` from the character class `char_class`.
void* fn_7101193f88(UnkActorDefFactory* factory, const CRntString* name, void* char_class,
                    const UnkSpawnFlags_le0014c& flags, void* extra);

// The entity created: its flags, a byte set before it is placed, and the call that sets its rotation.
struct UnkSecondEntity_le003ac {
    virtual void vf_0x0();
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
    virtual void vf_0xd0();
    virtual void vf_0xd8(const base::math::Vector3* rotation, bool flag);

    u8 pad_0x8[0x378 - 0x8];
    u32 flags;  // 0x378
    u8 pad_0x37c[0x3a4 - 0x37c];
    bool field_0x3a4;
};

struct UnkSecondEntityHolder_le003ac {
    u8 pad_0x0[0x29a0];
    WeakHandle* second_entity;  // 0x29a0
};

struct UnkReflObject_le003ac {
    virtual const base::reflection::CClass* GetClass();
};

// `obj` when it is of the class `Getter` returns (or derives from it), null otherwise.
template <const base::reflection::CClass* (*Getter)()>
static inline void* CastTo_le003ac(void* obj) {
    if (!obj)
        return nullptr;
    return fn_710009d50c(
               reinterpret_cast<const base::reflection::CType*>(static_cast<UnkReflObject_le003ac*>(obj)->GetClass()),
               reinterpret_cast<const base::reflection::CType*>(Getter()))
               ? obj
               : nullptr;
}

// The id's string, counting the read.
static inline const CRntString& IdString_le003ac(const CStrId& id) {
    ++id.data->reads;
    return id.data->string;
}

void* fn_7100e003ac(void* manager) {
    auto* self = static_cast<UnkSecondEntityHolder_le003ac*>(manager);
    UnkWeakTarget* existing = self->second_entity ? self->second_entity->target : nullptr;
    if (existing)
        return existing;

    UnkSpawnDefRef_b52 def = fn_71011938bc(
        g_unk_71726a0220, &base::reflection::refl_GetStrIdTable<0x7100031894>().ids[0x314], &g_empty_file_path_id);
    UnkActorDefFactory* factory = g_unk_71726a0220;
    const CRntString& name = IdString_le003ac(base::reflection::refl_GetStrIdTable<0x7100031894>().ids[0x314]);
    void* char_class = CastTo_le003ac<fn_71011abbd4>(def.ptr);
    UnkSpawnFlags_le0014c flags = {g_unk_7172a0ba4c};
    auto* entity = static_cast<UnkSecondEntity_le003ac*>(
        CastTo_le003ac<fn_7100d70c20>(fn_7101193f88(factory, &name, char_class, flags, nullptr)));
    entity->flags |= 8;
    entity->field_0x3a4 = true;
    base::math::Vector3 rotation(0.0f, 1.5707964f, 0.0f);
    entity->vf_0xd8(&rotation, true);
    fn_7100232864(reinterpret_cast<UnkEntityState*>(entity), false);
    fn_71002328dc(reinterpret_cast<UnkActorParts_b52*>(entity));
    AssignRef(&self->second_entity, fn_7100d78378(reinterpret_cast<UnkWeakTarget*>(entity)));
    return entity;
}
