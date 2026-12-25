// CMetroidCameraCtrl unit (tools/tu_map.py unit 1424): resets the camera's tuning and puts its eye and target on the
// player (morph ball position, else the player's camera point with the eye and target lowered).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/Vector3.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2553.h"
#include "types.h"

struct UnkCameraPlayer_l935a98 {
    u8 pad_0x0[0x44];
    f32 field_0x44;
    u8 pad_0x48[0xc];
    f32 field_0x54;
    u8 pad_0x58[0xc];
    f32 field_0x64;
    u8 pad_0x68[0x188];
    base::reflection::ReflectedObject* field_0x1f0;
};
static_assert(__builtin_offsetof(UnkCameraPlayer_l935a98, field_0x1f0) == 0x1f0, "layout");

struct UnkMetroidCameraCtrl_l935a98 {
    u8 pad_0x0[0x238];
    base::math::Vector3 eye;     // 0x238
    base::math::Vector3 target;  // 0x244
    u8 pad_0x250[0x90];
    base::math::CVector3D field_0x2e0;
    base::math::CVector2D field_0x2ec;
    base::math::CVector2D field_0x2f4;
    bool field_0x2fc;
    bool field_0x2fd;
    u8 pad_0x2fe[0x2];
    u32 field_0x300;
};
static_assert(__builtin_offsetof(UnkMetroidCameraCtrl_l935a98, field_0x300) == 0x300, "layout");

// CLEANUP(steering): barrier: keeps the store of +0x2e8 from being paired with +0x2ec
void fn_7100935a98(UnkMetroidCameraCtrl_l935a98* self) {
    self->field_0x2e0 = base::math::CVector3D{280.0f, 3.0f, 3.0f};
    // Keeps the third float's store apart from the pairs that follow.
    asm("" ::: "memory");
    self->field_0x2ec = base::math::CVector2D{20.0f, 20.0f};
    self->field_0x2f4 = base::math::CVector2D{1.0f, 1.0f};
    self->field_0x2fc = false;
    self->field_0x2fd = false;
    self->field_0x300 = 0;
    auto* player = reinterpret_cast<UnkCameraPlayer_l935a98*>(fn_7100dec788(g_unk_7101d47310));
    if (!player)
        return;
    base::reflection::ReflectedObject* movement = player->field_0x1f0;
    if (movement && fn_710009d50c(movement->refl_GetDynamicClass(), fn_710093b204())) {
        const base::math::Vector3 pos(player->field_0x44, player->field_0x54, player->field_0x64);
        self->eye = self->target = pos;
    } else {
        self->target = *reinterpret_cast<const base::math::Vector3*>(
            fn_7100d7c9f4(reinterpret_cast<UnkPlayer*>(player)));
        self->eye = self->target;
        self->target.y = self->eye.y = self->eye.y - 28.0f;
    }
    self->eye.z = 0.0f;
    self->target.z = 0.0f;
}
