// Unit 50 (tools/tu_map.py): per-frame update of a rumble effect: three fading channels that notify a listener.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkFader_l072038;

struct UnkFaderListener_l072038 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void OnTimerEnd(UnkFader_l072038* fader, f32 value);
    virtual void OnChannel0(UnkFader_l072038* fader, f32 value);
    virtual void OnChannel1(UnkFader_l072038* fader, f32 value);
    virtual void OnChannel2(UnkFader_l072038* fader, f32 value);
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void OnAccumulate(UnkFader_l072038* fader);
};

struct UnkFaderChannel_l072038 {
    f32 current;
    f32 start;
    f32 target;
    f32 duration;
    f32 elapsed;

    f32 Advance(f32 dt) {
        f32 value = target;
        elapsed += dt;
        if (elapsed < duration) {
            f32 t = elapsed / duration;
            t = !(t >= 1.0f) ? t : 1.0f;
            value = start + t * (target - start);
        }
        current = value;
        return value;
    }
};

struct UnkFader_l072038 {
    UnkFaderChannel_l072038 channels[3];
    u8 pad_0x3c[0x1c];
    UnkFaderListener_l072038* listener;  // 0x58
    u8 pad_0x60[0x1c];
    f32 output[3];  // 0x7c
    u8 pad_0x88[4];
    f32 field_0x8c;
    u8 pad_0x90[4];
    f32 timer;  // 0x94
    f32 accum;
    bool active;  // 0x9c
    bool accumulating;
    u8 pad_0x9e[2];
    bool paused;  // 0xa0
    u8 pad_0xa1;
    bool notify_at_target;
    bool muted;
};

struct UnkRumbleEffectState_l073af8;

void fn_7100072038(UnkRumbleEffectState_l073af8* effect, f32 dt, void*) {
    UnkFader_l072038* self = reinterpret_cast<UnkFader_l072038*>(effect);
    if (!self->active || self->muted)
        return;

    if (self->accumulating && !self->paused) {
        self->accum += dt;
        if (self->listener != nullptr)
            self->listener->OnAccumulate(self);
    }

    if (self->timer >= 0.0f) {
        self->timer -= dt;
        if (self->timer <= 0.0f) {
            if (!self->muted && self->listener != nullptr)
                self->listener->OnTimerEnd(self, self->field_0x8c);
            self->accum = 0.0f;
            self->accumulating = false;
        }
    }

    UnkFaderChannel_l072038& first = self->channels[0];
    const f32 first_value = first.current, first_target = first.target;
    if (!(first_value - 1e-5f <= first_target && first_value + 1e-5f >= first_target)) {
        f32 value = first.Advance(dt);
        self->output[0] = value;
        if (!self->muted && self->listener != nullptr)
            self->listener->OnChannel0(self, value);
    } else if (self->notify_at_target && !self->muted && self->listener != nullptr) {
        self->listener->OnChannel0(self, self->output[0]);
    }

    UnkFaderChannel_l072038& second = self->channels[1];
    const f32 second_value = second.current, second_target = second.target;
    if (!(second_value - 1e-5f <= second_target && second_value + 1e-5f >= second_target)) {
        f32 value = second.Advance(dt);
        self->output[1] = value;
        if (!self->muted && self->listener != nullptr)
            self->listener->OnChannel1(self, value);
    }

    UnkFaderChannel_l072038& third = self->channels[2];
    const f32 third_value = third.current, third_target = third.target;
    if (!(third_value - 1e-5f <= third_target && third_value + 1e-5f >= third_target)) {
        f32 value = third.Advance(dt);
        self->output[2] = value;
        if (!self->muted && self->listener != nullptr)
            self->listener->OnChannel2(self, value);
    }
}
