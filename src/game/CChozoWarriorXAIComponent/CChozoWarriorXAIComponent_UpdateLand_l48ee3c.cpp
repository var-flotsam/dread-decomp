// CChozoWarriorXAIComponent's unit: after the base update, while both ends of the land attack and its
// beams are present, the four effect parts follow the two ends as a timer runs; otherwise they are
// reset.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/color/CColor4F.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CCharClassChozoWarriorXLandAttack.h"
#include "game/CChozoWarriorXAIComponent.h"
#include "game/CComponent.h"
#include "game/CFXComponent.h"
#include "game/GetScaledBoneChainMatrixById.h"
#include "game/UnkSwitchObject.h"
#include "game/UnkTU133.h"
#include "game/UnkTU134.h"
#include "game/UnkTU53.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::color::CColor4F;

struct UnkSlots;
struct UnkSelf_710048ecbc;

struct UnkTunable;

// The land attack's tunables as this function reads them.
struct UnkLandTunables_l48ee3c {
    u8 pad_0x0[0x38];
    f32 glow_offset;  // 0x38
    f32 glow_travel;  // 0x3c
    f32 beam_offset;  // 0x40
};

struct UnkLandAttack_l48ee3c {
    virtual const base::reflection::CType* GetType();
};

struct UnkLandActor_l48ee3c {
    u8 pad_0x0[0x38];
    Transform transform;  // 0x38
};

struct UnkLandEnd_l48ee3c {
    u8 pad_0x0[0x10];
    UnkLandActor_l48ee3c* actor;  // 0x10
};

struct UnkLandState_l48ee3c {
    UnkLandAttack_l48ee3c* attack;
    u8 pad_0x8[0x888];
    UnkLandEnd_l48ee3c* left;   // 0x890
    UnkLandEnd_l48ee3c* right;  // 0x898
    f32 time;                   // 0x8a0
    f32 duration;               // 0x8a4
};

struct UnkLandOwner_l48ee3c {
    u8 pad_0x0[0x280];
    UnkWorld* world;  // 0x280
};

struct UnkChozoWarriorXAI_l48ee3c {
    u8 pad_0x0[0x30];
    UnkLandOwner_l48ee3c* owner;  // 0x30
    u8 pad_0x38[0x14c58 - 0x38];
    UnkLandState_l48ee3c land;  // 0x14c58
};
static_assert(__builtin_offsetof(UnkChozoWarriorXAI_l48ee3c, land) == 0x14c58, "layout");

struct UnkLandPart_l48ee3c {
    u8 pad_0x0[0xb];
    u8 kind;
};

// The world's part with this name hash, or null when there is none or `Shown` says it is not shown.
template <bool (*Shown)(UnkObject*, u8)>
static inline UnkSwitchObject* PartOf(UnkWorld* world, u64 hash) {
    UnkPart* part = fn_7101152b90(world, hash);
    if (part && !Shown(reinterpret_cast<UnkObject*>(world), reinterpret_cast<UnkLandPart_l48ee3c*>(part)->kind))
        part = nullptr;
    return reinterpret_cast<UnkSwitchObject*>(part);
}

// The land attack's tunables; the class check's answer does not change which ones.
static inline const UnkLandTunables_l48ee3c& Tunables(UnkLandState_l48ee3c& land) {
    if (land.attack)
        fn_710009d50c(land.attack->GetType(), fn_710047d5d8());
    return reinterpret_cast<const UnkLandTunables_l48ee3c&>(g_tunable_char_class_chozo_warrior_x_land_attack);
}

static inline bool IsPresent(UnkLandEnd_l48ee3c* end) { return end && end->actor; }

void fn_710048ee3c(UnkChozoWarriorXAI_l48ee3c* self, f32 dt) {
    fn_71010c424c(reinterpret_cast<UnkParent*>(self));

    UnkWorld* world = self->owner->world;
    if (!world)
        return;
    UnkSwitchObject* leftBeam = PartOf<fn_710114e680>(world, 0x89f328dc37ac167bull);
    UnkSwitchObject* rightBeam = PartOf<fn_710114e680>(world, 0x8c9dfb3ece4e323cull);
    UnkLandState_l48ee3c& land = self->land;
    UnkSwitchObject* rightFx = PartOf<fn_710114e668>(world, 0xa0cda40259a7a253ull);
    UnkSwitchObject* leftFx = PartOf<fn_710114e668>(world, 0xa5a377e0a0458614ull);

    if (IsPresent(land.left) && IsPresent(land.right) && rightFx && leftFx) {
        land.time += dt;
        f32 t = land.time / land.duration;
        t = !(t <= 0.0f) ? (!(t >= 1.0f) ? t : 1.0f) : 0.0f;
        CColor4F color(1.0f, 1.0f, 1.0f, 1.0f);
        f32 alpha = t * 0.7f;
        color.a = alpha <= 0.0f ? 0.0f : alpha;
        f32 eased = fn_7100076020(t, "2");

        const f32 beamOffset = Tunables(land).beam_offset;
        base::math::Vector3 pos = land.right->actor->transform.GetTranslation();
        base::math::Vector3 fxPos(beamOffset + pos.x, pos.y + 0.0f, pos.z + 0.0f);
        fn_7100146d84(reinterpret_cast<UnkFxObject_ovb0041*>(rightFx), &fxPos);
        fn_7100146e60(rightFx, true);
        pos.x = Tunables(land).glow_offset + pos.x;
        pos.x += eased * Tunables(land).glow_travel;
        fn_7100145f28(leftBeam, &pos);
        fn_71001c2a2c(reinterpret_cast<UnkSlots*>(leftBeam->field_0x160), 0, &color, 0);

        pos = land.left->actor->transform.GetTranslation();
        fxPos = base::math::Vector3(pos.x - beamOffset, pos.y, pos.z);
        fn_7100146d84(reinterpret_cast<UnkFxObject_ovb0041*>(leftFx), &fxPos);
        fn_7100146e60(leftFx, true);
        pos.x -= Tunables(land).glow_offset;
        pos.x -= eased * Tunables(land).glow_travel;
        fn_7100145f28(rightBeam, &pos);
        fn_71001c2a2c(reinterpret_cast<UnkSlots*>(rightBeam->field_0x160), 0, &color, 0);
    } else {
        fn_710048ecbc(reinterpret_cast<UnkSelf_710048ecbc*>(self));
    }
}
