// CCharClassSetEmmyDoorNearSamusVisibilityEvent unit (tools/tu_map.py, unit 1849): hands the actor's position
// and the third column of its matrix to the E.M.M.I. registry (fn_7100daeb50) with the event's kind (+0xc), as
// src/game/CEmmyGrabSamusAttack/CEmmyGrabSamusAttack_Send_b58.cpp does.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "game/CAIManager/CTunableAIManager.h"
#include "game/CAbilityEnergyWave.h"
#include "game/UnkActor.h"
#include "game/UnkGrabVec_b58a3.h"
#include "types.h"

struct UnkEmmyRegistry_b55;

static inline const UnkGrabVec_b58a3* Addr_A5_b73(const UnkGrabVec_b58a3& v) {
    return &v;
}

static inline UnkGrabVec_b58a3 Dir_A5_b73(const base::math::Matrix44& m) {
    return {m.m[2], m.m[6], m.m[10]};
}

static inline UnkGrabVec_b58a3 Pos_A5_b73(const UnkActor* a) {
    return {a->field_0x44, a->field_0x54, a->field_0x64};
}

struct UnkEmmyDoorEvent_A5_b73 {
    u8 pad_0x0[0xc];
    u8 kind;
};

void CCharClassSetEmmyDoorNearSamusVisibilityEvent_SubmitVisibilityAtActorPosition(UnkEmmyDoorEvent_A5_b73* self, UnkActor** actor) {
    UnkActor* a = *actor;
    if (!a)
        return;
    fn_7100daeb50(g_unk_71726af0a8, self->kind, Addr_A5_b73(Pos_A5_b73(a)),
                  Addr_A5_b73(Dir_A5_b73(fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(a->field_0x38)))));
}
