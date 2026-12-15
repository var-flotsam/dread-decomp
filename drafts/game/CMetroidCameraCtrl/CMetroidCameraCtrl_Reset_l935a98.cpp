// CMetroidCameraCtrl's unit (unit 1424): resets the camera's tuning to its defaults and puts its eye and
// target on the player: at the morph ball's position when the player is in morph ball, else at the
// player's camera point with the eye 28 units lower. Names and layouts are placeholders.
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2553.h"
#include "types.h"

struct UnkPlayer;

struct UnkCameraVec3_l935a98 {
    f32 x;
    f32 y;
    f32 z;
};

struct UnkCameraVec2_l935a98 {
    f32 x;
    f32 y;
};

// Two floats at a 4-aligned offset, copied as one 64-bit value.
struct UnkCameraPair_l935a98 {
    u64 bits;
} __attribute__((packed));

struct UnkPlayerMovement_l935a98 {
    void** vtable;

    const base::reflection::CClass* vf_0x0() {
        return reinterpret_cast<const base::reflection::CClass* (*)(UnkPlayerMovement_l935a98*)>(vtable[0])(this);
    }
};

struct UnkCameraPlayer_l935a98 {
    u8 pad_0x0[0x44];
    f32 pos_x;  // 0x44
    u8 pad_0x48[0xc];
    f32 pos_y;  // 0x54
    u8 pad_0x58[0xc];
    f32 pos_z;  // 0x64
    u8 pad_0x68[0x188];
    UnkPlayerMovement_l935a98* movement;  // 0x1f0
};
static_assert(__builtin_offsetof(UnkCameraPlayer_l935a98, movement) == 0x1f0, "layout");

struct UnkMetroidCameraCtrl_l935a98 {
    u8 pad_0x0[0x238];
    UnkCameraVec3_l935a98 eye;     // 0x238
    UnkCameraVec3_l935a98 target;  // 0x244
    u8 pad_0x250[0x90];
    UnkCameraVec2_l935a98 field_0x2e0;
    f32 field_0x2e8;
    UnkCameraPair_l935a98 field_0x2ec;
    UnkCameraPair_l935a98 field_0x2f4;
    bool field_0x2fc;
    bool field_0x2fd;
    u8 pad_0x2fe[0x2];
    u32 field_0x300;
};
static_assert(__builtin_offsetof(UnkMetroidCameraCtrl_l935a98, field_0x300) == 0x300, "layout");

void fn_7100935a98(UnkMetroidCameraCtrl_l935a98* self) {
    self->field_0x2e0 = UnkCameraVec2_l935a98{280.0f, 3.0f};
    self->field_0x2e8 = 3.0f;
    self->field_0x2ec.bits = 0x41a0000041a00000ull;
    self->field_0x2f4.bits = 0x3f8000003f800000ull;
    self->field_0x2fc = false;
    self->field_0x2fd = false;
    self->field_0x300 = 0;
    auto* player = reinterpret_cast<UnkCameraPlayer_l935a98*>(fn_7100dec788(g_unk_7101d47310));
    if (!player)
        return;
    UnkPlayerMovement_l935a98* movement = player->movement;
    if (movement && fn_710009d50c(movement->vf_0x0(), fn_710093b204())) {
        f32 x = player->pos_x;
        f32 y = player->pos_y;
        f32 z = player->pos_z;
        self->target.x = x;
        self->target.y = y;
        self->target.z = z;
        self->eye.x = x;
        self->eye.y = y;
        self->eye.z = z;
    } else {
        const UnkCameraVec3_l935a98* pos = reinterpret_cast<const UnkCameraVec3_l935a98*>(
            fn_7100d7c9f4(reinterpret_cast<UnkPlayer*>(player)));
        f32 x = pos->x;
        self->target.x = x;
        f32 y = pos->y;
        self->target.y = y;
        f32 z = pos->z;
        self->eye.x = x;
        f32 low = y - 28.0f;
        self->target.z = z;
        self->eye.z = z;
        self->eye.y = low;
        self->target.y = low;
    }
    self->eye.z = 0.0f;
    self->target.z = 0.0f;
}
