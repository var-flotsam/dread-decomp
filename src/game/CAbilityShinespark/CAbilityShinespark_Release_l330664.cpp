// CAbilityShinespark's unit (tools/tu_map.py): unlinks the listener at +0x3b8 and drops the weak handle at
// +0x3d0, sends the actor the id table's +0x1d78 id when it can play it, then, when the weak handle at +0x468
// points at a collision component, passes its owner's object (fn_710030a820) to fn_71007ebd0c and drops
// that handle too.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s2/UnkSpitSend.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAbilityGhostAura.h"
#include "game/UnkDoorLifeOwner_b56.h"
#include "game/UnkGameManagerIdTable.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkDoorLifeShield_b56;
void fn_71007ebd0c(UnkDoorLifeShield_b56* shield);

struct UnkIdHolder_l330664 {
    u8 pad_0x0[0x30];
    u64 id;
};

struct UnkShinesparkActor_l330664 {
    u8 pad_0x0[0x210];
    void* field_0x210;
    u8 pad_0x218[0x8];
    void* field_0x220;
};

struct UnkShinesparkLink_l330664 {
    u8 pad_0x0[0x30];
    UnkShinesparkActor_l330664* actor;
};

struct UnkShinesparkCollision_l330664 {
    u8 pad_0x0[0x30];
    UnkDoorLifeOwner_b56* owner;
};

struct UnkShinespark_l330664 {
    u8 pad_0x0[0xc0];
    UnkShinesparkLink_l330664* link;
    u8 pad_0xc8[0x3b8 - 0xc8];
    u8 field_0x3b8[0x18];
    WeakHandle* field_0x3d0;
    u8 pad_0x3d8[0x468 - 0x3d8];
    WeakHandle* field_0x468;
};

struct UnkShinesparkHolder_l330664 {
    u8 pad_0x0[0x10];
    base::reflection::ReflectedObject* component;
};

static inline UnkShinesparkCollision_l330664* AsCollision_l330664(UnkWeakTarget* target) {
    base::reflection::ReflectedObject* obj = reinterpret_cast<UnkShinesparkHolder_l330664*>(target)->component;
    if (fn_710009d50c(obj->refl_GetDynamicClass(), fn_710085fc44()))
        return reinterpret_cast<UnkShinesparkCollision_l330664*>(obj);
    return nullptr;
}

void fn_7100330664(UnkShinespark_l330664* self) {
    if (WeakHandle* handle = self->field_0x3d0) {
        if (UnkWeakTarget* target = handle->target)
            fn_710117b3f0(target, self->field_0x3b8);
        ResetRef(&self->field_0x3d0);
    }
    UnkShinesparkActor_l330664* actor = self->link->actor;
    if (actor->field_0x210)
        UnkSpitSend(actor->field_0x220, reinterpret_cast<UnkIdHolder_l330664*>(GameManagerIdTable().field_0x1d78.data)->id,
                    0xf4061ff25a2163d6);
    if (WeakHandle* handle = self->field_0x468) {
        if (UnkWeakTarget* target = handle->target)
            fn_71007ebd0c(fn_710030a820(AsCollision_l330664(target)->owner));
        ResetRef(&self->field_0x468);
    }
}
