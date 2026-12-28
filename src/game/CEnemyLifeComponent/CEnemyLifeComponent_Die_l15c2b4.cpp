// CEnemyLifeComponent's unit: the enemy dies of a hit. Notes how it died, plays the death animation that fits the
// hit, stops the owner and takes it off its team, then plays the player's melee kill effect and sound.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/global/timeline/CEvent.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/ActionInsertRequest.h"
#include "game/CAnimationComponent.h"
#include "game/CAutclastChargeAttack.h"
#include "game/CEnemyLifeComponent.h"
#include "game/CLifeComponent.h"
#include "game/CMovementComponent.h"
#include "game/CPullableGrapplePointComponent.h"
#include "game/CTeamManager/CTunableTeamManager.h"
#include "game/UnkActionSend.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkBufferStringPool.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkModelManager.h"
#include "game/UnkMovementVec_71010d08d4.h"
#include "game/UnkSwitchObject.h"
#include "game/UnkTU134.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2739.h"
#include "game/UnkTrackRecord_ovb0082.h"
#include "game/UnkXformNode.h"
#include "game/sound/UnkSoundDesc.h"
#include "reflected/CCharClassMeleeComponent.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CRntString;
using base::global::CStrId;
using base::global::timeline::AllLayers;
using base::math::Vector3;
using base::reflection::ReflectedObject;

extern "C" f32 atan2f(f32 y, f32 x);

struct UnkDyingAi_l15c2b4;
struct UnkDeathHit_l15c2b4;

struct UnkDyingAiVtable_l15c2b4 {
    void* unk_0x0[0x7e];
    void (*on_death)(UnkDyingAi_l15c2b4* self, UnkDeathHit_l15c2b4* hit);  // 0x3f0
    void (*after_death)(UnkDyingAi_l15c2b4* self);                         // 0x3f8
};

struct UnkDyingAi_l15c2b4 {
    UnkDyingAiVtable_l15c2b4* vtable;

    void OnDeath(UnkDeathHit_l15c2b4* hit) { vtable->on_death(this, hit); }
    void AfterDeath() { vtable->after_death(this); }
};

struct UnkDyingMovement_l15c2b4 : ReflectedObject {
    u8 pad_0x8[0xf9 - 0x8];
    bool in_air;  // 0xf9
};
static_assert(__builtin_offsetof(UnkDyingMovement_l15c2b4, in_air) == 0xf9, "layout");

struct UnkDyingActor_l15c2b4 {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
    u8 pad_0x94[0x1f0 - 0x94];
    UnkDyingMovement_l15c2b4* movement;  // 0x1f0
    u8 pad_0x1f8[0x220 - 0x1f8];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x240 - 0x228];
    UnkDyingAi_l15c2b4* ai;  // 0x240
};
static_assert(__builtin_offsetof(UnkDyingActor_l15c2b4, ai) == 0x240, "layout");

struct UnkDeathInstigator_l15c2b4 {
    u8 pad_0x0[0x10];
    UnkDyingActor_l15c2b4* actor;  // 0x10
};

struct UnkDeathHit_l15c2b4 {
    u8 pad_0x0[0x8];
    UnkDeathInstigator_l15c2b4* instigator;  // 0x8
    u8 pad_0x10[0x48 - 0x10];
    bool keep_animation;  // 0x48: no death animation is played
    u8 pad_0x49[0x6c - 0x49];
    Vector3 position;   // 0x6c
    Vector3 direction;  // 0x78
    u8 pad_0x84[0x94 - 0x84];
    u32 known;  // 0x94: what is known of the hit
    u8 pad_0x98[0xb4 - 0x98];
    u32 flags;  // 0xb4
};
static_assert(__builtin_offsetof(UnkDeathHit_l15c2b4, flags) == 0xb4, "layout");

// The enemy's life definition, with the animations of its deaths.
struct UnkDeathAnims_l15c2b4 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual const CStrId& GetDeadAnim(UnkDyingActor_l15c2b4* actor);  // 0x40
    u8 pad_0x8[0x78 - 0x8];
    CStrId dead_back;           // 0x78
    CStrId dead_air;            // 0x80
    CStrId dead_air_back;       // 0x88
    CStrId dead_melee;          // 0x90
    CStrId dead_no_instigator;  // 0x98
};
static_assert(__builtin_offsetof(UnkDeathAnims_l15c2b4, dead_no_instigator) == 0x98, "layout");

