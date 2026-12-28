// CPlayerLifeComponent's unit (tools/tu_map.py unit 2716): reacts to a damage taken. It tells the owner's
// timeline, grab, gun and other parts about it, then either lets the owner's +0x200 part handle the damage or
// sends the movement (+0x208) the damage transition, with the hit effect and the action the damage names.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s2/UnkSpitSend.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/ActionInsertRequest.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAnimationComponent.h"
#include "game/CAutclastChargeAttack.h"
#include "game/CCentralUnitCannonBeamMovementComponent.h"
#include "game/CGrabComponent.h"
#include "game/CGunComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkFxObject_ovb0041.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkModelManager.h"
#include "game/UnkTU134.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2739.h"
#include "game/UnkTU785.h"
#include "game/UnkTimelineComponent.h"
#include "game/UnkXformNode.h"
#include "reflected/CCharClassConvertToMbOnDamageTrack.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CStrId;
using base::math::Vector3;

struct UnkGrabComponent_ovb0057;
struct UnkPlayerPart_b62a3 {
    u8 pad_0x0[0x178];
    bool field_0x178;
};
struct UnkGun_ovb0091;
struct UnkMorphBallMovement;
struct UnkLifePart_l167348;
struct UnkLifeAim_l167348;
struct UnkPlayerLife_l167aec;
struct UnkHit_l167aec;
struct UnkLifeDamage_l167348;

bool fn_710083eb28(UnkPlayerPart_b62a3*);
void fn_710083f24c(UnkPlayerPart_b62a3* self);
void CGunComponent_CancelPendingIdOrPopQueuedId(UnkGun_ovb0091* self, const CStrId& id);
void fn_7100300ebc(UnkLifePart_l167348* self, UnkLifeDamage_l167348* damage);
void fn_7100347864(UnkLifeAim_l167348* self);
void fn_7100947298(UnkMorphBallMovement* self, bool enable, f32 value);
base::math::Vector3 fn_7101158fa0(UnkPlayerLife_l167aec* self, UnkHit_l167aec* hit);
void fn_7101167aec(UnkPlayerLife_l167aec* self, UnkHit_l167aec* hit);

extern const u64 g_unk_710164d078;
extern const u64 g_unk_710164d080;
extern char g_unk_7101a87320[];
extern __attribute__((visibility("hidden"))) UnkCls_710117af10* g_unk_7172a0a1a0;

// The default request: no action, the default time and start, no insert flags and the mask of all timeline
// layers.
static inline ActionInsertRequest DefaultRequest() {
    return ActionInsertRequest(ActionInsertRequest::DefaultTime(), ActionInsertRequest::DefaultStart(),
                               base::global::timeline::AllLayers().bits);
}

// A 64-bit word at a 4-byte aligned offset.
typedef u64 UnkU64Align4_l167348 __attribute__((aligned(4)));

// CSamusMovementState::CParams (vtable g_unk_7101a22cb8), given the vtable of the state it asks for.
struct UnkLifeParams_l167348 {
    void* vtable;
    ActionInsertRequest request;  // 0x8
    u32 field_0x38;
    UnkU64Align4_l167348 field_0x3c;
    u32 field_0x44;

    explicit UnkLifeParams_l167348(void** stateVtable)
        : vtable(g_unk_7101a22cb8 + 2), request(DefaultRequest()) {
        field_0x38 = 3;
        field_0x3c = 0;
        field_0x44 = 0;
        vtable = stateVtable + 2;
    }
};
static_assert(sizeof(UnkLifeParams_l167348) == 0x48, "layout");

struct UnkLifeDamage_l167348 {
    u8 pad_0x0[0x26];
    bool field_0x26;
    bool field_0x27;
    u8 pad_0x28[0x44];
    Vector3 position;  // 0x6c
    u8 pad_0x78[0x28];
    CStrId action;  // 0xa0
    u8 pad_0xa8[0x10];
    void* field_0xb8;
    u8 pad_0xc0[0x8];
    s32 kind;  // 0xc8
    u8 pad_0xcc[0x4];
    f32 field_0xd0;

    bool IsKind3To5() const { return static_cast<u32>(kind - 3) < 3; }
};
static_assert(__builtin_offsetof(UnkLifeDamage_l167348, kind) == 0xc8, "layout");

struct UnkLifeBody_l167348 {
    void** vtable;
    u8 pad_0x8[0x7c0];
    f32 field_0x7c8;
    u8 pad_0x7cc[0x18d0 - 0x7cc];
    bool field_0x18d0;

