// Unit 785: per-frame update of an Emmy's marker: while the Emmy is active and the owner idle, a timer runs;
// past its thresholds the marker is shown, tinted and reported.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
#include "base/math/CVector4D.h"
#include "game/UnkActor.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2656.h"
#include "game/UnkTU39.h"
#include "game/UnkTU811.h"
#include "game_s2/UnkChargeComponent.h"

struct UnkCone_l540dd0;
struct UnkSelf_54b2b0;
void fn_7100573ed0(UnkCone_l540dd0* self, f32 length);
void fn_7100573ef0(UnkCone_l540dd0* self, f32 angle);
bool fn_710054b2b0(UnkSelf_54b2b0* self, void* a1);
void fn_71005472d4(char* p0);

struct UnkMarker_4f37bc;

struct UnkMarkerVtbl_4f37bc {
    void* pad_0x0[4];
    void (*SetVisible)(UnkMarker_4f37bc* self, bool visible);
};

struct UnkMarker_4f37bc {
    UnkMarkerVtbl_4f37bc* vtable;
    u8 pad_0x8[0x21];
    bool field_0x29;  // shown
    u8 pad_0x2a[2];
    base::math::CVector4D field_0x2c;  // tint
};

struct UnkEmmyOwner_4f37bc;

struct UnkEmmyOwnerVtbl_4f37bc {
    void* pad_0x0[0x2f8 / 8];
    bool (*vf_0x2f8)(UnkEmmyOwner_4f37bc* self);
    void* pad_0x300[(0x7d8 - 0x300) / 8];
    bool (*vf_0x7d8)(UnkEmmyOwner_4f37bc* self);
};

struct UnkEmmyOwner_4f37bc {
    UnkEmmyOwnerVtbl_4f37bc* vtable;
    u8 pad_0x8[0x14878];
    UnkMarker_4f37bc field_0x14880;
    u8 pad_0x148c0[0x29418 - 0x148c0];
    u8 field_0x29418[0xb0e];  // a timer
    u8 field_0x29f26;
};
static_assert(__builtin_offsetof(UnkEmmyOwner_4f37bc, field_0x14880) == 0x14880, "layout");
static_assert(__builtin_offsetof(UnkEmmyOwner_4f37bc, field_0x29418) == 0x29418, "layout");
static_assert(__builtin_offsetof(UnkEmmyOwner_4f37bc, field_0x29f26) == 0x29f26, "layout");

struct UnkMovement_4f37bc {
    u8 pad_0x0[0x7b9];
    bool field_0x7b9;
    u8 pad_0x7ba[0x18b0 - 0x7ba];
    bool field_0x18b0;
    u8 pad_0x18b1[7];
    f32 field_0x18b8;
};
static_assert(__builtin_offsetof(UnkMovement_4f37bc, field_0x18b8) == 0x18b8, "layout");

// The tunable's members this function reads (UnkChargeTunable leaves them in padding).
struct UnkMarkerTunable_4f37bc {
    u8 pad_0x0[0xc4];
    bool field_0xc4;
    bool field_0xc5;
    u8 pad_0xc6[2];
    f32 field_0xc8;
    f32 field_0xcc;  // an angle in degrees
    f32 pad_0xd0;
    f32 field_0xd4;
};

struct UnkMarkerUpdater_4f37bc {
    UnkEmmyOwner_4f37bc* owner;
    UnkActor* actor;
    u8 pad_0x10[8];
    f32 field_0x18;  // the timer
};

static inline UnkMovement_4f37bc* Movement(UnkActor* actor) {
    return reinterpret_cast<UnkMovement_4f37bc*>(actor->field_0x200);
}

// Whether the target can be marked: always without a movement, else while it is free and large enough.
static inline bool CanMark(UnkActor* actor) {
    UnkActor* target = fn_7100d7c990(actor);
    if (!target)
        return true;
    const UnkMovement_4f37bc* movement = Movement(target);
    if (!movement)
        return true;
    return !movement->field_0x18b0 && movement->field_0x18b8 > 1.0f;
}

void fn_71004f37bc(UnkMarkerUpdater_4f37bc* self, f32 dt) {
    UnkEmmyOwner_4f37bc* owner = self->owner;
    UnkMarker_4f37bc* marker = &owner->field_0x14880;
    const UnkMarkerTunable_4f37bc* tunable =
        reinterpret_cast<const UnkMarkerTunable_4f37bc*>(&g_tunable_emmy_ai_component);

    bool active = owner->vtable->vf_0x7d8(owner);
    if (active && !tunable->field_0xc5)
        active = !self->owner->vtable->vf_0x2f8(self->owner);
    if (active && !tunable->field_0xc5)
        active = g_unk_7101d47310->field_0xc8 == 0 && !g_unk_7101d47310->field_0x10c;

    bool shown = false;
    if (active) {
        UnkEmmyOwner_4f37bc* emmy = self->owner;
        if (!fn_710002fb70(emmy->field_0x29418) && !emmy->field_0x29f26) {
            bool busy = fn_71005436e8(reinterpret_cast<UnkEmmyAIComponent_b46a1*>(self->owner));
            if (!busy && !tunable->field_0xc4)
                busy = fn_710054ad2c(reinterpret_cast<UnkEmmyAIView*>(self->owner));
            const bool can_mark = !busy && CanMark(self->actor);
            self->field_0x18 += dt;
            if (can_mark) {
                fn_7100573ef0(reinterpret_cast<UnkCone_l540dd0*>(marker),
                              tunable->field_0xcc * 3.141592653589793 / 180.0);
                fn_7100573ed0(reinterpret_cast<UnkCone_l540dd0*>(marker), tunable->field_0xc8);
                {
                    const base::math::UnkVector4D tint(0.2f, 0.2f, 1.0f, 0.5f);
                    fn_710007b518(&owner->field_0x14880.field_0x2c, &tint);
                }
                marker->vtable->SetVisible(marker, true);
                shown = true;
                if (self->field_0x18 < 0.3f) {
                    const base::math::UnkVector4D tint(0.8f, 0.8f, 1.0f, 0.9f);
                    fn_710007b518(&owner->field_0x14880.field_0x2c, &tint);
                } else if (self->field_0x18 < tunable->field_0xd4) {
                    shown = false;
                }
            }
        }
    }
    if (!shown)
        marker->vtable->SetVisible(marker, false);

    if (marker->field_0x29) {
        UnkActor* target = fn_7100d7c990(self->actor);
        if (target) {
            UnkMovement_4f37bc* movement = Movement(target);
            if ((!movement || !movement->field_0x7b9) &&
                !fn_7101053a98(g_unk_7101d47310->field_0x1040) &&
                !fn_7101053a0c(g_unk_7101d47310->field_0x1040)) {
                char* aim = fn_710054abc4(reinterpret_cast<char*>(self->owner), target);
                if (aim && fn_710054b2b0(reinterpret_cast<UnkSelf_54b2b0*>(self->owner), aim))
                    fn_71005472d4(reinterpret_cast<char*>(self->owner));
            }
        }
    }
}
