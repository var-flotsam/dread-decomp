// build-flags: debug-info
// CUsableComponent unit: the per-frame update. Eases the player onto the owner's position, then asks the state
// machine at +0x100 for state 1 unless the user is playing a usable animation.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/UnkCountedArray.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "reflected/CCharClassIgnoreUsableInterpolationTrack.h"
#include "types.h"

struct UnkUsablePos_laa2cf4 {
    f32 x;
    f32 y;
    f32 z;
};

struct UnkUsablePlayer_laa2cf4 {
    u8 pad_0x0[0x44];
    f32 x;
    u8 pad_0x48[0x54 - 0x48];
    f32 y;
    u8 pad_0x58[0x64 - 0x58];
    f32 z;
    u8 pad_0x68[0x220 - 0x68];
    UnkAnimationComponent* animation;
    u8 pad_0x228[0x3b0 - 0x228];
    bool moved;
};

struct UnkUsableOwner_laa2cf4 {
    u8 pad_0x0[0x44];
    f32 x;
    u8 pad_0x48[0x64 - 0x48];
    f32 z;
};

struct UnkUsableEntity_laa2cf4 {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;
};

struct UnkUsableUserHandle_laa2cf4 {
    u8 pad_0x0[0x10];
    UnkUsableEntity_laa2cf4* entity;
};

struct UnkUsableAnim_laa2cf4 {
    u8 pad_0x0[0x30];
    u64 id;
};

struct UnkUsableState_laa2cf4 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10(s32 previous);  // entered
    virtual void vf_0x18(s32 next);      // left
    u64 field_0x8;
    s32 id;
};

struct UnkUsableMachine_laa2cf4 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20(UnkUsableState_laa2cf4* previous, UnkUsableState_laa2cf4* next);
    virtual void vf_0x28(UnkUsableState_laa2cf4* current, UnkUsableState_laa2cf4* next);

    u64 field_0x8;
    UnkUsableState_laa2cf4* current;
    UnkUsableState_laa2cf4* previous;
    base::UnkCountedArray<UnkUsableState_laa2cf4*, 16> states;
    s32 pending;
    bool busy;
};

static inline void RequestState(UnkUsableMachine_laa2cf4* self, s32 id) {
    self->pending = id;
    if (self->busy)
        return;
    UnkUsableState_laa2cf4* current = self->current;
    if (!current || current->id != id) {
        if (UnkUsableState_laa2cf4* next = base::FindState(self->states, id)) {
            if (current) {
                current->vf_0x18(id);
                self->vf_0x28(self->current, next);
            }
            self->previous = self->current;
            self->current = next;
            next->vf_0x10(self->previous ? self->previous->id : 8);
            self->vf_0x20(self->previous, next);
        }
    }
    self->pending = 8;
}

struct UnkUsable_laa2cf4 {
    virtual void vf_0x0();
    UnkUsableAnim_laa2cf4** vf_0x1c0() {
        typedef UnkUsableAnim_laa2cf4** (*Fn)(UnkUsable_laa2cf4*);
        return (*reinterpret_cast<Fn**>(this))[0x1c0 / 8](this);
    }
    UnkUsableAnim_laa2cf4** vf_0x1c8() {
        typedef UnkUsableAnim_laa2cf4** (*Fn)(UnkUsable_laa2cf4*);
        return (*reinterpret_cast<Fn**>(this))[0x1c8 / 8](this);
    }
    f32 vf_0x2f0() {
        typedef f32 (*Fn)(UnkUsable_laa2cf4*);
        return (*reinterpret_cast<Fn**>(this))[0x2f0 / 8](this);
    }
    u8 pad_0x8[0x30 - 0x8];
    UnkUsableOwner_laa2cf4* owner;
    u8 pad_0x38[0xc8 - 0x38];
    bool interpolating;
    u8 pad_0xc9[0xd0 - 0xc9];
    f32 elapsed;
    UnkUsablePos_laa2cf4 start;
    u8 pad_0xe0[0xe8 - 0xe0];
    UnkUsableUserHandle_laa2cf4* user;
    u8 pad_0xf0[0x100 - 0xf0];
    UnkUsableMachine_laa2cf4 machine;
};
static_assert(__builtin_offsetof(UnkUsable_laa2cf4, machine) == 0x100, "layout");

// Taken by reference: the flag is loaded ahead of the player test, as in the original.
static inline bool Interpolating(UnkUsable_laa2cf4& self, UnkUsablePlayer_laa2cf4* player) {
    return player && self.interpolating;
}

static inline UnkUsablePos_laa2cf4 Lerp(const UnkUsablePos_laa2cf4& from, const UnkUsablePos_laa2cf4& to, f32 t) {
    const f32 s = 1.0f - t;
    UnkUsablePos_laa2cf4 out;
    const f32 to_x = t * to.x;
    const f32 from_x = s * from.x;
    out.x = to_x + from_x;
    const f32 to_y = t * to.y;
    const f32 from_y = s * from.y;
    out.y = to_y + from_y;
    const f32 to_z = t * to.z;
    const f32 from_z = s * from.z;
    out.z = to_z + from_z;
    return out;
}

void fn_7100aa2cf4(UnkUsable_laa2cf4* self, f32 dt) {
    auto* player = reinterpret_cast<UnkUsablePlayer_laa2cf4*>(fn_7100dec788(g_unk_7101d47310));
    if (Interpolating(*self, player)) {
        UnkAnimationComponent* animation = player->animation;
        if (animation && !fn_710117b348(animation, CCharClassIgnoreUsableInterpolationTrack::refl_GetClass())) {
            self->elapsed += dt;
            f32 duration = self->vf_0x2f0();
            f32 t = 1.0f;
            if (duration > 0.0f) {
                t = self->elapsed / duration;
                if (t < 1.0f)
                    t = (sinf((t * 2.0f - 1.0f) * 1.5707964f) + 1.0f) * 0.5f;
            }
            // The owner's position at the start's height.
            UnkUsablePos_laa2cf4 pos = {self->owner->x, self->start.y, self->owner->z};
            if (!(t >= 1.0f))
                pos = Lerp(self->start, pos, t);
            player->x = pos.x;
            player->y = pos.y;
            player->z = pos.z;
            player->moved = true;
            if (t >= 1.0f)
                self->interpolating = false;
        }
    }
    if (UnkAnimationComponent* animation = self->user->entity->animation) {
        if (fn_710117ae38(animation, (*self->vf_0x1c0())->id, false))
            return;
        if (fn_710117ae38(animation, (*self->vf_0x1c8())->id, false))
            return;
    }
    RequestState(&self->machine, 1);
}