    // Whether it handles the damage.
    bool vf_0x3c8(UnkLifeDamage_l167348* damage) {
        return reinterpret_cast<bool (*)(UnkLifeBody_l167348*, UnkLifeDamage_l167348*)>(vtable[0x3c8 / 8])(this,
                                                                                                           damage);
    }
};
static_assert(__builtin_offsetof(UnkLifeBody_l167348, field_0x18d0) == 0x18d0, "layout");

struct UnkLifeMovementState_l167348 {
    u8 pad_0x0[0x10];
    s32 id;
};

struct UnkLifeMovement_l167348 {
    void** vtable;
    u8 pad_0x8[0xf1];
    bool field_0xf9;
    u8 pad_0xfa[0x2d08 - 0xfa];
    UnkLifeMovementState_l167348* state;  // 0x2d08
    u8 pad_0x2d10[0x51a4 - 0x2d10];
    bool field_0x51a4;

    bool vf_0x3b8() { return reinterpret_cast<bool (*)(UnkLifeMovement_l167348*)>(vtable[0x3b8 / 8])(this); }
    void Request(UnkLifeParams_l167348* params) {
        fn_710031433c(reinterpret_cast<UnkAccessTarget_la70e48*>(this), params);
    }
};
static_assert(__builtin_offsetof(UnkLifeMovement_l167348, state) == 0x2d08, "layout");
static_assert(__builtin_offsetof(UnkLifeMovement_l167348, field_0x51a4) == 0x51a4, "layout");

struct UnkLifeOwner_l167348 {
    void** vtable;
    u8 pad_0x8[0x30];
    Transform xform;  // 0x38
    u8 pad_0x94[0x200 - 0x94];
    UnkLifeBody_l167348* body;          // 0x200
    UnkLifeMovement_l167348* movement;  // 0x208
    UnkMorphBallMovement* morph;        // 0x210
    u8 pad_0x218[0x8];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x38];
    UnkGrabComponent_ovb0057* grab;  // 0x260
    u8 pad_0x268[0x40];
    UnkPlayerPart_b62a3* gun;  // 0x2a8
    UnkLifeAim_l167348* aim;  // 0x2b0
    u8 pad_0x2b8[0x28];
    UnkLifePart_l167348* field_0x2e0;
};
static_assert(__builtin_offsetof(UnkLifeOwner_l167348, body) == 0x200, "layout");
static_assert(__builtin_offsetof(UnkLifeOwner_l167348, field_0x2e0) == 0x2e0, "layout");

struct UnkLifeDef_l167348 {
    u8 pad_0x0[0x60];
    CStrId hitAction;  // 0x60
};

struct UnkPlayerLife_l167348 {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkLifeOwner_l167348* owner;  // 0x30
    u8 pad_0x38[0x300 - 0x38];
    CStrId hitAction;  // 0x300
    u8 pad_0x308[0x20];
    CFilePathStrId hitFx;  // 0x328
    u8 pad_0x330[0x19];
    bool field_0x349;
    u8 pad_0x34a[0x6];
    u8 lastDamage[0x100];  // 0x350
    u8 pad_0x450[0x8];
    UnkLifeDef_l167348* def;  // 0x458
};
static_assert(__builtin_offsetof(UnkPlayerLife_l167348, hitFx) == 0x328, "layout");
static_assert(__builtin_offsetof(UnkPlayerLife_l167348, def) == 0x458, "layout");

// The blend into the hit action while the action named by g_unk_7172a0a1a0 plays.
static constexpr AnimTime kShortHitBlend = {-0.12f, kAnimTimeSeconds};

static inline UnkModelManager* ModelManager() {
    UnkModelManager* manager = g_unk_71726b0cd8;
    if (!manager) {
        manager = static_cast<UnkModelManager*>(AllocateObject(0x1e8, 0x3f));
        fn_71011a870c(manager);
        g_unk_71726b0cd8 = manager;
    }
    return manager;
}

// Plays the effect at `path` once at the given place.
static inline void PlayFx(UnkModelManager* manager, const CFilePathStrId* path, Vector3 position, Vector3 rotation,
                          Vector3 scale) {
    if (UnkFxObject_ovb0041* fx = fn_71003b7db0(manager, path, false, true)) {
        fx->vtable->set_position(fx, &position);
        fx->vtable->set_rotation(fx, &rotation);
        fx->vtable->set_scale(fx, &scale);
        fn_7100146dac(reinterpret_cast<UnkSwitchObject*>(fx), true);
        fx->vtable->set_loop(fx, false);
        fx->vtable->set_speed(fx, 1.0f);
        fn_71011a9bb4(manager, fx);
    }
}

