// Unit 2553 (CGameManager::CTunableGameManager): after fn_7100dfee18, checks every listed component's actor
// (fn_7100232c68 for those fn_7100833f4c has nothing for), preloads the missile explosion effects into the
// model manager and sets a flag of the sound player.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAbilityEnergyWave.h"
#include "game/CWeaponMovement.h"
#include "game/UnkGameManager.h"
#include "game/UnkModelManager.h"
#include "game/UnkSphereEntry.h"
#include "game/UnkSphereList.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2739.h"
#include "game/UnkTU341.h"
#include "types.h"

using base::global::CFilePathStrId;

struct UnkActor_ldfef0c {
    u8 pad_0x0[0x1b5];
    bool field_0x1b5;
};

struct UnkComponent_ldfef0c {
    virtual const base::reflection::CType* GetClass() const;
    u8 pad_0x8[0x28];
    UnkActor_ldfef0c* owner;  // 0x30
};
static_assert(__builtin_offsetof(UnkComponent_ldfef0c, owner) == 0x30, "UnkComponent_ldfef0c layout");

struct UnkSoundPlayer_ldfef0c {
    u8 pad_0x0[0x1270];
    bool field_0x1270;
};

void* fn_7100833f4c(UnkActor_ldfef0c* actor);

// The model manager, made on first use.
static inline UnkModelManager* ModelManager() {
    UnkModelManager* m = g_unk_71726b0cd8;
    if (!m) {
        m = static_cast<UnkModelManager*>(AllocateObject(0x1e8, 0x3f));
        fn_71011a870c(m);
        g_unk_71726b0cd8 = m;
    }
    return m;
}

void fn_7100dfef0c(UnkGameManager* self) {
    fn_7100dfee18(self);

    UnkSphereList* list = fn_7100ac73b0();
    for (UnkSphereEntry **it = list->data, **end = it + list->count; it != end; ++it) {
        UnkComponent_ldfef0c* found = reinterpret_cast<UnkComponent_ldfef0c*>((*it)->object);
        UnkComponent_ldfef0c* component =
            fn_710009d50c(found->GetClass(), reinterpret_cast<const base::reflection::CType*>(fn_71010c23d0()))
                ? found
                : nullptr;
        UnkActor_ldfef0c* actor = component->owner;
        if (actor->field_0x1b5)
            continue;
        if (!fn_7100833f4c(actor))
            fn_7100232c68(actor);
    }

    CFilePathStrId missile("actors/weapons/missile/fx/explosion.bcptl", true);
    CFilePathStrId superMissile("actors/weapons/supermissile/fx/explosion.bcptl", true);
    CFilePathStrId iceMissile("actors/weapons/icemissile/fx/explosion.bcptl", true);
    CFilePathStrId lockOn("actors/weapons/lockonmissile/fx/lockon_explosion.bcptl", true);
    fn_71011aa898(ModelManager(), reinterpret_cast<u64*>(&missile));
    fn_71011aa898(ModelManager(), reinterpret_cast<u64*>(&superMissile));
    fn_71011aa898(ModelManager(), reinterpret_cast<u64*>(&iceMissile));
    fn_71011aa898(ModelManager(), reinterpret_cast<u64*>(&lockOn));
    static_cast<UnkSoundPlayer_ldfef0c*>(g_unk_71726af0b0)->field_0x1270 = true;
}