struct UnkEnemyLife_l15c2b4 {
    u8 pad_0x0[0x30];
    UnkDyingActor_l15c2b4* actor;  // 0x30
    u8 pad_0x38[0x110 - 0x38];
    u32 hit_flags;  // 0x110
    u8 pad_0x114[0x248 - 0x114];
    u8 death_flags;  // 0x248
    u8 pad_0x249[0x260 - 0x249];
    UnkDeathAnims_l15c2b4* anims;  // 0x260
};
static_assert(__builtin_offsetof(UnkEnemyLife_l15c2b4, anims) == 0x260, "layout");

// How the enemy died (UnkEnemyLife_l15c2b4::death_flags).
enum : u8 {
    kDiedInCrazyTrack = 1,
    kDeathFlag2 = 2,
    kDeathFlag4 = 4,
    kDeathFlag8 = 8,
};

// What is known of the hit (UnkDeathHit_l15c2b4::known).
enum : u32 {
    kHitPositionKnown = 0x8,
    kHitDirectionKnown = 0x20,
};

struct UnkKillerMelee_l15c2b4 {
    u8 pad_0x0[0x10];
    ReflectedObject* def;  // 0x10
};

struct UnkKiller_l15c2b4 {
    u8 pad_0x0[0x2f8];
    UnkKillerMelee_l15c2b4* melee;  // 0x2f8
};

// The effect object the model manager hands out.
struct UnkMeleeKillFx_l15c2b4 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void SetPosition(const Vector3* v);
    virtual void SetRotation(const Vector3* v);
    virtual void SetScale(const Vector3* v);
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60();
    virtual void vf_0x68();
    virtual void vf_0x70();
    virtual void vf_0x78();
    virtual void vf_0x80();
    virtual void vf_0x88();
    virtual void SetLoop(bool loop);
    virtual void SetSpeed(f32 speed);
};

// The animation track the death actions play on.
static const u64 kDeathTrack = 0xf4061ff25a2163d6;

// Not static: a static one would be handed the pointer, which turns its comparison round.
inline bool IsEmpty_l15c2b4(const CStrId& id) {
    return id.data == &g_string_pool->empty;
}

inline bool IsEmpty_l15c2b4(const CFilePathStrId& path) {
    return path.data == &g_file_path_pool->empty;
}

// The id's text as a string, counting the read.
static inline const CRntString& UseText(const CStrId& id) {
    ++id.data->reads;
    return id.data->String();
}

// The prefixes of the action names of an enemy that has one for each side it faces.
static inline const CStrId& RightPrefix() { return GameManagerIdTable().field_0x1df0; }
static inline const CStrId& LeftPrefix() { return GameManagerIdTable().field_0x15f0; }

static inline char* TeamManager_l15c2b4() {
    char* manager = g_unk_71726b2398;
    if (!manager) {
        manager = static_cast<char*>(AllocateObject(0x108, 0x3f));
        fn_71011a664c(manager);
        g_unk_71726b2398 = manager;
    }
    return manager;
}

static inline UnkModelManager* ModelManager_l15c2b4() {
    UnkModelManager* manager = g_unk_71726b0cd8;
    if (!manager) {
        manager = static_cast<UnkModelManager*>(AllocateObject(0x1e8, 0x3f));
        fn_71011a870c(manager);
        g_unk_71726b0cd8 = manager;
    }
    return manager;
}

static inline bool IsInAir(UnkDyingMovement_l15c2b4* movement) {
    return movement && (movement->in_air || fn_71010d0e38(reinterpret_cast<UnkMovement_71010d0e38*>(movement)));
}

// The movement as a CSideEnemyMovement, or null when it is not one.
static inline ReflectedObject* SideMovement(ReflectedObject* movement) {
    if (!movement)
        return nullptr;
    return fn_710009d50c(movement->refl_GetDynamicClass(), fn_71009b57c4()) ? movement : nullptr;
}

// Whether the hit came from the side the owner has its back to.
static inline bool HitInTheBack(UnkEnemyLife_l15c2b4* self, UnkDeathHit_l15c2b4* hit) {
    return (self->actor->xform.GetAngle().y > 0.0f && hit->position.x < self->actor->xform.m[0][3]) ||
           (self->actor->xform.GetAngle().y < 0.0f && hit->position.x > self->actor->xform.m[0][3]);
}

