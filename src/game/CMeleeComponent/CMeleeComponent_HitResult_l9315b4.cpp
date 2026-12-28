// CMeleeComponent's unit: what a melee hit message results in (3 blocked, 4 landed, 0xb a melee-damage track
// hit through a clear line or a weapon that can be meleed, 0 otherwise, after the dash melee damage hook).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVectorOps.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2510.h"
#include "game/UnkTimelineComponent.h"
#include "types.h"

using base::math::CVector2D;
using base::reflection::ReflectedObject;

extern const u64 g_unk_710164b288 __attribute__((visibility("hidden")));

struct UnkMelee2_ovb0041;
struct UnkMeleeHitMsg_ovb0041;
bool fn_7100931804(UnkMelee2_ovb0041* self, UnkMeleeHitMsg_ovb0041* msg);

struct UnkMeleeBlocker_l92faa4;
bool fn_710092faa4(UnkMeleeBlocker_l92faa4* self, UnkActor* actor, void* object);

struct UnkMelee_l9315b4 {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
};

// A track of the hit, with its id at +0x18.
struct UnkHitTrack_l9315b4 {
    u8 pad_0x0[0x18];
    u64 id;
};

// The hit's tracks: a header with the count, and the pointers right after it (at 0x168).
struct UnkHitTracks_l9315b4 {
    u8 pad_0x0[0x164];
    u32 count;

    UnkHitTrack_l9315b4** begin() { return reinterpret_cast<UnkHitTrack_l9315b4**>(this + 1); }
    UnkHitTrack_l9315b4** end() { return begin() + count; }
};
static_assert(sizeof(UnkHitTracks_l9315b4) == 0x168, "UnkHitTracks_l9315b4 placeholder layout");


struct UnkHitSource_l9315b4 {
    u8 pad_0x0[0x10];
    UnkActor* victim;  // 0x10
};

struct UnkHitMsg_l9315b4 {
    u8 pad_0x0[0x8];
    UnkHitSource_l9315b4* source;  // 0x8
    u8 pad_0x10[0xc];
    u32 kind;  // 0x1c
    u8 pad_0x20[0x40];
    UnkHitTracks_l9315b4* tracks;  // 0x60
    u8 pad_0x68[0x4];
    CVector2D position;  // 0x6c
    u8 pad_0x74[0x20];
    u8 flags;  // 0x94
    u8 pad_0x95[0x3];
    void* object;  // 0x98
};
static_assert(__builtin_offsetof(UnkHitMsg_l9315b4, flags) == 0x94, "UnkHitMsg_l9315b4 placeholder layout");
static_assert(__builtin_offsetof(UnkHitMsg_l9315b4, object) == 0x98, "UnkHitMsg_l9315b4 placeholder layout");

// The weapon movement a victim may have (+0x10 of what fn_710032df00 returns).
struct UnkWeapon_l9315b4 : ReflectedObject {
    u8 pad_0x8[0xe6];
    u8 ignore_cannon_impact_during_melee;  // 0xee
};
static_assert(__builtin_offsetof(UnkWeapon_l9315b4, ignore_cannon_impact_during_melee) == 0xee, "UnkWeapon_l9315b4 placeholder layout");

struct UnkWeaponHolder_l9315b4 {
    u8 pad_0x0[0x10];
    UnkWeapon_l9315b4* weapon;  // 0x10
};
UnkWeaponHolder_l9315b4* fn_710032df00(UnkActor* actor);

// The owner's +0x1f8, with the collision mask the line test uses.
struct UnkCollisionOwner_l9315b4 {
    u8 pad_0x0[0x3c8];
    u32 mask;
};

// A segment: its two ends and the vector between them.
struct UnkSegment_l9315b4 {
    CVector2D start;
    CVector2D end;
    CVector2D delta;

    UnkSegment_l9315b4(const CVector2D& s, const CVector2D& e) : start(s), end{e.x, e.y}, delta(e - s) {}
};

static const u64 kMeleeDamageId = 0xeca5efb02baf9968;

u32 fn_71009315b4(UnkMelee_l9315b4* self, UnkHitMsg_l9315b4* msg) {
    if (msg->kind == 0 && msg->source && msg->source->victim &&
        fn_710092faa4(reinterpret_cast<UnkMeleeBlocker_l92faa4*>(self), msg->source->victim, msg->object))
        return 3;
    if (fn_7100931804(reinterpret_cast<UnkMelee2_ovb0041*>(self), reinterpret_cast<UnkMeleeHitMsg_ovb0041*>(msg)))
        return 4;

    UnkAnimationComponent* animation = static_cast<UnkAnimationComponent*>(self->owner->field_0x220);
    if (fn_710117b348(animation, fn_7100d19258()) && msg->tracks) {
        u32 result = 0;
        for (UnkHitTrack_l9315b4* track : *msg->tracks) {
            if (track->id != kMeleeDamageId)
                continue;
            bool hit = true;
            if (msg->flags & 8) {
                UnkTree* tree = static_cast<UnkTree*>(g_unk_7101d47310->field_0x608->field_0x820);
                UnkActor* owner = self->owner;
                const UnkSegment_l9315b4 segment(CVector2D{owner->field_0x44, owner->field_0x54}, msg->position);
                u32 mask = static_cast<UnkCollisionOwner_l9315b4*>(owner->field_0x1f8)->mask;
                hit = fn_7100d5c518(tree, mask, reinterpret_cast<const UnkBox*>(&segment), nullptr, 2);
            }
            if (msg->source && msg->source->victim && hit) {
                UnkWeaponHolder_l9315b4* holder = fn_710032df00(msg->source->victim);
                if (holder) {
                    UnkWeapon_l9315b4* weapon = holder->weapon;
                    if (weapon && fn_710009d50c(weapon->refl_GetDynamicClass(), fn_7100ab25ec()))
                        hit = weapon->ignore_cannon_impact_during_melee != 0;
                }
            }
            if (hit)
                result = 0xb;
        }
        if (result)
            return result;
    }

    animation = static_cast<UnkAnimationComponent*>(self->owner->field_0x220);
    if (animation && fn_710117b348(animation, fn_7100c13dd8()))
        fn_7100d7c828(self->owner, &g_unk_710164b288, false);
    return 0;
}
