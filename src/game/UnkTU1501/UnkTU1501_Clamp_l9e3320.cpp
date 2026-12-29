// CSamusMovement's unit (tools/tu_map.py unit 1501): while one of four animations plays, scales the
// velocity's x (+0x60) and +0x6c down so the motion stays within a height above 38.5.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CAnimationComponent.h"
#include "game/MovementStep.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkMotionRule.h"
#include "game/UnkSamusSettings.h"
#include "game/UnkStruct_71007142e8.h"
#include "game/UnkTU1141.h"
#include "game/UnkTU1501.h"
#include "game/UnkTU1728.h"
#include "game/UnkTU363.h"
#include "game/UnkTimeline.h"
#include "types.h"

struct UnkMotionTracks;

// A message record (constructed by fn_71002878dc, destroyed by fn_7100287954).
struct UnkMsg_l9e3320 {
    s16 id;
    u8 field_0x2;
    u8 pad_0x3[9];
    f32 field_0xc;

    UnkMsg_l9e3320() { fn_71002878dc(reinterpret_cast<UnkMsg_b152*>(this)); }
    ~UnkMsg_l9e3320() { fn_7100287954(reinterpret_cast<UnkMsg_b152*>(this)); }
};

struct UnkOwner_l9e3320 {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;  // 0x220
};

struct UnkMovement_l9e3320 {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkOwner_l9e3320* owner;  // 0x30

    void vf_0x2e8(UnkMsg_l9e3320* msg, void* a, void* b, void* c) {
        reinterpret_cast<void (*)(UnkMovement_l9e3320*, UnkMsg_l9e3320*, void*, void*, void*)>(vtable[0x2e8 / 8])(
            this, msg, a, b, c);
    }
};

struct UnkVelocity_l9e3320;

static inline bool AnyPlaying(UnkMovement_l9e3320* self) {
    return fn_710117ae38(self->owner->animation, 0x58b21e9778e2956dull, false) ||
           fn_710117ae38(self->owner->animation, 0x865a58178567e4f7ull, false) ||
           fn_710117ae38(self->owner->animation, 0x93c0fb74bf1f5e37ull, false) ||
           fn_710117ae38(self->owner->animation, 0x62197662a106179full, false);
}

void fn_71009e3320(UnkMovement_l9e3320* self, UnkVelocity_l9e3320* velocity) {
    auto* step = reinterpret_cast<MovementStep*>(velocity);
    if (!(g_tunable_samus_movement.field_0x74 > 38.5f))
        return;
    if (!self->owner->animation)
        return;
    if (!AnyPlaying(self))
        return;

    UnkMsg_l9e3320 msg;
    self->vf_0x2e8(&msg, nullptr, nullptr, nullptr);
    if (msg.id == -1 || msg.field_0x2 == 0xff)
        return;

    const u64 key = 0xf4061ff25a2163d6ull;
    UnkTimeline* timeline = static_cast<UnkTimeline*>(fn_7101177d2c(self->owner->animation, key));
    if (!timeline)
        return;

    UnkStruct_71007142e8 motion;
    fn_71007142e8(&motion);
    f32 from = fn_7101177ea0(self->owner->animation, key);
    f32 to = timeline->frame_count;
    UnkMotionTracks* tracks = timeline->tracks;
    UnkFlags_71007142e8 flags = UnkFlagsAll_71007142e8();
    fn_7100b8b3bc(timeline, &motion, tracks, &flags.bits, from, to);

    f32 height = __builtin_fabsf(motion.xform.m[2][3]);
    f32 x = step->full_displacement.x;
    f32 total = height + __builtin_fabsf(x);
    f32 excess = msg.field_0xc + -38.5f;
    if (excess <= 0.0f)
        excess = 0.0f;
    if (excess < total) {
        f32 scale = excess / total;
        step->displacement.x = scale * step->displacement.x;
        step->full_displacement.x = x * scale;
    }
}