// The player's melee definition, or null.
static inline CCharClassMeleeComponent* PlayerMeleeDef() {
    UnkKiller_l15c2b4* player = reinterpret_cast<UnkKiller_l15c2b4*>(fn_7100dec788(g_unk_7101d47310));
    if (!player || !player->melee)
        return nullptr;
    ReflectedObject* def = player->melee->def;
    if (!def || !fn_710009d50c(def->refl_GetDynamicClass(), CCharClassMeleeComponent::refl_GetClass()))
        return nullptr;
    return reinterpret_cast<CCharClassMeleeComponent*>(def);
}

static inline void SpawnEffect(UnkModelManager* manager, const CFilePathStrId* path, Vector3 position, Vector3 angles,
                               Vector3 scale) {
    UnkFxObject_ovb0041* object = fn_71003b7db0(manager, path, 0, 1);
    if (object) {
        UnkMeleeKillFx_l15c2b4* fx = reinterpret_cast<UnkMeleeKillFx_l15c2b4*>(object);
        fx->SetPosition(&position);
        fx->SetRotation(&angles);
        fx->SetScale(&scale);
        fn_7100146dac(reinterpret_cast<UnkSwitchObject*>(object), true);
        fx->SetLoop(false);
        fx->SetSpeed(1.0f);
        fn_71011a9bb4(manager, object);
    }
}

