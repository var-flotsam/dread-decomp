// build-flags: debug-info
// Unit 101 (no reflected class): updates a playing sound for `dt` seconds: its delay and its stop, the fades of its
// volume, pitch, pan and filter, how loud it is at the listener, and its end.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVectorOps.h"
#include "base/snd/UnkSoundSystemATK.h"
#include "base/snd/UnkSoundVoice2.h"
#include "game/SoundListener.h"
#include "game/UnkTU99.h"
#include "types.h"

using base::math::CVector3D;
using base::snd::UnkSoundSystemATK;

struct UnkSoundVoice_b56;
struct UnkSoundVoiceRef;
struct UnkSoundVoiceRef_b56;
void fn_71000ff768(UnkSoundSystemATK* self, UnkSoundVoice_b56* voice, f32 time);
struct UnkSound;
struct UnkListener_7100105d34;
struct UnkInterp_7100105d34;
void fn_71000ff8c4(void* self, UnkSound* voice, f32 time);
void fn_71000ffb3c(UnkListener_7100105d34* self, UnkInterp_7100105d34* voice, f32 value);
void fn_71000ffbb0(UnkSoundSystemATK* self, UnkSoundVoiceRef* voice, f32 value);
void fn_71000ffc24(UnkSoundSystemATK* self, UnkSoundVoiceRef* voice, f32 value);
f32 fn_7100105074(UnkSoundVoice_b56* voice, const f32* listener);

// Two values this near count as equal: a fade between them is over.
static constexpr f32 kNear = 0.00001f;

template <typename T>
static inline bool IsNear(T to, T value) {
    return (f32(value) - kNear <= f32(to)) & (f32(value) + kNear >= f32(to));
}

static inline f32 AtMostOne(f32 v) {
    return v >= 1.0f ? 1.0f : v;
}

// A value on its way from one level to another.
template <typename T>
struct UnkFade_l1051f4 {
    T value;
    T from;        // 0x4
    T to;          // 0x8
    f32 duration;  // 0xc
    f32 elapsed;   // 0x10

    bool IsDone() const { return IsNear(to, value); }

    void Start(T target, f32 time) {
        duration = time;
        elapsed = 0.0f;
        from = value;
        to = target;
    }

    // The same from the value a fade under way has now.
    void Retarget(T target, f32 time) {
        from = value;
        to = target;
        duration = time;
        elapsed = 0.0f;
    }

    // Moves on by `dt` and gives the new value.
    T Update(f32 dt) {
        elapsed += dt;
        if (elapsed < duration) {
            f32 t = AtMostOne(elapsed / duration);
            value = T(from + t * (to - from));
        } else {
            value = to;
        }
        return value;
    }
};

struct UnkVoice_l1051f4 {
    UnkFade_l1051f4<f32> fade;
    UnkFade_l1051f4<f32> level;      // 0x14: the volume at the listener
    UnkFade_l1051f4<f32> occlusion;  // 0x28
    UnkFade_l1051f4<f32> pitch;      // 0x3c
    UnkFade_l1051f4<f32> pan;        // 0x50
    UnkFade_l1051f4<s32> filter;     // 0x64
    UnkSoundSystemATK* owner;        // 0x78
    SoundListener* listener;         // 0x80
    u8 pad_0x88[0x98 - 0x88];
    CVector3D position;  // 0x98
    u8 pad_0xa4[0xe0 - 0xa4];
    s32 current_filter;  // 0xe0
    f32 outer;           // 0xe4: silent from here on
    f32 inner;           // 0xe8: full volume up to here
    f32 volume;          // 0xec
    f32 current_level;   // 0xf0
    f32 current_pitch;   // 0xf4
    f32 current_pan;     // 0xf8
    f32 fade_time;       // 0xfc
    f32 stop_time;       // 0x100
    f32 stop_delay;      // 0x104
    f32 play_time;       // 0x108
    u8 pad_0x10c[0x110 - 0x10c];
    f32 delay;  // 0x110
    u8 pad_0x114[0x118 - 0x114];
    bool playing;  // 0x118
    u8 pad_0x119[0x11b - 0x119];
    bool stopping;  // 0x11b
    u8 pad_0x11c[0x11f - 0x11c];
    bool positional;  // 0x11f
    bool field_0x120;
    bool finished;      // 0x121
    bool paused;        // 0x122
    bool is_occluded;   // 0x123

    UnkSound* Sound() { return reinterpret_cast<UnkSound*>(this); }
    UnkSoundVoice_b56* Voice() { return reinterpret_cast<UnkSoundVoice_b56*>(this); }
    UnkSoundVoiceRef* Ref() { return reinterpret_cast<UnkSoundVoiceRef*>(this); }
    UnkSoundVoiceRef_b56* Ref2() { return reinterpret_cast<UnkSoundVoiceRef_b56*>(this); }

    void Play() {
        const f32 time = fade_time;
        if (!(delay > 0.0f) && !finished && owner)
            fn_71000ff768(owner, Voice(), time);
        if (time > 0.0f)
            fade.Start(volume, time);
        if (!playing)
            play_time = 0.0f;
        playing = true;
    }

    void DropListener() {
        if (listener) {
            listener->OnSoundEnded(Sound());
            listener = nullptr;
        }
    }

