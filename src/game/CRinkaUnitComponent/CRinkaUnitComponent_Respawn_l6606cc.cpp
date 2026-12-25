// CRinkaUnitComponent's unit (tools/tu_map.py unit 981): restarts the spawning loop effect. Clears +0x258, drops
// the actor control's old effect, creates the spawning loop effect at the actor's position and angles, enables it
// and hands it to the control; then caches the weak handle of the registered object's target (+0x260) and tells it
// the unit's kind.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "game/CAISmartObjectComponent.h"
#include "game/CAutclastChargeAttack.h"
#include "game/CFXComponent.h"
#include "game/CRinkaUnitComponent.h"
#include "game/UnkFxObject_ovb0041.h"
#include "game/UnkModelManager.h"
#include "game/UnkSwitchObject.h"
#include "game/UnkTU134.h"
#include "game/UnkTU2704.h"
#include "game/UnkTU285.h"
#include "game/UnkXformNode.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CFilePathStrId;

struct UnkRinkaUnitKind_ovb0090 {
    u8 pad_0x0[0x48];
    s32 kind;  // 0x48: 0, 1 or 2 picks the a, b or c effect
};

const CFilePathStrId* CRinkaUnitComponent_GetSpawningLoopFxPath(UnkRinkaUnitKind_ovb0090* self);

struct UnkRinkaEntry_ruc {
    u8 pad_0x0[0x30];
    u64 field_0x30;  // an effect name's hash
};

struct UnkRinkaControl_ovb0090;
struct UnkRinkaControl_ruc;

UnkWeakTarget* fn_7100406d54(UnkObj_7101129240* object);
void fn_710065dcd0(void* target, s32 kind);

struct UnkRinkaActor_l6606cc {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
    u8 pad_0x94[0x280 - 0x94];
    UnkRinkaControl_ovb0090* control;  // 0x280
};

struct UnkRinkaTarget_l6606cc {
    u8 pad_0x0[0x146b8];
    u32 field_0x146b8;
};

struct UnkRinkaUnit_l6606cc {
    u8 pad_0x0[0x30];
    UnkRinkaActor_l6606cc* actor;  // 0x30
    u8 pad_0x38[0x10];
    s32 kind;  // 0x48
    u8 pad_0x4c[4];
    u32 field_0x50;
    u8 pad_0x54[0x258 - 0x54];
    u32 field_0x258;
    u8 pad_0x25c[4];
    WeakHandle* field_0x260;
    void* field_0x268;
    UnkFxObject_ovb0041* fx;  // 0x270
};

static inline UnkModelManager* ModelManager() {
    if (!g_unk_71726b0cd8) {
        UnkModelManager* m = static_cast<UnkModelManager*>(AllocateObject(0x1e8, 0x3f));
        fn_71011a870c(m);
        g_unk_71726b0cd8 = m;
    }
    return g_unk_71726b0cd8;
}

void fn_71006606cc(UnkRinkaUnit_l6606cc* self) {
    self->field_0x258 = 0;
    if (self->actor->control) {
        fn_710114ffb8(reinterpret_cast<UnkRinkaControl_ruc*>(self->actor->control), g_unk_71726fd110[0]->field_0x30, false,
                      false);
        fn_710115596c(reinterpret_cast<UnkRinkaControl_ruc*>(self->actor->control), self->field_0x268);
        self->field_0x268 = nullptr;
        UnkModelManager* manager = ModelManager();
        self->fx = fn_71003b7db0(
            manager, CRinkaUnitComponent_GetSpawningLoopFxPath(reinterpret_cast<UnkRinkaUnitKind_ovb0090*>(self)), false, true);
        UnkFxObject_ovb0041* fx = self->fx;
        {
            base::math::Vector3 position = self->actor->xform.GetTranslation();
            fn_7100146d84(fx, &position);
        }
        {
            UnkRinkaActor_l6606cc* owner = self->actor;
            UnkFxObject_ovb0041* target = self->fx;
            base::math::Vector3 angle = owner->xform.GetAngle();
            fn_7100146d84(target, &angle);
        }
        fn_7100146dac(reinterpret_cast<UnkSwitchObject*>(self->fx), true);
        fn_7100208a40(&self->fx->field_0x28);
        CFXComponent_AddNamedEffect(self->actor->control, self->fx, &g_unk_71726fd110[1], nullptr, 0);
    }
    UnkSpawnRegistered_ovb0065* registered = fn_7100360044(self->actor);
    if (!registered)
        return;
    UnkObj_7101129240* object = fn_7101129b08(reinterpret_cast<UnkObj_7101129240*>(registered), false);
    if (!object)
        return;
    if (!fn_7100406d54(object))
        return;
    UnkWeakTarget* owner = fn_7100406d54(object);
    WeakHandle* handle = GetWeakHandle(owner);
    AssignRef(&self->field_0x260, handle);
    fn_710065dcd0(handle ? handle->target : nullptr, self->kind);
    WeakHandle* cached = self->field_0x260;
    u32 value = self->field_0x50;
    reinterpret_cast<UnkRinkaTarget_l6606cc*>(cached->target)->field_0x146b8 = value;
}
