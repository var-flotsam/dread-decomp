// CAutsniperShootAttack's unit: enters a state of the attack (+0x50): the AI's two flags change with it, the shot is
// charged, fired or cancelled, and the last state takes the shot's timelines down and stops the aim sound.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/snd/SoundHandle.h"
#include "base/snd/SoundSlot.h"
#include "game/CAutsniperShootAttack.h"
#include "game/UnkTU2523.h"
#include "game/UnkTimelineComponent.h"
#include "types.h"

using base::reflection::ReflectedObject;

extern u8 g_unk_71016492c0;  // reached through the GOT (declared as in src/reflection_statics/statics_00.cpp)
extern u8 g_unk_71016492c8;

// The aim sound's id (+0x0) and the shot's animation id (+0x18).
struct UnkAutsniperIds_ovb0122 {
    u8 sound[0x18];
    u8 anim[0x8];
};
extern UnkAutsniperIds_ovb0122 g_unk_71726bf838 __attribute__((visibility("hidden")));

struct UnkEntityWithSound;
base::snd::SoundHandle fn_7100d7c590(UnkEntityWithSound* self, void* a);

struct UnkAutsniperShootAttack_ovb0122;
void fn_71003d7060(UnkAutsniperShootAttack_ovb0122* self);
struct UnkSelf_3d69b0;
void fn_71003d7158(UnkSelf_3d69b0* self);
void fn_71003d7250(UnkSelf_3d69b0* self);
void fn_71003d7348(UnkSelf_3d69b0* self);
struct UnkAutsniperTimeline_b60a2;
void fn_71003d7a38(UnkAutsniperTimeline_b60a2* self);
void fn_71003d7b78(UnkAutsniperTimeline_b60a2* self);

struct UnkAutsniperAI_l3d5c7c : ReflectedObject {
    u8 pad_0x8[0x1795];
    bool field_0x179d;
    u8 pad_0x179e[0x27248 - 0x179e];
    bool field_0x27248;
};
static_assert(__builtin_offsetof(UnkAutsniperAI_l3d5c7c, field_0x179d) == 0x179d, "layout");
static_assert(__builtin_offsetof(UnkAutsniperAI_l3d5c7c, field_0x27248) == 0x27248, "layout");

struct UnkAutsniperOwner_l3d5c7c {
    u8 pad_0x0[0x240];
    UnkAutsniperAI_l3d5c7c* ai;  // 0x240
    u8 pad_0x248[0xa0];
    UnkTimelineComponent* timeline;  // 0x2e8
};
static_assert(__builtin_offsetof(UnkAutsniperOwner_l3d5c7c, timeline) == 0x2e8, "layout");

struct UnkAutsniperAttack_l3d5c7c {
    void** vtable;
    UnkAutsniperOwner_l3d5c7c* owner;  // 0x8
    u8 pad_0x10[0x40];
    u32 state;  // 0x50
    u8 pad_0x54[0x44];
    f32 field_0x98;
    f32 field_0x9c;

    // The owner's AI, checked to be an Autsniper's.
    UnkAutsniperAI_l3d5c7c* AutsniperAI() {
        UnkAutsniperAI_l3d5c7c* ai = owner->ai;
        return fn_710009d50c(ai->refl_GetDynamicClass(), fn_71003da2e0()) ? ai : nullptr;
    }
    void RemoveTimeline(const u8* id) {
        if (UnkTimelineComponent* timeline = owner->timeline)
            fn_7100a2b7b8(timeline, reinterpret_cast<const u64*>(id));
    }
    void StopAimSound() {
        base::snd::SoundHandle sound = fn_7100d7c590(reinterpret_cast<UnkEntityWithSound*>(owner), &g_unk_71726bf838);
        if (sound.Get())
            fn_7100d7c510(reinterpret_cast<UnkShipRechargeEntity_b49a4*>(owner), &sound, 0.0f, 0.0f);
    }
};
static_assert(__builtin_offsetof(UnkAutsniperAttack_l3d5c7c, field_0x9c) == 0x9c, "layout");

void fn_71003d5c7c(UnkAutsniperShootAttack_ovb0122* attack, u32 state) {
    UnkAutsniperAttack_l3d5c7c* self = reinterpret_cast<UnkAutsniperAttack_l3d5c7c*>(attack);
    if (self->state == state)
        return;
    self->state = state;
    switch (state) {
    case 1:
        fn_71003d3cf8(reinterpret_cast<UnkAutsniperSend_b58*>(self));
        break;
    case 2:
        self->AutsniperAI()->field_0x27248 = true;
        break;
    case 3:
        self->AutsniperAI()->field_0x27248 = true;
        self->owner->ai->field_0x179d = true;
        break;
    case 4:
        self->AutsniperAI()->field_0x27248 = true;
        fn_71003d7060(attack);
        break;
    case 5:
        self->AutsniperAI()->field_0x27248 = true;
        self->owner->ai->field_0x179d = false;
        self->field_0x9c = 0.0f;
        fn_71003d7158(reinterpret_cast<UnkSelf_3d69b0*>(self));
        fn_71003d7250(reinterpret_cast<UnkSelf_3d69b0*>(self));
        fn_71003d7348(reinterpret_cast<UnkSelf_3d69b0*>(self));
        break;
    case 6:
        self->AutsniperAI()->field_0x27248 = false;
        break;
    case 7:
        self->field_0x98 = 0.0f;
        self->RemoveTimeline(&g_unk_71016492c0);
        self->RemoveTimeline(&g_unk_71016492c8);
        fn_71003d7a38(reinterpret_cast<UnkAutsniperTimeline_b60a2*>(self));
        self->StopAimSound();
        fn_71003d7b78(reinterpret_cast<UnkAutsniperTimeline_b60a2*>(self));
        break;
    }
}
