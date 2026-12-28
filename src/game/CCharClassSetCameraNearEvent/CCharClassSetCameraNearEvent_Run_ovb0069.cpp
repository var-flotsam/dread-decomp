// CCharClassSetCameraNearEvent's unit (tools/tu_map.py): the event's run: with the game manager's
// camera (fn_7100defcec), unless the actor's facing (its matrix's +0x8, fn_710002614c on its transform
// at +0x38) rules it out for the event's side (+0x18: 1 only when facing left, 2 only when facing
// right), the camera gets the event's id (+0x10) and near value (+0xc) (fn_71010e4a78).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "game/CCameraComponent.h"
#include "game/UnkGameManager.h"
#include "types.h"

struct UnkSetCameraNearEvent_ovb0069 {
    u8 pad_0x0[0xc];
    f32 fValue;    // 0xc
    u8 sId[0x8];   // 0x10
    s32 side;      // 0x18
};

struct UnkCameraNearActor_ovb0069 {
    u8 pad_0x0[0x38];
    base::math::Matrix44 transform;  // 0x38
};


void CCharClassSetCameraNearEvent_ApplyToCameraIfDirMatches(UnkSetCameraNearEvent_ovb0069* self, UnkCameraNearActor_ovb0069** actor) {
    CCameraComponent* camera = fn_7100defcec(g_unk_7101d47310);
    if (!camera)
        return;
    if (UnkCameraNearActor_ovb0069* a = *actor) {
        switch (self->side) {
        case 1:
            if (!(fn_710002614c(&a->transform).m[2] < 0.0f))
                return;
            break;
        case 2:
            if (!(fn_710002614c(&a->transform).m[2] > 0.0f))
                return;
            break;
        }
    }
    fn_71010e4a78(camera, self->sId, self->fValue);
}
