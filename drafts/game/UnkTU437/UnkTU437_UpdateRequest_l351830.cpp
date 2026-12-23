// UnkTU437 unit (CAimComponent): the per-frame update with the frame time `dt`. Sends the pending aim
// action, fades the camera flag and releases the gun once the clock passes their limits, then turns the
// aim. Names and layouts are placeholders.
#include "game/ActionInsertRequest.h"
#include "game/CAnimationComponent.h"
#include "game/CGunComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkTU437.h"
#include "types.h"

struct UnkAimUpdate_l351830;

struct UnkAimTunable {
    u8 pad_0x0[0x98];
    f32 release_time;  // 0x98
};

struct UnkAbilityTunables_l351830 {
    u8 pad_0x0[0x3c];
    f32 field_0x3c;
};
extern UnkAbilityTunables_l351830 g_tunable_ability_component;

struct UnkAimTurnTunable_l351830 {
    u8 pad_0x0[0x7c];
    f32 max_angle;
};

struct UnkAimGun_l351830 {
    u8 pad_0x0[0x130];
    u8 field_0x130;
    u8 pad_0x131[0x50];
    u8 field_0x181;
    u8 pad_0x182[2];
    f32 release_time;  // 0x184
    u8 field_0x188;
};

struct UnkAimCamera_l351830 {
    u8 pad_0x0[0x233c];
    u32 field_0x233c;
};

struct UnkAimActor_l351830 {
    u8 pad_0x0[0x208];
    UnkAimCamera_l351830* camera;
    u8 pad_0x210[0x10];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x80];
    UnkAimGun_l351830* gun;  // 0x2a8
};

struct UnkAimUpdate_l351830 {
    u8 pad_0x0[0x30];
    UnkAimActor_l351830* actor;
    u8 pad_0x38[0x278];
    UnkAimTurnTunable_l351830* tunable;  // 0x2b0
    u8 pad_0x2b8[0x18];
    f32 angle;  // 0x2d0
    u8 pad_0x2d4[0x3b4];
    f32 clock;  // 0x688
    s32 field_0x68c;
    u8 pad_0x690[0x12];
    u8 pending;  // 0x6a2
};

struct UnkAimUpdate_b49;

ActionInsertRequest fn_7100346c38(UnkAimUpdate_l351830* self, u32* first, u32 mode, u32* second);
void fn_710034a7b4(UnkAimUpdate_b49* self, f32 value);
void fn_710034a170(UnkAimUpdate_l351830* self, f32 dt, u32 mode);

// The gun's own release time when it has one, else `fallback`.
inline f32 ReleaseTime(f32 fallback, const UnkAimGun_l351830* gun) {
    if (gun && gun->release_time > 0.0f)
        return gun->release_time;
    return fallback;
}

void fn_7100351830(UnkAimUpdate_l351830* self, f32 dt) {
    self->clock += dt;
    if (self->pending) {
        self->pending = 0;
        u32 first = 0;
        u32 second = 0;
        ActionInsertRequest request = fn_7100346c38(self, &first, 1, &second);
        UnkAnimationComponent* animation = self->actor->animation;
        if (!fn_710117ae38(animation, request.action, false)) {
            if (self->actor->gun && self->actor->gun->field_0x130)
                request.time = g_action_blend_time_zero;
            CAnimationComponent_SendActionRequestRecordToTrack(
                reinterpret_cast<UnkStruct_7101176ea8*>(animation),
                reinterpret_cast<const UnkRequest_7101176ea8*>(&request), 0xf4061ff25a2163d6ull);
        }
    }

    if (UnkAimCamera_l351830* camera = self->actor->camera) {
        if (self->clock >= g_tunable_ability_component.field_0x3c)
            camera->field_0x233c = 0;
    }

    const f32 limit = ReleaseTime(g_tunable_aim.release_time, self->actor->gun);
    UnkAimGun_l351830* gun = self->actor->gun;
    if (self->field_0x68c == 0 && gun && self->clock > limit && (gun->field_0x181 || gun->field_0x188))
        fn_710083ec2c(gun);

    fn_710034a7b4(reinterpret_cast<UnkAimUpdate_b49*>(self), -1.0f);
    f32 angle = dt * 6.2831855f + self->angle;
    self->angle = angle;
    f32 max = self->tunable->max_angle;
    if (angle > max)
        self->angle = max;
    fn_710034a170(self, dt, 0);
    fn_7100347540(reinterpret_cast<UnkAimUpdate_b49*>(self));
}
