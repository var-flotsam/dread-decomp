// CCaterzillaAIComponent's unit: starts the component's state block (+0x146d0): resets it, registers the owner,
// takes its spawn point's flags, sets up the animation and, without a spawn point, starts the first action and
// measures how far its motion goes.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/timeline/TLayers.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CAnimationComponent.h"
#include "game/UnkBehaviorTree.h"
#include "game/UnkCounted.h"
#include "game/UnkManager_71726af468.h"
#include "game/UnkMotionRule.h"
#include "game/UnkStruct_71007142e8.h"
#include "game/UnkTU1141.h"
#include "game/UnkTU1728.h"
#include "game/UnkTU1730.h"
#include "game/UnkTimeline.h"
#include "game_s2/UnkParams.h"
#include "types.h"

struct UnkStruct_7101176ea8;
struct UnkCaterzilla_3f6d90;
struct UnkCaterzillaAI_l3f67b0;

void fn_71003f8d6c(void* registry, void* owner);
void fn_71003f6d90(UnkCaterzilla_3f6d90* self);
void fn_71003f85f8();
extern const base::reflection::CType g_unk_71726c2cc8 __attribute__((visibility("hidden")));

struct UnkCaterzillaSpawn_l3f67b0 {
    u8 pad_0x0[0x3d1];
    u8 field_0x3d1;
    u8 pad_0x3d2[0x420 - 0x3d2];
    void* field_0x420;
};

struct UnkCaterzillaHandle_l3f67b0 {
    u8 pad_0x0[0x10];
    base::reflection::ReflectedObject* field_0x10;
};

struct UnkCaterzillaTarget_l3f67b0 {
    u8 pad_0x0[0x240];
    base::reflection::ReflectedObject* field_0x240;
};

struct UnkCaterzillaSink_l3f67b0 {
    u8 pad_0x0[0x19d0];
    void* context;        // 0x19d0
    void (*callback)();  // 0x19d8
};

struct UnkCaterzillaOwner_l3f67b0 {
    u8 pad_0x0[0x218];
    UnkCaterzillaSink_l3f67b0* field_0x218;
    void* animation;  // 0x220
    u8 pad_0x228[0x298 - 0x228];
    void* field_0x298;
    u8 pad_0x2a0[0x398 - 0x2a0];
    UnkCaterzillaHandle_l3f67b0* field_0x398;
};

struct UnkCaterzillaState_l3f67b0 {
    UnkCounted* field_0x0;
    u32 field_0x8;
    bool field_0xc;
    bool field_0xd;
    bool field_0xe;
    u8 pad_0xf[0x11];
    UnkCaterzillaSpawn_l3f67b0* field_0x20;
    bool field_0x28;
    bool field_0x29;
    u8 pad_0x2a[6];
    void* field_0x30;
    void (*field_0x38)();
    f32 field_0x40;
    u32 field_0x44;
    bool field_0x48;
    bool field_0x49;
    bool field_0x4a;
    bool field_0x4b;
    bool field_0x4c;
    bool field_0x4d;
    bool field_0x4e;
    u8 pad_0x4f;
    f32 field_0x50;
    bool field_0x54;
    u8 pad_0x55[3];
    f32 field_0x58;
    bool field_0x5c;

    void SetMode(u32 mode) {
        if (field_0x8 != mode)
            field_0x8 = mode;
    }

    // Puts the animation's two channels in the normal or the swapped order.
    void SetSwapped(UnkActorTarget* animation, bool swapped) {
        field_0xe = swapped;
        if (animation) {
            fn_7101178e08(animation, swapped ? 6 : 0xc, false, false, -1.0f);
            fn_710117662c(animation, swapped ? 0xc : 6, 0, true, false, -1.0f);
        }
        SetMode(swapped ? 1 : 0);
    }
};

struct UnkCaterzillaAI_l3f67b0 {
    u8 pad_0x0[0x30];
    UnkCaterzillaOwner_l3f67b0* owner;  // 0x30
    u8 pad_0x38[0x146d0 - 0x38];
    UnkCaterzillaState_l3f67b0 state;  // 0x146d0
};
static_assert(__builtin_offsetof(UnkCaterzillaAI_l3f67b0, state) == 0x146d0, "layout");