    // What fn_7100105a80 does: stops the sound after `limit` seconds with a fade of `time`.
    void Stop(f32 time, f32 limit) {
        DropListener();
        if (!playing)
            return;
        paused = true;
        playing = false;
        if (delay > 0.0f) {
            delay = -1.0f;
            finished = true;
            return;
        }
        if (time < 0.0f)
            time = stop_time;
        if (limit <= 0.0f) {
            stop_delay = 0.0f;
            fn_71000ff8c4(owner, reinterpret_cast<UnkSound*>(Ref2()), time);
        } else if (limit >= 10.0f) {
            stop_delay = 10.0f;
        } else {
            stop_delay = limit;
        }
        f32 remaining = stop_delay;
        stop_time = time;
        if (time > 0.0f && remaining <= 0.0f) {
            fade.from = fade.value;
            fade.to = 0.0f;
            fade.duration = time;
            fade.elapsed = 0.0f;
        }
    }

    // How far to the left (-1) or right (1) of the listener the sound is.
    f32 PanAt(const CVector3D& ear) const {
        if (!positional || base::math::Distance(position, ear) < inner)
            return 0.0f;
        f32 dx = position.x - ear.x;
        if (outer < inner) {
            f32 side = dx / inner;
            if (side <= -1.0f)
                return -1.0f;
            return AtMostOne(side);
        }
        f32 side = (dx > 0.0f) - (dx < 0.0f);
        f32 t = (fabsf(dx) - inner) / (outer - inner);
        return (t <= 0.0f ? 0.0f : AtMostOne(t)) * side;
    }

    f32 LevelAt(const f32* ear) {
        return volume * fn_7100105074(Voice(), ear) * (is_occluded ? occlusion.value : 1.0f);
    }
};
static_assert(__builtin_offsetof(UnkVoice_l1051f4, owner) == 0x78, "UnkVoice_l1051f4 layout");
static_assert(__builtin_offsetof(UnkVoice_l1051f4, current_filter) == 0xe0, "UnkVoice_l1051f4 layout");
static_assert(__builtin_offsetof(UnkVoice_l1051f4, is_occluded) == 0x123, "UnkVoice_l1051f4 layout");

void fn_71001051f4(UnkSoundVoice2_b56* voice, void* listener, f32 dt) {
    auto* self = reinterpret_cast<UnkVoice_l1051f4*>(voice);
    const f32* ear = static_cast<const f32*>(listener);
    if (self->finished)
        return;

    if (self->playing && !self->stopping)
        self->play_time += dt;
    if (self->stop_delay > 0.0f) {
        self->stop_delay -= dt;
        if (self->stop_delay <= 0.0f) {
            if (self->owner)
                fn_71000ff8c4(self->owner, reinterpret_cast<UnkSound*>(self->Ref2()), self->stop_time);
            self->play_time = 0.0f;
            self->playing = false;
            return;
        }
    }
    if (self->playing && !self->paused && !self->stopping && self->delay > 0.0f) {
        self->delay -= dt;
        if (self->delay <= 0.0f)
            self->Play();
    }

    if (!self->pitch.IsDone()) {
        f32 pitch = self->pitch.Update(dt);
        self->current_pitch = pitch;
        if (!self->finished && self->owner)
            fn_71000ffbb0(self->owner, self->Ref(), pitch);
    }
    if (!self->pan.IsDone()) {
        f32 pan = self->pan.Update(dt);
        self->current_pan = pan;
        if (!self->finished && self->owner)
            fn_71000ffc24(self->owner, self->Ref(), pan);
    }
    if (!self->filter.IsDone()) {
        s32 filter = self->filter.Update(dt);
        self->current_filter = filter;
        if (!self->finished && self->owner)
            fn_71000ffd4c(reinterpret_cast<UnkListener_7100105f94*>(self->owner),
                          reinterpret_cast<UnkInterp_7100105f94*>(self->Ref2()), filter);
    }

    bool level_changed = false;
    if (self->fade.IsDone()) {
        if (self->positional) {
            self->level.Retarget(self->LevelAt(ear), 0.06f);
            if (!self->finished && self->owner)
                fn_71000ffc24(self->owner, self->Ref(),
                              self->current_pan + self->PanAt(*static_cast<const CVector3D*>(listener)));
            level_changed = true;
        }
    } else {
        self->volume = self->fade.Update(dt);
        self->level.Retarget(self->LevelAt(ear), 0.06f);
        level_changed = true;
    }
    if (!self->occlusion.IsDone()) {
        self->occlusion.Update(dt);
        self->level.Retarget(self->volume * fn_7100105074(self->Voice(), ear) * self->occlusion.value, 0.06f);
        level_changed = true;
    }
    if (level_changed || !self->level.IsDone()) {
        f32 level = self->level.Update(dt);
        self->current_level = level;
        if (!self->finished && self->owner)
            fn_71000ffb3c(reinterpret_cast<UnkListener_7100105d34*>(self->owner),
                          reinterpret_cast<UnkInterp_7100105d34*>(self->Ref2()), level);
    }

    if (self->volume < 0.001f)
        self->Stop(0.2f, 0.0f);
    if (self->listener && !self->listener->IsOwnerEnabled())
        self->Stop(0.2f, 0.0f);
    if (!self->playing && self->paused && !self->finished && self->owner && self->field_0x120 &&
        self->fade.IsDone()) {
        fn_71000ff8c4(self->owner, reinterpret_cast<UnkSound*>(self->Ref2()), self->stop_time);
        self->finished = true;
        self->DropListener();
    }
}
