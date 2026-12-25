// CNailuggerAcidBallMovementComponent: fn_7100626c90 sets up a damage request (fn_71008c1538) with the
// tunable value at +0x41c of g_tunable_char_class_attack_component and copies a unit-static id into the request's id at
// +0xb8, like fn_71006238ec (CNailongThornMovementComponent_2.cpp).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/CCharClassAttackComponent.h"
#include "game/UnkTU1370.h"
#include "types.h"

using base::global::CStrId;

struct UnkRequest;

struct UnkNailuggerAcidBallRequest {
    u8 pad_0x0[0xb8];
    CStrId id;  // 0xb8
};

extern CStrId g_unk_71726f8838 __attribute__((visibility("hidden")));

struct UnkNailuggerAcidBallTunable_7100626c90 {
    u8 pad_0x0[0x41c];
    f32 field_0x41c;  // 0x41c
};

void CNailuggerAcidBallMovementComponent_FillSpitDamageRequest(void* self, UnkNailuggerAcidBallRequest* request) {
    fn_71008c1538(reinterpret_cast<UnkRequest*>(request),
                  reinterpret_cast<const UnkNailuggerAcidBallTunable_7100626c90&>(g_tunable_char_class_attack_component).field_0x41c);
    request->id = g_unk_71726f8838;
}