// CLEANUP(steering): fixed-store: two groups of the parameter block's members are zeroed in one run each
void fn_71003f67b0(UnkCaterzillaAI_l3f67b0* self) {
    base::reflection::UnkReflTypeIdArg mode;
    UnkCaterzillaState_l3f67b0& state = self->state;
    state.field_0xc = false;
    if (UnkCounted* ref = state.field_0x0) {
        if (--ref->count == 0)
            ref->vf_0x10();
        state.field_0x0 = nullptr;
    }
    state.field_0x5c = false;
    UnkManager_71726af468* manager = g_unk_71726af468;
    if (!manager) {
        manager = static_cast<UnkManager_71726af468*>(AllocateObject(0x2610, 0x3f));
        fn_7100da7e2c(manager);
        g_unk_71726af468 = manager;
    }
    fn_71003f8d6c(manager->field_0x330, self->owner);

    UnkCaterzillaSpawn_l3f67b0* spawn = nullptr;
    if (UnkCaterzillaHandle_l3f67b0* handle = self->owner->field_0x398) {
        if (base::reflection::ReflectedObject* object = handle->field_0x10) {
            if (fn_710009d50c(object->refl_GetDynamicClass(), fn_7100a15a10()))
                spawn = reinterpret_cast<UnkCaterzillaSpawn_l3f67b0*>(object);
        }
    }
    state.field_0x20 = spawn;
    state.field_0x29 = false;
    state.field_0x48 = true;
    if (spawn) {
        if (spawn->field_0x420 || !spawn->field_0x3d1)
            state.field_0x29 = true;
        if (spawn->field_0x3d1)
            state.field_0x48 = false;
    }
    fn_7100369650(reinterpret_cast<char*>(self));
    state.field_0x58 = 1.0f;
    state.field_0xd = false;
    state.field_0xe = false;
    state.field_0x54 = false;
    state.field_0x40 = 2.0f;
    state.field_0x44 = 0;
    state.field_0x28 = false;
    state.field_0x4e = false;
    state.field_0x8 = 0;
    state.field_0x49 = false;
    state.field_0x4a = false;
    state.field_0x4b = false;
    state.field_0x4c = false;

    UnkParams params;
    base::reflection::UnkReflTypeIdArg mask;
    params.field_0x1c = 0;
    __builtin_memset(params.field_0x20, 0, 16);
    __builtin_memset(params.field_0x8, 0, 13);
    params.field_0x30 = 0;
    params.vtable = g_unk_7101a25b10 + 2;
    params.field_0x39 = 0;
    params.field_0x3b = 0;
    params.field_0x34 = 5;
    params.pad_0x3c = 1;
    params.field_0x3d = 1;
    fn_71006f4b0c(self->owner->field_0x298, &params, 1);

    UnkCaterzillaSink_l3f67b0* sink = self->owner->field_0x218;
    state.field_0x30 = self;
    state.field_0x38 = fn_71003f85f8;
    sink->callback = fn_71003f85f8;
    sink->context = self;

    state.SetSwapped(static_cast<UnkActorTarget*>(self->owner->animation), false);
    if (UnkCounted* ref = state.field_0x0) {
        if (auto* target = reinterpret_cast<UnkCaterzillaTarget_l3f67b0*>(ref->field_0x10)) {
            if (base::reflection::ReflectedObject* object = target->field_0x240) {
                if (fn_710009d50c(object->refl_GetDynamicClass(), (fn_71003f6484(), &g_unk_71726c2cc8)) &&
                    reinterpret_cast<UnkCaterzillaAI_l3f67b0*>(object)->state.field_0xe) {
                    state.SetSwapped(static_cast<UnkActorTarget*>(self->owner->animation), true);
                }
            }
        }
    }
    state.field_0x4d = true;
    if (!state.field_0x20) {
        if (void* animation = self->owner->animation) {
            mode.id = 0;
            mask.id = base::global::timeline::AllLayers().bits;
            CAnimationComponent_SendActionToTrack(animation, 0x64692faf0bfdfd6dull, 0xf4061ff25a2163d6ull, &mode,
                                                  &g_action_blend_time_default, &g_anim_time_ref_start, &mask);
            fn_71003f6d90(reinterpret_cast<UnkCaterzilla_3f6d90*>(self));
        }
    }
    if (UnkStruct_7101176ea8* animation = static_cast<UnkStruct_7101176ea8*>(self->owner->animation)) {
        if (UnkTimeline* timeline = static_cast<UnkTimeline*>(
                fn_7101176d34(animation, reinterpret_cast<void*>(0xac868ecbb1191e55ull)))) {
            UnkStruct_71007142e8 motion;
            fn_71007142e8(&motion);
            UnkMotionTracks* tracks = timeline->tracks;
            UnkFlags_71007142e8 flags = UnkFlagsAll_71007142e8();
            fn_7100b8b3bc(timeline, &motion, tracks, &flags.bits, 0.0f, timeline->frame_count);
            state.field_0x50 = __builtin_fabsf(motion.xform.m[2][3]);
        }
    }
}
