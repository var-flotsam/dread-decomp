// CHydrogigaPolypsAttack's unit (tools/tu_map.py unit 877): the update. After the base update, once started
// (+0x50) it sends the owner's animation (+0x220) three actions with mode 1; otherwise it advances its timer
// (+0x68) by `dt` and, when it reaches the settings' limit (+0xf0), fires one more polyp (fn_71005b5b04) while
// any are left (+0x6c) and restarts the timer, or sends the three actions.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s2/UnkSpitSend.h"
#include "game/UnkActor.h"
#include "types.h"

struct UnkHydrogigaAttack_b57a3;
void fn_71005b2d14(UnkHydrogigaAttack_b57a3* self, f32 dt);

struct UnkPolypsSettings_l5b55d4 {
    u8 pad_0x0[0xf0];
    f32 field_0xf0;
};

struct UnkPolypsAttack_l5b55d4 {
    u8 pad_0x0[0x8];
    UnkActor* owner;  // 0x8
    u8 pad_0x10[0x40];
    bool started;  // 0x50
    u8 pad_0x51[0xf];
    UnkPolypsSettings_l5b55d4* settings;  // 0x60
    f32 timer;                            // 0x68
    s32 remaining;                        // 0x6c
};

void fn_71005b5b04(UnkPolypsAttack_l5b55d4* self);

using base::reflection::UnkReflTypeIdArg;

// Sends `action` on the polyps track with mode 1 and the mask of all timeline layers, through the caller's
// slots.
static inline void SendAction(void* animation, u64 action, UnkReflTypeIdArg* mode, UnkReflTypeIdArg* mask) {
    mode->id = 1;
    mask->id = base::global::timeline::AllLayers().bits;
    CAnimationComponent_SendActionToTrack(animation, 0xf8d7c7585050c061, action, mode, &g_action_blend_time_default,
                                          &g_anim_time_ref_start, mask);
}

void fn_71005b55d4(UnkPolypsAttack_l5b55d4* self, f32 dt) {
    fn_71005b2d14(reinterpret_cast<UnkHydrogigaAttack_b57a3*>(self), dt);
    void* animation;
    switch (self->started) {
        // Declared before the first case label: no lifetime markers, so each keeps a slot of its own.
        UnkReflTypeIdArg startMode1, startMask1, startMode2, startMask2, startMode3, startMask3;
        UnkReflTypeIdArg endMode1, endMask1, endMode2, endMask2, endMode3, endMask3;
    default:
        animation = self->owner->field_0x220;
        if (!animation)
            return;
        SendAction(animation, 0xf4061ff25a2163d6, &startMode1, &startMask1);
        SendAction(animation, 0xbd794f4bf6d1d598, &startMode2, &startMask2);
        SendAction(animation, 0x853f6fad912026e1, &startMode3, &startMask3);
        return;
    case false:
        self->timer += dt;
        if (!(self->timer >= self->settings->field_0xf0))
            return;
        if (self->remaining != 0) {
            fn_71005b5b04(self);
            self->timer = 0.0f;
            return;
        }
        animation = self->owner->field_0x220;
        if (!animation)
            return;
        SendAction(animation, 0xf4061ff25a2163d6, &endMode1, &endMask1);
        SendAction(animation, 0xbd794f4bf6d1d598, &endMode2, &endMask2);
        SendAction(animation, 0x853f6fad912026e1, &endMode3, &endMask3);
        return;
    }
}
