// Unit 1160: advances a per-frame animation track player by a time step and samples the current frame.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "types.h"

struct UnkTrackClip {
    u64 id;
    bool loop;
    u8 pad_0x9[7];
    base::math::CVector3D* positions;
    u32 frameCount;
    u8 pad_0x1c[0x1c];
    f32* scales;
    u32 scaleCount;
    u8 pad_0x44[0x1c];
    u8* flags;
    u32 flagCount;
    u8 pad_0x6c[0x1c];
    f32* weights;
    u32 weightCount;
};

struct UnkBBMotion_1159_l7451d0;
struct UnkBBElementNamed_b218;  // when given, the time to sample at is the caller's

struct UnkTrackPlayer {
    u8 pad_0x0[0x10];
    UnkTrackClip* pending;
    f32 pendingWeight;
    u8 pad_0x1c[4];
    UnkTrackClip* clip;
    u32 state;
    f32 time;
    f32 weight;
    base::math::CVector3D position;
    f32 scale;
    u8 flag;
    u8 pad_0x45[3];
    f32 blend;
    u8 pad_0x4c[4];
    void* callbackCtx;
    bool (*onEnd)(void* ctx, UnkTrackClip* clip);
};

inline base::math::CVector3D Scaled_l745830(f32 weight, const base::math::CVector3D& v) {
    return base::math::CVector3D{weight * v.x, weight * v.y, weight * v.z};
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_7100745830(UnkBBMotion_1159_l7451d0* motion, UnkBBElementNamed_b218* sync, f32 dt, f32 syncTime) {
    UnkTrackPlayer* self = reinterpret_cast<UnkTrackPlayer*>(motion);
    UnkTrackClip* clip = self->clip;
    if (clip == nullptr) {
        self->position.x = 0.0f;
        self->position.y = 0.0f;
        self->position.z = 0.0f;
        self->scale = 1.0f;
        self->flag = 0;
        self->blend = 1.0f;
        return;
    }

    u32 count = clip->frameCount;
    f32 time = syncTime;
    if (sync == nullptr || (self->state & 1) == 0) {
        self->time += dt;
        f32 duration = (f32)count / 30.0f;
        if (clip->loop) {
            while (self->time > duration) {
                self->time -= duration;
            }
        } else if (self->time > duration) {
            self->time = duration;
            if (self->onEnd == nullptr || !self->onEnd(self->callbackCtx, clip)) {
                UnkTrackClip* next = self->pending;
                if (next != nullptr && (self->clip == nullptr || self->clip->id != next->id)) {
                    self->clip = next;
                    self->state = 0;
                    self->time = 0.0f;
                    self->weight = self->pendingWeight;
                }
            }
        }
        time = self->time;
        clip = self->clip;
    }

    u32 frame = (u32)(time * 30.0f);
    if (frame >= count) {
        frame = count - 1;
    }
    const base::math::CVector3D& p = clip->positions[frame];
    self->position = Scaled_l745830(self->weight, p);
    if (clip->scaleCount != 0) {
        self->scale = clip->scales[frame];
    }
    if (clip->flagCount != 0) {
        self->flag = clip->flags[frame];
    }
    if (clip->weightCount != 0) {
        self->blend = clip->weights[frame];
    }
}