void fn_7101167348(UnkPlayerLife_l167348* self, UnkLifeDamage_l167348* damage) {
    bool strong = damage->IsKind3To5();
    fn_7100d7c828(reinterpret_cast<UnkActor*>(self->owner), strong ? &g_unk_710164d078 : &g_unk_710164d080, false);
    if (self->owner->grab && fn_710113d83c(self->owner->grab))
        fn_710113b8cc(self->owner->grab);
    if (self->owner->gun) {
        if (self->owner->gun->field_0x178)
            fn_7100839b00(reinterpret_cast<char*>(self->owner->gun), false);
        if (fn_710083eb28(self->owner->gun))
            fn_710083f24c(self->owner->gun);
    }
    if (UnkLifePart_l167348* part = self->owner->field_0x2e0)
        fn_7100300ebc(part, damage);
    if (UnkLifeAim_l167348* aim = self->owner->aim)
        fn_7100347864(aim);
    if (UnkAnimationComponent* animation = self->owner->animation) {
        if (fn_710117b348(animation, CCharClassConvertToMbOnDamageTrack::refl_GetClass()))
            fn_7100df3418(g_unk_7101d47310, true, false, nullptr);
    }

    if (self->owner->body && self->owner->body->vf_0x3c8(damage)) {
        if (self->owner->body && damage->field_0xb8 == g_unk_71726dbf68)
            self->owner->body->field_0x18d0 = true;
        UnkLifeOwner_l167348* owner = self->owner;
        if (!owner->movement || !owner->movement->field_0x51a4 || !damage->field_0x27 || !owner->body)
            return;
        // Worked out as fn_7101167aec does, though nothing here reads it.
        Vector3 direction = owner->xform.GetAngle();
        if (!self->owner->movement || !self->owner->movement->vf_0x3b8())
            direction = fn_7101158fa0(reinterpret_cast<UnkPlayerLife_l167aec*>(self),
                                      reinterpret_cast<UnkHit_l167aec*>(damage));
        self->field_0x349 = true;
        fn_7100400364(reinterpret_cast<UnkWeaponDamage_ovb0054*>(self->lastDamage),
                      reinterpret_cast<UnkWeaponDamage_ovb0054*>(damage));
        return;
    }

    if (!self->owner->animation)
        return;
    UnkLifeParams_l167348 params(reinterpret_cast<void**>(g_unk_7101a87320));
    if (damage->action.data != &g_string_pool->empty) {
        params.request.action = damage->action.data->Key();
        if (UnkPlayerPart_b62a3* gun = self->owner->gun)
            CGunComponent_CancelPendingIdOrPopQueuedId(reinterpret_cast<UnkGun_ovb0091*>(gun),
                                                       GameManagerIdTable().field_0x1240);
    } else {
        const CStrId* action = &self->def->hitAction;
        if (damage->IsKind3To5()) {
            if (self->hitAction.data != &g_string_pool->empty)
                action = &self->hitAction;
            if (self->hitFx.data != &g_file_path_pool->empty)
                PlayFx(ModelManager(), &self->hitFx, damage->position, Vector3(0.0f, 0.0f, 0.0f),
                       Vector3(1.0f, 1.0f, 1.0f));
        }
        if (action->data != &g_string_pool->empty) {
            u32 insertFlags = damage->field_0x26 ? 10 : 2;
            params.request.action = action->data->Key();
            params.request.insertFlags.bits = insertFlags;
            bool special = CAnimationComponent_IsPlayingActionNameContaining(
                reinterpret_cast<UnkStruct_710117af10*>(self->owner->animation), &g_unk_7172a0a1a0, false);
            ActionBlendTime time = ActionInsertRequest::DefaultTime();
            if (special) {
                time.bone_mask_id = kNoBoneMask;
                time.time = kShortHitBlend;
            }
            params.request.time = time;
        }
    }
    if (UnkMorphBallMovement* morph = self->owner->morph)
        fn_7100947298(morph, false, -1.0f);
    if (UnkLifeMovement_l167348* movement = self->owner->movement) {
        if (movement->state && movement->state->id == 9) {
            if (movement->field_0xf9) {
                UnkLifeParams_l167348 leave(reinterpret_cast<void**>(g_unk_7101a22ce8));
                self->owner->movement->Request(&leave);
            } else {
                UnkLifeParams_l167348 leave(g_unk_7101a22d18);
                self->owner->movement->Request(&leave);
            }
        }
        f32 value = damage->field_0xd0;
        if (value > 0.0f && self->owner->body)
            self->owner->body->field_0x7c8 = value;
        self->owner->movement->Request(&params);
    }
    if (damage->field_0x27)
        fn_7101167aec(reinterpret_cast<UnkPlayerLife_l167aec*>(self), reinterpret_cast<UnkHit_l167aec*>(damage));
}