void fn_710115c2b4(UnkEnemyLife_l15c2b4* self, u32 kind, UnkDeathHit_l15c2b4* hit) {
    self->hit_flags = hit->flags;
    if (UnkAnimationComponent* animation = self->actor->animation) {
        if (fn_710117b348(animation, fn_7100cf3508()))
            self->death_flags |= kDiedInCrazyTrack;
        if (hit->flags & 0x100)
            self->death_flags |= kDeathFlag2;
        if ((self->death_flags & kDiedInCrazyTrack) || (hit->flags & 0x880))
            self->death_flags |= kDeathFlag8;
        if (hit->flags & 0x2008000)
            self->death_flags |= kDeathFlag4;

        if (!hit->keep_animation) {
            // The death action the current track names, else the first one that fits the hit and that the
            // definition names.
            UnkTrackQuery query = {fn_7100d2ee28(), nullptr, -1.0f};
            if (self->actor->animation)
                fn_710117b08c(self->actor->animation, &query);
            if (query.result) {
                ActionInsertRequest request(g_action_blend_time_default, g_anim_time_ref_start, AllLayers().bits);
                reinterpret_cast<UnkTrackRecord_ovb0082*>(query.result)->vf_0x18(&request);
                CAnimationComponent_SendActionRequestRecordToTrack(
                    reinterpret_cast<UnkStruct_7101176ea8*>(self->actor->animation),
                    reinterpret_cast<const UnkRequest_7101176ea8*>(&request), kDeathTrack);
            } else {
                bool sent = false;
                if (!hit->instigator || !hit->instigator->actor) {
                    if (!IsEmpty_l15c2b4(self->anims->dead_no_instigator))
                        sent = UnkSendAction(self->actor->animation, self->anims->dead_no_instigator.data->Key(),
                                             kDeathTrack, 0, AllLayers().bits);
                }
                if (!sent && (hit->flags & 0x40800)) {
                    if (!IsEmpty_l15c2b4(self->anims->dead_melee))
                        sent = UnkSendAction(self->actor->animation, self->anims->dead_melee.data->Key(), kDeathTrack,
                                             0, AllLayers().bits);
                }
                if (!sent && IsInAir(self->actor->movement)) {
                    if (!IsEmpty_l15c2b4(self->anims->dead_air_back) && (hit->known & kHitPositionKnown) &&
                        HitInTheBack(self, hit))
                        sent = UnkSendAction(self->actor->animation, self->anims->dead_air_back.data->Key(),
                                             kDeathTrack, 0, AllLayers().bits);
                    if (!sent && !IsEmpty_l15c2b4(self->anims->dead_air))
                        sent = UnkSendAction(self->actor->animation, self->anims->dead_air.data->Key(), kDeathTrack, 0,
                                             AllLayers().bits);
                }
                if (!sent && !IsEmpty_l15c2b4(self->anims->dead_back) && (hit->known & kHitPositionKnown) &&
                    HitInTheBack(self, hit))
                    sent = UnkSendAction(self->actor->animation, self->anims->dead_back.data->Key(), kDeathTrack, 0,
                                         AllLayers().bits);
                if (!sent && !IsEmpty_l15c2b4(self->anims->GetDeadAnim(self->actor))) {
                    if (SideMovement(self->actor->movement)) {
                        UnkDeathAnims_l15c2b4* anims = self->anims;
                        UnkSendAction(self->actor->animation, anims->GetDeadAnim(self->actor).data->Key(), kDeathTrack,
                                      0, AllLayers().bits);
                        goto played;
                    }
                    // Any other enemy may have the action once for each side it faces.
                    u64 side_action;
                    {
                        const CStrId& prefix =
                            self->actor->xform.GetAngle().y >= 0.0f ? RightPrefix() : LeftPrefix();
                        const CRntString& side = UseText(prefix);
                        CRntString name = CRntString_Concat(&side, &UseText(self->anims->GetDeadAnim(self->actor)));
                        fn_7100066630(&side_action, &name);
                    }
                    if (fn_7101176e78(reinterpret_cast<UnkStruct_7101176ea8*>(self->actor->animation),
                                      reinterpret_cast<void*>(side_action), nullptr))
                        UnkSendAction(self->actor->animation, side_action, kDeathTrack, 0, AllLayers().bits);
                    else
                        UnkSendAction(self->actor->animation, self->anims->GetDeadAnim(self->actor).data->Key(),
                                      kDeathTrack, 0, AllLayers().bits);
                played:;
                }
            }
        }
    }

    if (UnkDyingMovement_l15c2b4* movement = self->actor->movement) {
        Vector3 stop(0.0f, 0.0f, 0.0f);
        fn_71010d08d4(reinterpret_cast<UnkMovement_71010d08d4*>(movement),
                      reinterpret_cast<const UnkMovementVec_71010d08d4*>(&stop), true);
    }
    fn_71011a73bc(TeamManager_l15c2b4(), reinterpret_cast<UnkRemovedValue_b60*>(self->actor));
    if (UnkDyingAi_l15c2b4* ai = self->actor->ai)
        ai->OnDeath(hit);

    // The effect and the sound of a melee kill, both as the player's melee definition names them.
    const u32 known = kHitPositionKnown | kHitDirectionKnown;
    if ((self->death_flags & kDiedInCrazyTrack) && (self->hit_flags & 0x8000400) && (hit->known & known) == known) {
        if (CCharClassMeleeComponent* melee = PlayerMeleeDef()) {
            if (!IsEmpty_l15c2b4(melee->sMeleeKillFX)) {
                f32 back_x = -hit->direction.x;
                f32 back_y = -hit->direction.y;
                SpawnEffect(ModelManager_l15c2b4(), &melee->sMeleeKillFX, hit->position,
                            Vector3(0.0f, 0.0f, atan2f(back_y, back_x)), Vector3(1.0f, 1.0f, 1.0f));
            }
            if (!IsEmpty_l15c2b4(melee->sMeleeKillSound)) {
                static UnkSoundDesc s_kill_sound;
                s_kill_sound.kind.field_0x0 = 0;
                s_kill_sound.path = melee->sMeleeKillSound;
                s_kill_sound.field_0x6d = true;
                s_kill_sound.field_0x38 = 1.0f;
                s_kill_sound.field_0x3c = 400.0f;
                s_kill_sound.field_0x40 = 3000.0f;
                s_kill_sound.field_0x44 = 1.1f;
                fn_7100d7c374(reinterpret_cast<UnkEntityWithSound*>(self->actor), &s_kill_sound, &CStrId::Empty(),
                              false, true, true);
            }
        }
    }

    fn_710116064c(reinterpret_cast<UnkLifeBase_A5_b63*>(self), kind, reinterpret_cast<UnkHitInfo_A5_b63*>(hit));
    if (UnkDyingAi_l15c2b4* ai = self->actor->ai)
        ai->AfterDeath();
    fn_710082d0ac(reinterpret_cast<UnkPickList_ovb0094*>(g_unk_7172a09b98), self);
}
