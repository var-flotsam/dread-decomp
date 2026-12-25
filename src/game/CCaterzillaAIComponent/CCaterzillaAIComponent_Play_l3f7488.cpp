// CCaterzillaAIComponent's unit: hands the owner's +0x298 component a cleared kind-5 parameter block, then
// sends the owner's animation component one of two actions by the flag; without it, the speed (time over
// the duration at +0x14720) is stored first.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game_s2/UnkParams.h"
#include "../../game_s2/UnkSpitSend.h"
#include "types.h"

struct UnkCaterzillaOwner_l3f7488 {
    u8 pad_0x0[0x220];
    void* animation;  // 0x220
    u8 pad_0x228[0x298 - 0x228];
    void* field_0x298;  // 0x298
};

struct UnkCaterzillaAI_l3f7488 {
    u8 pad_0x0[0x30];
    UnkCaterzillaOwner_l3f7488* owner;
    u8 pad_0x38[0x14720 - 0x38];
    f32 duration;  // 0x14720
    bool speed_set;  // 0x14724
    u8 pad_0x14725[3];
    f32 speed;  // 0x14728
};
static_assert(__builtin_offsetof(UnkCaterzillaAI_l3f7488, speed) == 0x14728, "layout");

static inline void Send(void* animation, u64 hash, base::reflection::UnkReflTypeIdArg* mode,
                        base::reflection::UnkReflTypeIdArg* mask) {
    mode->id = 0;
    mask->id = base::global::timeline::AllLayers().bits;
    CAnimationComponent_SendActionToTrack(animation, hash, 0xf4061ff25a2163d6ull, mode, &g_action_blend_time_default, &g_anim_time_ref_start, mask);
}

void fn_71003f7488(UnkCaterzillaAI_l3f7488* self, bool flag, f32 time) {
    UnkParams params;
    __builtin_memset(params.field_0x8, 0, 13);
    __builtin_memset(params.field_0x20, 0, 16);
    params.field_0x30 = 0;
    params.vtable = g_unk_7101a25b10 + 2;
    params.field_0x34 = 5;
    params.field_0x39 = 0;
    params.field_0x3b = 0;
    params.field_0x3d = 0;
    params.field_0x18 = 0;
    params.field_0x1c = 1;
    fn_71006f4b0c(self->owner->field_0x298, &params, 1);

    if (void* animation = self->owner->animation) {
        switch (static_cast<int>(flag)) {
        case 1:
            base::reflection::UnkReflTypeIdArg mode_a;
            base::reflection::UnkReflTypeIdArg mask_a;
            Send(animation, 0x57491a4534181b3full, &mode_a, &mask_a);
            break;
        default:
            self->speed_set = true;
            self->speed = time / self->duration;
            base::reflection::UnkReflTypeIdArg mode_b;
            base::reflection::UnkReflTypeIdArg mask_b;
            Send(animation, 0xac868ecbb1191e55ull, &mode_b, &mask_b);
            break;
        }
    }
}
