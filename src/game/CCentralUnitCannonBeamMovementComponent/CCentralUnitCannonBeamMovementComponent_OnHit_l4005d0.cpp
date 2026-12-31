// CCentralUnitCannonBeamMovementComponent's unit (tools/tu_map.py unit 607): the beam's reaction to a hit.
// Unless the hit actor is held (as fn_7100ac4864 tests it), sets the impact event of the area kind at +0x5d8
// on the owner's timeline to the mask of all timeline layers; then runs the projectile's own reaction
// (fn_7100ac4864).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../../src/game_s2/UnkSpitSend.h"
#include "base/global/CName.h"
#include "game/UnkActor.h"
#include "game/UnkTimelineCalls.h"
#include "types.h"

struct UnkProjectileHit_lac4864;
struct UnkHitActor_lac4864;
s32 fn_7100ac4864(UnkProjectileHit_lac4864* self, UnkHitActor_lac4864* other);

struct UnkCannonHitState_l4005d0 {
    u8 pad_0x0[0x70];
    s32 kind;  // 0x70
};

struct UnkCannonHitActor_l4005d0 {
    u8 pad_0x0[0x1b8];
    UnkCannonHitState_l4005d0* state;  // 0x1b8
    u8 pad_0x1c0[0x80];
    void* field_0x240;

    bool IsHeld() const { return field_0x240 && state && state->kind == 2; }
};

struct UnkCannonBeamMovement_l4005d0 {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
    u8 pad_0x38[0x3c4];
    u32 flags;  // 0x3fc
    u8 pad_0x400[0x1d8];
    u32 area;  // 0x5d8
};
static_assert(__builtin_offsetof(UnkCannonBeamMovement_l4005d0, flags) == 0x3fc, "layout");
static_assert(__builtin_offsetof(UnkCannonBeamMovement_l4005d0, area) == 0x5d8, "layout");

// Whether the hit actor is one the movement does not answer (the same test as fn_7100ac4864's).
static inline bool IgnoresActor_l4005d0(const UnkCannonBeamMovement_l4005d0* self,
                                        const UnkCannonHitActor_l4005d0* actor) {
    if (self->flags & 0xc)
        return false;
    return actor && (self->flags & 2) == 0 && actor->IsHeld();
}

s32 fn_71004005d0(UnkCannonBeamMovement_l4005d0* self, UnkCannonHitActor_l4005d0* other) {
    if (!IgnoresActor_l4005d0(self, other)) {
        if (auto* timeline = static_cast<UnkTimelineComponent*>(self->owner->field_0x2e8)) {
            // The event of the area, set to the mask of all timeline layers.
            switch (self->area) {
            case 0: {
                base::reflection::UnkReflTypeIdArg mask;
                base::global::CName id("onimpact_cave");
                mask.id = base::global::timeline::AllLayers().bits;
                fn_7100a2cb7c(timeline, &id.hash, &mask.id, false, -1.0f);
                break;
            }
            case 1: {
                base::reflection::UnkReflTypeIdArg mask;
                base::global::CName id("onimpact_magma");
                mask.id = base::global::timeline::AllLayers().bits;
                fn_7100a2cb7c(timeline, &id.hash, &mask.id, false, -1.0f);
                break;
            }
            case 2: {
                base::reflection::UnkReflTypeIdArg mask;
                base::global::CName id("onimpact_lab");
                mask.id = base::global::timeline::AllLayers().bits;
                fn_7100a2cb7c(timeline, &id.hash, &mask.id, false, -1.0f);
                break;
            }
            case 3: {
                base::reflection::UnkReflTypeIdArg mask;
                base::global::CName id("onimpact_forest");
                mask.id = base::global::timeline::AllLayers().bits;
                fn_7100a2cb7c(timeline, &id.hash, &mask.id, false, -1.0f);
                break;
            }
            case 4: {
                base::reflection::UnkReflTypeIdArg mask;
                base::global::CName id("onimpact_sanc");
                mask.id = base::global::timeline::AllLayers().bits;
                fn_7100a2cb7c(timeline, &id.hash, &mask.id, false, -1.0f);
                break;
            }
            }
        }
    }
    return fn_7100ac4864(reinterpret_cast<UnkProjectileHit_lac4864*>(self),
                         reinterpret_cast<UnkHitActor_lac4864*>(other));
}
