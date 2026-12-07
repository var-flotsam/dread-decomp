// Unit 50: per-frame update of a three-channel fader that notifies a listener.
// Names and layouts are placeholders.
#include "types.h"

struct UnkFader;

struct UnkFaderListener {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void OnTimerEnd(UnkFader* fader, f32 value);
    virtual void OnChannel0(UnkFader* fader, f32 value);
    virtual void OnChannel1(UnkFader* fader, f32 value);
    virtual void OnChannel2(UnkFader* fader, f32 value);
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void OnAccumulate(UnkFader* fader);
};

struct UnkFaderChannel {
    f32 current;
    f32 start;
    f32 target;
    f32 duration;
    f32 elapsed;

    bool IsAtTarget() const {
        f32 low = current - 1e-5f;
        f32 high = current + 1e-5f;
        return high >= target && low <= target;
    }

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

struct UnkFader {
    UnkFaderChannel channels[3];
    u8 pad_0x3c[0x1c];
    UnkFaderListener* listener;
    u8 pad_0x60[0x1c];
    f32 output[3];
    u8 pad_0x88[4];
    f32 field_0x8c;
    u8 pad_0x90[4];
    f32 timer;
    f32 accum;
    bool active;
    bool accumulating;
    u8 pad_0x9e[2];
    bool paused;
    u8 pad_0xa1;
    bool notifyAtTarget;
    bool muted;
};

void fn_7100072038(UnkFader* self, f32 dt) {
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

    if (!self->channels[0].IsAtTarget()) {
        f32 value = self->channels[0].Advance(dt);
        self->output[0] = value;
        if (!self->muted && self->listener != nullptr)
            self->listener->OnChannel0(self, value);
    } else if (self->notifyAtTarget && !self->muted && self->listener != nullptr) {
        self->listener->OnChannel0(self, self->output[0]);
    }

    if (!self->channels[1].IsAtTarget()) {
        f32 value = self->channels[1].Advance(dt);
        self->output[1] = value;
        if (!self->muted && self->listener != nullptr)
            self->listener->OnChannel1(self, value);
    }

    if (!self->channels[2].IsAtTarget()) {
        f32 value = self->channels[2].Advance(dt);
        self->output[2] = value;
        if (!self->muted && self->listener != nullptr)
            self->listener->OnChannel2(self, value);
    }
}
