// Unit 98: per-frame update of the sound controller: applies pending sound settings, steps its two fades
// (player volume and effect send), and stops the sound once faded out or played enough times.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTU2772.h"
#include "types.h"

class UnkSound98 {
public:
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual bool vf_0x28();  // ready to be driven
};

struct UnkAtkPlayerVolume98 {
    u8 pad_0x0[0xb0];
    f32 field_0xb0;  // volume
};

// A linear fade from `start` to `target` over `time` seconds.
struct UnkFade98 {
    f32 current;
    f32 start;
    f32 target;
    f32 time;
    f32 elapsed;

    bool Fading() const { return !(current - 1e-5f <= target && current + 1e-5f >= target); }

    f32 Step(f32 dt) {
        elapsed += dt;
        f32 value = target;
        if (elapsed < time) {
            f32 t = elapsed / time;
            t = !(t >= 1.0f) ? t : 1.0f;
            value = start + t * (target - start);
        }
        current = value;
        return value;
    }
};

struct UnkSoundUpdate98 {
    UnkFade98 field_0x0;   // volume
    UnkFade98 field_0x14;  // effect send
    UnkSound98** field_0x28;
    UnkAtkPlayerVolume98* field_0x30;
    UnkAtkPlayerVolume98* field_0x38;
    u8 pad_0x40[0x10];
    s32 field_0x50;  // plays before stopping
    s32 field_0x54;  // plays so far
    u32 field_0x58;
    f32 field_0x5c;
    f32 field_0x60;
    u8 pad_0x64[0xc];
    bool field_0x70;
    bool field_0x71;
    bool field_0x72;  // active
    u8 pad_0x73[4];
    bool field_0x77;
    bool field_0x78;  // the first player is in use
    bool field_0x79;  // stopped
    bool field_0x7a;  // stop once faded out

    UnkAtkPlayerVolume98* Player() const { return field_0x78 ? field_0x30 : field_0x38; }

    void Stop() {
        if (field_0x28 && *field_0x28)
            fn_710120d54c(*field_0x28, 2);
        UnkAtkPlayerVolume98* player = field_0x30;
        if (player || (player = field_0x38))
            fn_7101206630(reinterpret_cast<u8*>(player), 2);
        field_0x79 = true;
        field_0x7a = false;
    }
};
static_assert(__builtin_offsetof(UnkSoundUpdate98, field_0x7a) == 0x7a, "layout");

void fn_710120e624(void* sound, f32 value);
void fn_710120e62c(void* sound, u32 index, f32 value);

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_71000f38bc(UnkSoundUpdate98* self, f32 dt, bool rising) {
    if (!self->field_0x72 || self->field_0x79)
        return;
    if (self->field_0x77 && self->field_0x28 && *self->field_0x28) {
        fn_710120e5b8(*self->field_0x28, 1.0f);
        self->field_0x77 = false;
    }
    if (!self->field_0x28 || !*self->field_0x28 || !(*self->field_0x28)->vf_0x28())
        return;
    if (self->field_0x70) {
        if (*self->field_0x28)
            fn_710120e624(*self->field_0x28, self->field_0x60);
        self->field_0x70 = false;
    }
    if (self->field_0x71) {
        if (*self->field_0x28)
            fn_710120e62c(*self->field_0x28, self->field_0x58, self->field_0x5c);
        self->field_0x71 = false;
    }

    UnkFade98& volume = self->field_0x0;
    if (volume.Fading() &&
        (volume.target < volume.current || ((volume.target > volume.current) & rising))) {
        f32 value = volume.Step(dt);
        value = !(value < 0.0f) ? value : 0.0f;
        value = __builtin_isnan(value) ? 0.0f : value;
        if (self->field_0x78)
            self->field_0x30->field_0xb0 = value;
        else
            self->field_0x38->field_0xb0 = value;
    }
    if (self->field_0x7a && volume.target <= 0.0f && volume.current == 0.0f)
        self->Stop();

    UnkFade98& send = self->field_0x14;
    if (send.Fading()) {
        f32 value = send.Step(dt);
        if (*self->field_0x28) {
            fn_710120e660(reinterpret_cast<UnkEffect_b0184*>(*self->field_0x28), value, 0);
            if (*self->field_0x28) {
                fn_710120e660(reinterpret_cast<UnkEffect_b0184*>(*self->field_0x28), 0.0f, 1);
                if (*self->field_0x28) {
                    fn_710120e660(reinterpret_cast<UnkEffect_b0184*>(*self->field_0x28), 0.0f, 2);
                    if (*self->field_0x28)
                        fn_710120e658(reinterpret_cast<UnkEffect_b0184*>(*self->field_0x28),
                                      -self->field_0x14.current);
                }
            }
        }
    }

    if (self->field_0x50 > 0 && *self->field_0x28 && self->field_0x54 >= self->field_0x50)
        self->Stop();
}
