// CChozoCommanderTriComboAttack's unit: on a kind-1 event with one of three ids, sends the owner's character
// class a request, sets a speed factor from how far ahead the target is (once), and drops the weak handle.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "game/CAnimationComponent.h"
#include "game/UnkActor.h"
#include "game_s2/WeakHandle.h"
#include "../../game_s2/UnkSpitSend.h"
#include "types.h"

struct UnkTriComboEventId_l43c634 {
    u8 pad_0x0[0x30];
    u64 hash;
};

struct UnkTriComboEventInner_l43c634 {
    u8 pad_0x0[0x38];
    UnkTriComboEventId_l43c634* field_0x38;
};

struct UnkTriComboEventData_l43c634 {
    u8 pad_0x0[0x10];
    UnkTriComboEventInner_l43c634* field_0x10;
};

struct UnkTriComboEvent_l43c634 {
    u32 kind;
    u8 pad_0x4[4];
    UnkTriComboEventData_l43c634* field_0x8;
};

struct UnkTriComboSelf_l43c634 {
    u8 pad_0x0[0x8];
    UnkActor* owner;
    u8 pad_0x10[0x4c];
    f32 field_0x5c;
    u8 field_0x60[0x18];
    WeakHandle* field_0x78;
};

static inline f32 Lerp(f32 from, f32 to, f32 t) {
    if (t >= 1.0f)
        return to;
    if (t < 0.0f)
        return from;
    f32 rest = 1.0f - t;
    return t * to + rest * from;
}

bool fn_710043c634(UnkTriComboSelf_l43c634* self, UnkTriComboEvent_l43c634* event) {
    if (event->kind != 1)
        return true;
    u64 hash = event->field_0x8->field_0x10->field_0x38->hash;
    if (hash != 0xb347df0dbeaadaddULL && hash != 0xf2de7855ef1809d2ULL && hash != 0xd386589a7392c424ULL)
        return true;
    UnkActor* actor = fn_7100d7c990(self->owner);
    if (actor) {
        if (void* anim = self->owner->field_0x220) {
            base::reflection::UnkReflTypeIdArg mode;
            mode.id = 1;
            base::reflection::UnkReflTypeIdArg mask;
            mask.id = base::global::timeline::AllLayers().bits;
            CAnimationComponent_SendActionToTrack(anim, 0x310a576b96c2109fULL, 0xf4061ff25a2163d6ULL, &mode,
                                                  &g_action_blend_time_default, &g_anim_time_ref_start, &mask);
            if (self->field_0x5c == -1.0f) {
                const base::math::Matrix44& m =
                    fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(self->owner->field_0x38));
                f32 facing = m.m[2];
                f32 sign = (f32)((facing > 0.0f) - (facing < 0.0f));
                f32 ahead = (actor->field_0x44 - self->owner->field_0x44) * sign - 300.0f;
                f32 t = ahead / 700.0f;
                t = !(t <= 0.0f) ? (!(t >= 1.0f) ? t : 1.0f) : 0.0f;
                self->field_0x5c = Lerp(1.0f, 3.0f, t);
            }
        }
    }
    if (WeakHandle* handle = self->field_0x78) {
        if (handle->target)
            fn_710117b3f0(handle->target, self->field_0x60);
        ResetRef(&self->field_0x78);
    }
    return true;
}
