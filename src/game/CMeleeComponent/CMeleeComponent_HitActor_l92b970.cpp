// build-flags: debug-info
// CMeleeComponent's unit (unit 1421): a melee hit reaches an actor. Asks the actor's own components in turn how it takes the
// hit, damages it, starts the hit effect and the attacker's follow-up action, and sets up the camera. Returns the reaction.
#include <float.h>
#include <math.h>
#include <stdio.h>

#include <algorithm>

#include "base/FixedVector.h"
#include "base/UnkCloneHelpers.h"
#include "base/UnkDestructors.h"
#include "base/UnkMatrix44Words.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/global/timeline/TLayers.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "base/math/UnkZeroVector3.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/AnimTime.h"
#include "game/CAbilityComponent.h"
#include "game/CAbilityEnergyWave.h"
#include "game/CAnimationComponent.h"
#include "game/CAutclastChargeAttack.h"
#include "game/CCameraComponent.h"
#include "game/CFXComponent.h"
#include "game/CFrozenComponent.h"
#include "game/CInventoryComponent.h"
#include "game/CMeleeComponent.h"
#include "game/CModelUpdaterComponent.h"
#include "game/CMovementComponent.h"
#include "game/UnkAIComponent.h"
#include "game/UnkActionInsertRequest_71007121e0.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkCameraCtrl.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkFxObject_ovb0041.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkGrappleAnswer_b50.h"
#include "game/UnkGunGroups.h"
#include "game/UnkItemProperties.h"
#include "game/UnkModelManager.h"
#include "game/UnkMotionMode.h"
#include "game/UnkMovementVec_71010d08d4.h"
#include "game/UnkSluggerPos.h"
#include "game/UnkSplitInsertRequest.h"
#include "game/UnkStruct_71007142e8.h"
#include "game/UnkTU0.h"
#include "game/UnkTU1141.h"
#include "game/UnkTU134.h"
#include "game/UnkTU1370.h"
#include "game/UnkTU1501.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2702.h"
#include "game/UnkTU2739.h"
#include "game/UnkTU357.h"
#include "game/UnkTU437.h"
#include "game/UnkTU54.h"
#include "game/UnkTimelineComponent.h"
#include "game/UnkVec3fOps.h"
#include "game/UnkXformNode.h"
#include "game_s2/UnkParams.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;
using base::reflection::CClass;

struct UnkMeleeComponent_l92fc8c;
struct UnkMeleeTarget_l92fc8c;
struct UnkMeleeHit_l92fc8c;
bool fn_710092fc8c(UnkMeleeComponent_l92fc8c* self, UnkMeleeTarget_l92fc8c* target, u64 arg, UnkMeleeHit_l92fc8c* hit);
struct UnkMeleeComponent_l9304b8;
struct UnkMeleeTarget_l9304b8;
struct UnkMeleeHit_l9304b8;
bool fn_71009304b8(UnkMeleeComponent_l9304b8* self, UnkMeleeTarget_l9304b8* target, const UnkMeleeHit_l9304b8* hit);
struct UnkMeleeComponent_l92fff4;
struct UnkMeleeActor_l92fff4;
struct UnkMeleeHit_ovb0041;
bool fn_710092fff4(UnkMeleeComponent_l92fff4* self, UnkMeleeActor_l92fff4* other, const UnkMeleeHit_ovb0041* hit);
struct UnkMeleeFailComponent_l9306cc;
struct UnkMeleeFailOther_l9306cc;
bool fn_71009306cc(UnkMeleeFailComponent_l9306cc* self, UnkMeleeFailOther_l9306cc* other, u64 arg);
struct UnkMeleeBlocker_l92faa4;
bool fn_710092faa4(UnkMeleeBlocker_l92faa4* self, UnkActor* actor, void* object);
struct UnkMeleeTarget_b53;
void fn_7100929298(UnkMeleeTarget_b53* self, u32 mode);
void fn_71008c0e30(UnkStruct_71008c0c74* self);
struct UnkMelee_l92a3ac;
bool fn_710092a3ac(UnkMelee_l92a3ac* self, UnkActor* actor);
struct UnkReactMelee_l93094c;
struct UnkReactOwner_l93094c;
struct UnkReactHit_l93094c;
bool fn_710093094c(UnkReactMelee_l93094c* self, UnkReactOwner_l93094c* actor, UnkReactHit_l93094c* hit);
struct UnkMelee;
UnkGroupedGun* fn_7100931408(UnkGunGroupsOwner* self, const base::global::CStrId* id);
struct UnkSyncBlockCameraTarget;
void CSynchronizedBlockCameraCtrl_SetTarget(UnkSyncBlockCameraTarget* self, UnkWeakTarget* target);
char* fn_71010d457c(char* p0, char* p1);

const CClass* fn_7100bef52c();  // CCharClassActiveMeleeIgnorePeacefulEnemyTrack::refl_GetClass
const CClass* fn_7100c3eaec();  // CCharClassMeleeHitStopTrack::refl_GetClass
const CClass* fn_7100c26958();  // CCharClassIgnoreAutoLockOnMeleeTrack::refl_GetClass
const CClass* fn_7100827db4();  // CCharClassAIGrapplePointComponent::refl_GetClass

struct UnkRefl_fn_710034de30;
template <>
base::reflection::ReflectedObject* base::reflection::refl_FindTyped<UnkRefl_fn_710034de30>(void*);

static const u64 kFullBodyTrack = 0xf4061ff25a2163d6;

void fn_7100714700(f32 frames, void* target, const base::math::Matrix44* motion, UnkMotionMode mode);

// The speed that takes a point to another over a motion's time.
struct UnkBlendStep_ovb0048 {
    base::math::Vector3 velocity;
    base::math::Vector3 scale;
    f32 time;

    UnkBlendStep_ovb0048() {
        velocity.x = 0.0f;
        velocity.y = 0.0f;
        velocity.z = 0.0f;
        scale.x = 1.0f;
        scale.y = 1.0f;
        scale.z = 1.0f;
        time = 0.0f;
    }
};
struct UnkBlender_ovb0048;
struct UnkWeightedXform_ovb0048;
UnkBlendStep_ovb0048 fn_71010d432c(UnkBlender_ovb0048* self, f32 max_time, const UnkWeightedXform_ovb0048* target,
                                   const base::math::Vector3* from, const base::math::Matrix44* m,
                                   const base::math::Vector3* to);

// ---- The animation request with a name ----

// A request's flags. Passed by value in memory.
struct UnkMeleeFlags_l92b970 : UnkAltFlags_ovb0115 {
    UnkMeleeFlags_l92b970() {}
    UnkMeleeFlags_l92b970(const UnkMeleeFlags_l92b970& other) { value = other.value; }
};

// An ActionInsertRequest followed by the name of the action; fn_71007121e0 fills it in.
struct UnkMeleeNamedAction_l92b970 {
    union {
        UnkSplitInsertRequest request;  // 0x0
    };
    union {
        CStrId name;  // 0x30
    };

    UnkMeleeNamedAction_l92b970(CStrId id, UnkMeleeFlags_l92b970 flags, ActionBlendTime blend, AnimTimeRef from) {
        fn_71007121e0(reinterpret_cast<UnkAltNamedRequest_ovb0115*>(this), id, flags, blend, from);
    }
    ~UnkMeleeNamedAction_l92b970() { name.~CStrId(); }

    UnkMeleeNamedAction_l92b970& operator=(const UnkMeleeNamedAction_l92b970& other) {
        request = other.request;
        name = other.name;
        return *this;
    }

    void SetName(const CStrId& id) {
        name = id;
        request.action = id.data->Key();
    }
    bool IsEmpty() const { return name.data == &g_string_pool->empty; }
};

// ---- Components the function asks through their vtables ----

struct UnkMeleeFighter_l92b970;

struct UnkMeleeObject_l92b970 {
    void** vtable;

    const base::reflection::CType* GetClass() {
        return reinterpret_cast<const base::reflection::CType* (*)(UnkMeleeObject_l92b970*)>(vtable[0])(this);
    }
};

// The object as a `T` when it is of the getter's class, else null.
template <class T, const CClass* (*Getter)()>
static inline T* As(UnkMeleeObject_l92b970* object) {
    if (!object)
        return nullptr;
    return fn_710009d50c(object->GetClass(), Getter()) ? static_cast<T*>(object) : nullptr;
}

// How an actor takes the hit; 5 is what the script hears of as OnMeleeAttackBlocked.
enum UnkMeleeReaction_l92b970 : s32 {
    kReaction0 = 0,
    kReaction1 = 1,
    kReaction2 = 2,
    kReaction3 = 3,
    kReaction4 = 4,
    kBlocked = 5,
    kReaction6 = 6,
    kReaction7 = 7,
};

// The damage message (fn_71008c0c74 builds it, fn_71008c0e30 resets it).
struct UnkMeleeHitInfo_l92b970 {
    s32 id;
    Vector3 point;
    Vector3 field_0x10;
    Vector3 normal;
    u32 field_0x28;
    u32 flags;

    UnkMeleeHitInfo_l92b970& operator=(const UnkMeleeHitInfo_l92b970& other) {
        id = other.id;
        point = other.point;
        field_0x10 = other.field_0x10;
        normal = other.normal;
        field_0x28 = other.field_0x28;
        flags = other.flags;
        return *this;
    }
};
static_assert(sizeof(UnkMeleeHitInfo_l92b970) == 0x30, "layout");

struct UnkMeleeDamage_l92b970 {
    u8 pad_0x0[0x8];
    WeakHandle* source;  // 0x8
    WeakHandle* target;  // 0x10
    u8 pad_0x18[0x28 - 0x18];
    bool field_0x28;
    u8 pad_0x29[0x60 - 0x29];
    void* collider;               // 0x60
    UnkMeleeHitInfo_l92b970 hit;  // 0x68
    UnkWeakTarget* other;         // 0x98
    u8 pad_0xa0[0xb4 - 0xa0];
    u32 flags;  // 0xb4
    u8 pad_0xb8[0x100 - 0xb8];

    // It lives until the program ends, where fn_71008c1558 ends it.
    UnkMeleeDamage_l92b970() {
        fn_71008c0c74(reinterpret_cast<UnkStruct_71008c0c74*>(this));
        __cxa_atexit(reinterpret_cast<void (*)(void*)>(fn_71008c1558), this, g_unk_7101a19000);
    }
};
static_assert(__builtin_offsetof(UnkMeleeDamage_l92b970, flags) == 0xb4, "layout");

struct UnkMeleeLife_l92b970 : UnkMeleeObject_l92b970 {
    u8 pad_0x8[0x70 - 0x8];
    s32 field_0x70;
    u8 pad_0x74[0x148 - 0x74];
    bool field_0x148;
    u8 pad_0x149[0x240 - 0x149];
    u32 field_0x240;

    void TakeDamage(UnkMeleeDamage_l92b970* damage) {
        reinterpret_cast<void (*)(UnkMeleeLife_l92b970*, UnkMeleeDamage_l92b970*)>(vtable[0x188 / 8])(this, damage);
    }
};

struct UnkMeleeFrozen_l92b970 : UnkMeleeObject_l92b970 {
    s32 React(UnkMeleeFighter_l92b970* attacker, UnkMeleeHit_l92b738* hit) {
        return reinterpret_cast<s32 (*)(UnkMeleeFrozen_l92b970*, UnkMeleeFighter_l92b970*, UnkMeleeHit_l92b738*)>(
            vtable[0x178 / 8])(this, attacker, hit);
    }
    void OnReaction(s32 reaction, UnkWeakTarget* other, UnkMeleeRequest_l92b738* request, UnkMeleeHit_l92b738* hit) {
        reinterpret_cast<void (*)(UnkMeleeFrozen_l92b970*, s32, UnkWeakTarget*, UnkMeleeRequest_l92b738*,
                                  UnkMeleeHit_l92b738*)>(vtable[0x180 / 8])(this, reaction, other, request, hit);
    }
};

struct UnkMeleeBehaviour_l92b970 : UnkMeleeObject_l92b970 {
    u8 pad_0x8[0x198 - 0x8];
    bool field_0x198;
    u8 pad_0x199[0x2];
    bool field_0x19b;
    u8 pad_0x19c[0x40a - 0x19c];
    bool field_0x40a;

    s32 React(UnkMeleeFighter_l92b970* actor, UnkMeleeFighter_l92b970* attacker, UnkMeleeHit_l92b738* hit) {
        return reinterpret_cast<s32 (*)(UnkMeleeBehaviour_l92b970*, UnkMeleeFighter_l92b970*, UnkMeleeFighter_l92b970*,
                                        UnkMeleeHit_l92b738*)>(vtable[0x70 / 8])(this, actor, attacker, hit);
    }
};

// A CCharClassAIComponent, the settings an AI component runs with.
struct UnkMeleeAISettings_l92b970 : UnkMeleeObject_l92b970 {
    u8 pad_0x8[0x150 - 0x8];
    u64 grapple_id;  // 0x150
    u8 pad_0x158[0x19c - 0x158];
    bool field_0x19c;
    u8 pad_0x19d[0x240 - 0x19d];
    bool field_0x240;
};

struct UnkMeleeGrapplePoint_l92b970 : UnkMeleeObject_l92b970 {
    u8 pad_0x8[0x78 - 0x8];
    u64 id;  // 0x78
};

struct UnkMeleeAI_l92b970 : UnkMeleeObject_l92b970 {
    u8 pad_0x8[0x8];
    UnkMeleeObject_l92b970* settings;  // 0x10
    u8 pad_0x18[0x1610 - 0x18];
    UnkMeleeBehaviour_l92b970* behaviour;  // 0x1610
    u8 pad_0x1618[0x179d - 0x1618];
    bool field_0x179d;

    UnkMeleeAISettings_l92b970* Settings() { return As<UnkMeleeAISettings_l92b970, fn_7100408b2c>(settings); }
    void PickAction(s32 reaction, UnkMeleeNamedAction_l92b970* action, bool* exclusive) {
        reinterpret_cast<void (*)(UnkMeleeAI_l92b970*, s32, UnkMeleeNamedAction_l92b970*, bool*)>(vtable[0x238 / 8])(
            this, reaction, action, exclusive);
    }
    void OnMeleeHit(UnkMeleeFighter_l92b970* attacker) {
        reinterpret_cast<void (*)(UnkMeleeAI_l92b970*, UnkMeleeFighter_l92b970*)>(vtable[0x378 / 8])(this, attacker);
    }
};

struct UnkMeleeMovement_l92b970 : UnkMeleeObject_l92b970 {
    u8 pad_0x8[0x58 - 0x8];
    Vector3 velocity;  // 0x58
    u8 pad_0x64[0xf9 - 0x64];
    bool field_0xf9;
    u8 pad_0xfa[0x10c - 0xfa];
    f32 field_0x10c;
    u8 pad_0x110[0x1dc - 0x110];
    f32 field_0x1dc;
    f32 field_0x1e0;

    s32 React(UnkMeleeFighter_l92b970* attacker, UnkMeleeHit_l92b738* hit) {
        return reinterpret_cast<s32 (*)(UnkMeleeMovement_l92b970*, UnkMeleeFighter_l92b970*, UnkMeleeHit_l92b738*)>(
            vtable[0x2c8 / 8])(this, attacker, hit);
    }
};

struct UnkMeleePlayerMovement_l92b970 : UnkMeleeObject_l92b970 {
    u8 pad_0x8[0xf9 - 0x8];
    bool field_0xf9;
    u8 pad_0xfa[0x233c - 0xfa];
    f32 field_0x233c;
};

struct UnkMeleeCollision_l92b970 {
    u8 pad_0x0[0x30];
    UnkMeleeFighter_l92b970* owner;
};

struct UnkMeleeModel_l92b970 {
    u8 pad_0x0[0x60];
    f32 radius;
};

struct UnkMeleeGunComponent_l92b970 {
    u8 pad_0x0[0x680];
    WeakHandle* field_0x680;
    u8 pad_0x688[0x691 - 0x688];
    bool field_0x691;

    void* Target_0x680() const { return field_0x680 ? field_0x680->target : nullptr; }
};

// What holds an enemy's CCharClassEnemyLifeComponent and its damage scale.
struct UnkMeleeDamageScale_l92b970 {
    u8 pad_0x0[0x10];
    UnkMeleeObject_l92b970* life;
    u8 pad_0x18[0x54 - 0x18];
    f32 field_0x54;
};

struct UnkMeleeFighter_l92b970 {
    void** vtable;
    u8 pad_0x8[0x30 - 0x8];
    CStrId name;          // 0x30
    Transform transform;  // 0x38
    u8 pad_0x94[0x1b8 - 0x94];
    UnkMeleeLife_l92b970* life;  // 0x1b8
    u8 pad_0x1c0[0x1d0 - 0x1c0];
    UnkMeleeDamageScale_l92b970* damage_scale;  // 0x1d0
    u8 pad_0x1d8[0x1e0 - 0x1d8];
    UnkScriptCaller* script;  // 0x1e0
    u8 pad_0x1e8[0x1f0 - 0x1e8];
    UnkMeleeMovement_l92b970* movement;  // 0x1f0
    u8 pad_0x1f8[0x208 - 0x1f8];
    UnkMeleePlayerMovement_l92b970* player_movement;  // 0x208
    u8 pad_0x210[0x218 - 0x210];
    UnkMeleeCollision_l92b970* collider;  // 0x218
    UnkAnimationComponent* animation;     // 0x220
    UnkMeleeModel_l92b970* model;         // 0x228
    void* field_0x230;
    u8 pad_0x238[0x240 - 0x238];
    UnkMeleeAI_l92b970* ai;  // 0x240
    u8 pad_0x248[0x270 - 0x248];
    UnkInventory* inventory;  // 0x270
    u8 pad_0x278[0x280 - 0x278];
    void* effects;  // 0x280
    u8 pad_0x288[0x2a0 - 0x288];
    UnkCollisionContainer* collision;   // 0x2a0
    UnkGunGroupsOwner* guns;            // 0x2a8
    UnkMeleeGunComponent_l92b970* gun;  // 0x2b0
    u8 pad_0x2b8[0x2c8 - 0x2b8];
    UnkMeleeFrozen_l92b970* frozen;  // 0x2c8

    void SetAngle(const Vector3* angle, bool now) {
        reinterpret_cast<void (*)(UnkMeleeFighter_l92b970*, const Vector3*, bool)>(vtable[0xd8 / 8])(this, angle, now);
    }
};
static_assert(__builtin_offsetof(UnkMeleeFighter_l92b970, frozen) == 0x2c8, "layout");

struct UnkMeleeSettings_l92b970 {
    u8 pad_0x0[0x58];
    bool field_0x58;
};

struct UnkMelee_l92b970 {
    u8 pad_0x0[0x30];
    UnkMeleeFighter_l92b970* owner;  // 0x30
    u8 pad_0x38[0x98 - 0x38];
    bool field_0x98;
    f32 field_0x9c;
    u8 pad_0xa0[0xe0 - 0xa0];
    base::FixedVector<UnkMeleeFighter_l92b970*, 16> hit_actors;      // 0xe0
    base::FixedVector<UnkMeleeFighter_l92b970*, 35> reached_actors;  // 0x164
    f32 field_0x280;
    UnkMeleeSettings_l92b970* settings;  // 0x288
};
static_assert(__builtin_offsetof(UnkMelee_l92b970, reached_actors) == 0x164, "layout");
static_assert(__builtin_offsetof(UnkMelee_l92b970, settings) == 0x288, "layout");

// What the hit is: the collider hit (through its weak handle) and where.
struct UnkMeleeShape_l92b970 {
    void** vtable;

    s32 MaterialOf(s32 part) { return reinterpret_cast<s32 (*)(UnkMeleeShape_l92b970*, s32)>(vtable[0x90 / 8])(this, part); }
};

struct UnkMeleeColliderHit_l92b970 {
    u8 pad_0x0[0x158];
    UnkMeleeShape_l92b970* shape;
};

struct UnkMeleeRequest_l92b970 {
    WeakHandle* collider;
    WeakHandle* other;
    UnkMeleeHitInfo_l92b970 hit;  // 0x10

    UnkMeleeColliderHit_l92b970* Collider() const {
        return reinterpret_cast<UnkMeleeColliderHit_l92b970*>(collider ? collider->target : nullptr);
    }
};

// The collider the attacker hits with.
struct UnkMeleeWeapon_l92b970 {
    void** vtable;
    u8 pad_0x8[0x38];
    CVector2D box_min;  // 0x40
    CVector2D box_max;  // 0x48
    u8 pad_0x50[0x10];
    bool dirty;  // 0x60

    void Refresh() { reinterpret_cast<void (*)(UnkMeleeWeapon_l92b970*)>(vtable[0x98 / 8])(this); }
};

struct UnkFrameTimer_l92b970 {
    u8 pad_0x0[0x30];
    f32 step;
};

// The tracks the function reads.
struct UnkMeleeActionTrack_l92b970 {
    u8 pad_0x0[0x18];
    CStrId action;     // 0x18
    bool from_player;  // 0x20
    u8 pad_0x21[0x3];
    s32 frame;  // 0x24
};

struct UnkMeleeHitStopTrack_l92b970 {
    u8 pad_0x0[0x14];
    f32 end;       // 0x14
    f32 duration;  // 0x18
};

struct UnkMeleeFlagTrack_l92b970 {
    u8 pad_0x0[0x18];
    bool value;  // 0x18
};

struct UnkMeleePresetTrack_l92b970 {
    u8 pad_0x0[0x18];
    CStrId preset;  // 0x18
};

// A direction that may be unset; constructed zeroed and unset.
struct UnkOptionalDir_l92b970 {
    CVector3D value;
    bool isSet;
    UnkOptionalDir_l92b970() : value(), isSet(false) {}
    void Set(const Vector3& dir) {
        value = CVector3D{dir.x, dir.y, dir.z};
        isSet = true;
    }
};

struct UnkDirParams_l92b970 {
    void** vtable;
    UnkOptionalDir_l92b970 dir;  // 0x8
    u32 field_0x18;
    u8 field_0x1c;
    u8 pad_0x1d[3];
    u64 field_0x20;
    u64 field_0x28;
    u8 field_0x30;
    u8 pad_0x31[3];
    u32 field_0x34;
    u8 pad_0x38;
    u8 field_0x39;
    u8 pad_0x3a;
    u8 field_0x3b;
    u8 pad_0x3c;
    u8 field_0x3d;

    UnkDirParams_l92b970() {
        field_0x20 = 0;
        field_0x28 = 0;
        field_0x30 = 0;
        vtable = g_unk_7101a25b10 + 2;
        field_0x39 = 0;
        field_0x3b = 0;
        field_0x3d = 0;
        field_0x18 = 0;
        field_0x1c = 1;
        field_0x34 = 5;
    }
};

// A CMeleeCameraCtrl: its FX preset, the direction it looks along and its tuning.
struct UnkMeleeCameraCtrl_l92b970 {
    void** vtable;
    u8 pad_0x8[0x2c0 - 0x8];
    CStrId preset;  // 0x2c0
    CVector3D dir;  // 0x2c8
    f32 field_0x2d4;
    f32 field_0x2d8;
    u8 pad_0x2dc[0x2e0 - 0x2dc];
    CStrId effect;  // 0x2e0
    u8 pad_0x2e8[0x2ec - 0x2e8];
    f32 field_0x2ec;
    f32 field_0x2f0;
    f32 field_0x2f4;
    f32 field_0x2f8;
    f32 field_0x2fc;
    f32 field_0x300;
    f32 field_0x304;
    f32 field_0x308;

    void SetPreset(const CStrId& id, const CVector3D& direction) {
        preset = id;
        dir = direction;
    }
    void SetEffect(const CStrId& id, f32 a, f32 b) {
        field_0x2d4 = a;
        field_0x2d8 = b;
        effect = id;
    }
    void SetBox() {
        field_0x2ec = 100.0f;
        field_0x2f0 = 50.0f;
        field_0x2f4 = 0.0f;
        field_0x2f8 = 100.0f;
        field_0x2fc = 50.0f;
        field_0x300 = 0.0f;
    }
};
static_assert(__builtin_offsetof(UnkMeleeCameraCtrl_l92b970, field_0x308) == 0x308, "melee camera layout");

// ---- Helpers ----

// Whether the animation runs a track of the getter's class.
template <const CClass* (*Getter)()>
static inline bool HasTrack(UnkAnimationComponent* animation) {
    return animation && fn_710117b348(animation, Getter());
}

static inline bool IsFrozen(UnkMeleeFrozen_l92b970* frozen) {
    return frozen && fn_71007f9f20(frozen);
}

static inline bool IsFrozenHard(UnkMeleeFrozen_l92b970* frozen) {
    return IsFrozen(frozen) && !fn_71007f9fd0(reinterpret_cast<UnkFrostbiteComponent*>(frozen));
}

// Adds the actor unless it is there already.
template <u32 N>
static inline void AddOnce(base::FixedVector<UnkMeleeFighter_l92b970*, N>& actors, UnkMeleeFighter_l92b970* actor) {
    UnkMeleeFighter_l92b970** end = actors.items() + actors.count;
    if (std::find(actors.items(), end, actor) == end) {
        *end = actor;
        ++actors.count;
    }
}

// How far a motion moves its root, turned by an actor's angles.
static inline Vector3 MotionOffset(const UnkStruct_71007142e8& motion, const Vector3& angle) {
    return fn_7100714d78(&motion.xform, reinterpret_cast<const base::math::Matrix44*>(&angle));
}

static inline UnkBlendStep_ovb0048 StepTo(UnkMeleeCollision_l92b970* collider, const UnkStruct_71007142e8& motion,
                                          const Vector3& from, const Vector3& to) {
    return fn_71010d432c(reinterpret_cast<UnkBlender_ovb0048*>(collider), FLT_MAX,
                         reinterpret_cast<const UnkWeightedXform_ovb0048*>(&motion), &from,
                         reinterpret_cast<const base::math::Matrix44*>(&g_unk_710164779c), &to);
}

static inline CVector3D Position(const UnkMeleeFighter_l92b970* actor) {
    return CVector3D{actor->transform.m[0][3], actor->transform.m[1][3], actor->transform.m[2][3]};
}

static inline const base::math::Matrix44& TransformOf(UnkMeleeFighter_l92b970* actor) {
    return actor->transform.GetMatrix();
}

// Which way the actor faces: its transform's third column.
static inline CVector3D Forward(UnkMeleeFighter_l92b970* actor) {
    const base::math::Matrix44& m = TransformOf(actor);
    return CVector3D{m.m[2], m.m[6], m.m[10]};
}

static inline CVector3D Scaled(const CVector3D& v, f32 s) {
    CVector3D r = {v.x * s, v.y * s, v.z * s};
    return r;
}

static inline f32 Sign(f32 value) {
    return (f32)((value > 0.0f) - (value < 0.0f));
}

static inline const CGameBBPropID& ItemId(UnkPropertyEx<>& item) {
    CGameBBPropID& qid = ItemQualifiedId(item);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(item), base::global::CStrId::Empty());
    return qid;
}

static inline bool IsReady(UnkGroupedGun* gun) {
    return reinterpret_cast<bool (*)(UnkGroupedGun*)>((*reinterpret_cast<void***>(gun))[0x30 / 8])(gun);
}

static inline UnkModelManager* ModelManager() {
    UnkModelManager* manager = g_unk_71726b0cd8;
    if (!manager) {
        manager = static_cast<UnkModelManager*>(AllocateObject(0x1e8, 0x3f));
        fn_71011a870c(manager);
        g_unk_71726b0cd8 = manager;
    }
    return manager;
}

static inline UnkFxObject_ovb0041* SpawnFx(UnkModelManager* manager, const base::global::CFilePathStrId& path,
                                           Vector3 position, Vector3 rotation, Vector3 scale) {
    UnkFxObject_ovb0041* fx = fn_71003b7db0(manager, &path, 0, 1);
    if (fx) {
        fx->vtable->set_position(fx, &position);
        fx->vtable->set_rotation(fx, &rotation);
        fx->vtable->set_scale(fx, &scale);
        fn_7100146dac(reinterpret_cast<UnkSwitchObject*>(fx), true);
        fx->vtable->set_loop(fx, false);
        fx->vtable->set_speed(fx, 1.0f);
        fn_71011a9bb4(manager, fx);
    }
    return fx;
}

// Hands the effect to the actor's effects, at a place of its own.
static inline void AttachFx(void* effects, UnkFxObject_ovb0041* fx, Vector3 position, Vector3 rotation) {
    fn_710115217c(effects, fx, 0, 4, &CStrId::Empty(), reinterpret_cast<const CVector3D&>(position),
                  reinterpret_cast<const CVector3D&>(rotation), nullptr);
}

static inline void Send(UnkStruct_7101176ea8* animation, const UnkMeleeNamedAction_l92b970& action) {
    CAnimationComponent_SendActionRequestRecordToTrack(animation, reinterpret_cast<const UnkRequest_7101176ea8*>(&action),
                                                       kFullBodyTrack);
}

// Plays the action's variant if the animation has it.
static inline bool PlayVariant(UnkStruct_7101176ea8* animation, UnkMeleeNamedAction_l92b970& action, const CStrId& variant) {
    if (!fn_7101176e78(animation, reinterpret_cast<void*>(variant.data->Key()), nullptr))
        return false;
    action.SetName(variant);
    Send(animation, action);
    return true;
}

static inline UnkMeleeActionTrack_l92b970* ActionTrack(const UnkTrackQuery& query) {
    return reinterpret_cast<UnkMeleeActionTrack_l92b970*>(query.result);
}

// Where the track's action starts: at the attacker's own frame or at a fixed one.
static inline AnimTimeRef StartOf(const UnkMeleeActionTrack_l92b970* track) {
    if (track->from_player)
        return g_anim_time_ref_from_playing_frames;
    AnimTimeRef start = {};  // absolute, in frames
    start.value = (f32)track->frame;
    return start;
}

// Takes the action and its start from the track found.
static inline void Follow(UnkMeleeNamedAction_l92b970& action, const UnkTrackQuery& query) {
    action.SetName(ActionTrack(query)->action);
    action.request.start = StartOf(ActionTrack(query));
}

// Statics of this unit that aren't reconstructed: padding that puts the damage message at its original offset.
namespace {
alignas(8) char unk_statics_0[0xf0];
char unk_statics_anchor;
}  // namespace
// CLEANUP(steering): padding: the unit's unwritten 240 bytes of statics between the function's ids and its damage message
void refl_UnkStaticsUse_710092b970(void** out) {
    out[0] = unk_statics_0;
    out[1] = &unk_statics_anchor;
}

// CLEANUP(steering): padding: the statics of a unit that has unwritten ones beside them
// CLEANUP(steering): union: UnkMeleeNamedAction_l92b970 holds its request and name in two, so a call builds them and its destructor ends the name
s32 fn_710092b970(UnkMelee_l92b738* melee, UnkMeleeActor_l92b738* target, UnkWeakTarget* other,
                  UnkMeleeRequest_l92b738* hit_request, UnkMeleeHit_l92b738* hit) {
    auto* self = reinterpret_cast<UnkMelee_l92b970*>(melee);
    auto* actor = reinterpret_cast<UnkMeleeFighter_l92b970*>(target);
    auto* request = reinterpret_cast<UnkMeleeRequest_l92b970*>(hit_request);

    UnkMeleeFighter_l92b970** hit_end = self->hit_actors.items() + self->hit_actors.count;
    if (std::find(self->hit_actors.items(), hit_end, actor) != hit_end)
        return kReaction0;

    UnkAnimationComponent* animation = actor->animation;
    UnkMeleeLife_l92b970* life = actor->life;
    UnkMeleeFrozen_l92b970* frozen = actor->frozen;
    UnkCollisionContainer* collision = self->owner->collision;
    UnkMeleeMovement_l92b970* own_movement = self->owner->movement;
    bool has_target = false;
    if (self->owner->gun && self->owner->gun->Target_0x680())
        has_target = true;

    UnkMeleeWeapon_l92b970* weapon = nullptr;
    if (collision)
        weapon = reinterpret_cast<UnkMeleeWeapon_l92b970*>(fn_71008640a4(collision, fn_710092dfd4(self->field_0x98)));
    if (weapon->dirty)
        weapon->Refresh();

    Vector3 hit_point = request->hit.point;
    CVector2D flat;
    fn_710007b430(&flat, reinterpret_cast<const CVector3D*>(&hit_point));
    s32 material = 0;
    if (request->Collider()) {
        if (UnkMeleeShape_l92b970* shape = request->Collider()->shape)
            material = shape->MaterialOf(-1);
    }
    if (life && life->field_0x70 == 2)
        return kReaction0;

    // How the actor takes it.
    s32 reaction = kReaction0;
    bool big = false;
    if (HasTrack<fn_7100d0e6e8>(animation) && !IsFrozen(frozen))
        return kReaction0;
    if (animation && fn_710117b348(animation, fn_7100cecf98()))
        reaction = fn_710092faa4(reinterpret_cast<UnkMeleeBlocker_l92faa4*>(self), reinterpret_cast<UnkActor*>(actor),
                                 request->Collider())
                       ? kReaction6
                       : kReaction0;
    if (frozen && reaction == kReaction0)
        reaction = frozen->React(self->owner, hit);
    if (reaction == kReaction0) {
        UnkMeleeAI_l92b970* ai = actor->ai;
        if (ai) {
            UnkMeleeBehaviour_l92b970* behaviour = ai->behaviour;
            reaction = behaviour->React(actor, self->owner, hit);
            big = behaviour->field_0x19b;
            if (HasTrack<fn_7100bef52c>(self->owner->animation) && reaction != kReaction2)
                return kReaction0;
        }
        if (reaction == kReaction2) {
            ai->field_0x179d = false;
        } else if (reaction == kReaction0) {
            if (UnkMeleeLife_l92b970* item = actor->life) {
                if (fn_710009d50c(item->GetClass(), fn_71008dff9c())) {
                    u32 flags = 0x800;
                    if (HasTrack<fn_7100c13dd8>(self->owner->animation))
                        flags = 0x40800;
                    if (item->field_0x240 & flags)
                        reaction = kReaction3;
                }
            }
            if (reaction == kReaction0) {
                if (UnkMeleeMovement_l92b970* projectile = actor->movement) {
                    if (fn_710009d50c(projectile->GetClass(), fn_7100ac2434()))
                        reaction = projectile->React(self->owner, hit);
                }
                if (reaction == kReaction0 && fn_7100286ad4(actor))
                    reaction = kReaction3;
            }
        }
    }

    // The sound or effect id the attacker gets, and what each reaction does.
    u64 event = -1;
    switch (reaction) {
        case kReaction1:
            event = 0x457a68ce28ac292c;
            break;
        case kReaction2:
            if (material == 4)
                event = self->field_0x98 ? 0xdbee87acb11c0c85 : 0xec7b8925c0ce2a49;
            else
                event = self->field_0x98 ? 0x36917a1f6200d604 : 0x2209eab6c26b2bb1;
            self->field_0x9c = -FLT_MAX;
            break;
        case kReaction3:
            event = 0x457a68ce28ac292c;
            fn_710092fc8c(reinterpret_cast<UnkMeleeComponent_l92fc8c*>(self),
                          reinterpret_cast<UnkMeleeTarget_l92fc8c*>(actor), reinterpret_cast<u64>(other),
                          reinterpret_cast<UnkMeleeHit_l92fc8c*>(request));
            break;
        case kReaction4:
            if (!has_target) {
                if (IsFrozen(frozen) && !fn_71007f9fd0(reinterpret_cast<UnkFrostbiteComponent*>(frozen)))
                    event = 0xbfeac346e75efe10;
                else
                    event = material == 4 ? 0x8ac0245a27828786 : 0xc9ac57fc6bd16dc1;
                fn_710092fff4(reinterpret_cast<UnkMeleeComponent_l92fff4*>(self),
                              reinterpret_cast<UnkMeleeActor_l92fff4*>(actor),
                              reinterpret_cast<const UnkMeleeHit_ovb0041*>(request));
                fn_7100929298(reinterpret_cast<UnkMeleeTarget_b53*>(self), 0);
            }
            break;
        case kBlocked:
            if (!has_target) {
                if (material == 4)
                    event = 0x8ac0245a27828786;
                else
                    event = 0xc9ac57fc6bd16dc1;
            }
            break;
        case kReaction6:
            fn_710092a3ac(reinterpret_cast<UnkMelee_l92a3ac*>(self), reinterpret_cast<UnkActor*>(actor));
            break;
        case kReaction7:
            fn_71009304b8(reinterpret_cast<UnkMeleeComponent_l9304b8*>(self),
                          reinterpret_cast<UnkMeleeTarget_l9304b8*>(actor),
                          reinterpret_cast<const UnkMeleeHit_l9304b8*>(request));
            break;
        default:
            fn_7100305088(self->owner->script, "OnMeleeAttack", g_empty_text);
            break;
    }
    if (event != u64(-1))
        fn_7100d7c828(reinterpret_cast<UnkActor*>(self->owner), &event, false);
    if (!(reaction == kReaction0))
        AddOnce(self->reached_actors, actor);
    if (IsFrozen(frozen))
        frozen->OnReaction(reaction, other, hit_request, hit);

    if (reaction == kReaction1 || reaction == kReaction2 || reaction == kBlocked) {
        if (life) {
            UnkInventory* inventory = self->owner->inventory;
            if (fn_710117b348(self->owner->animation, fn_7100c13dd8()) ||
                (inventory && fn_71011428bc(inventory, ItemId(g_unk_717275a418)))) {  // ITEM_HYPER_SUIT
                static UnkMeleeDamage_l92b970 s_damage;
                fn_71008c0e30(reinterpret_cast<UnkStruct_71008c0c74*>(&s_damage));
                f32 amount = g_tunable_ability_component.field_0x48;
                if (inventory) {
                    if (fn_71011428bc(inventory, ItemId(g_unk_717275a458)) ||  // ITEM_GRAVITY_SUIT
                        fn_71011428bc(inventory, ItemId(g_unk_717275a418)))    // ITEM_HYPER_SUIT
                        amount = g_tunable_ability_component.field_0x50;
                    else if (fn_71011428bc(inventory, ItemId(g_unk_717275a498)))  // ITEM_VARIA_SUIT
                        amount = g_tunable_ability_component.field_0x4c;
                }
                s_damage.flags = 0x40000;
                fn_71008c1538(reinterpret_cast<UnkRequest*>(&s_damage), amount);
                s_damage.collider = request->Collider();
                AssignRef(&s_damage.target, fn_7100d78378(reinterpret_cast<UnkWeakTarget*>(actor)));
                AssignRef(&s_damage.source, fn_7100d78378(reinterpret_cast<UnkWeakTarget*>(self->owner)));
                s_damage.other = other;
                s_damage.hit = request->hit;
                if (reaction == kReaction2 && !IsFrozen(frozen)) {
                    if (UnkMeleeDamageScale_l92b970* scale = actor->damage_scale) {
                        auto* enemy = static_cast<UnkMeleeLife_l92b970*>(scale->life);
                        if (enemy && fn_710009d50c(enemy->GetClass(), fn_71008b3b04()) && enemy->field_0x148 &&
                            scale->field_0x54 > 1.0f)
                            s_damage.field_0x28 = true;
                    }
                }
                life->TakeDamage(&s_damage);
            }
        }
        if (life && life->field_0x70 == 2) {
            UnkGameManager* manager = g_unk_7101d47310;
            CStrId* camera_id = &GameManagerIdTable().field_0x1780;
            CVector3D forward = Forward(self->owner);
            fn_7100e038b0(manager, camera_id, reinterpret_cast<UnkVec*>(&forward), 0);
        } else {
            const bool is_1_or_2 = reaction >= kReaction1 && reaction <= kReaction2;
            if (reaction == kBlocked && !has_target) {
                fn_7100305088(self->owner->script, "OnMeleeAttackBlocked", "b", IsFrozenHard(frozen));
                fn_71009306cc(reinterpret_cast<UnkMeleeFailComponent_l9306cc*>(self),
                              reinterpret_cast<UnkMeleeFailOther_l9306cc*>(actor), reinterpret_cast<u64>(request));
                fn_7100929298(reinterpret_cast<UnkMeleeTarget_b53*>(self), 0);
            }
            if (is_1_or_2) {
                if (reaction == kReaction2)
                    fn_710093094c(reinterpret_cast<UnkReactMelee_l93094c*>(self), reinterpret_cast<UnkReactOwner_l93094c*>(actor),
                                  reinterpret_cast<UnkReactHit_l93094c*>(request));
                else if (actor->ai)
                    actor->ai->OnMeleeHit(self->owner);

                // The effect, at the edge of the weapon's box towards the actor.
                CVector3D away = Position(actor) - Position(self->owner);
                CVector3D dir = base::math::Normalized(away);
                f32 radius = 0.0f;
                if (weapon) {
                    f32 width = weapon->box_max.x - weapon->box_min.x;
                    f32 height = weapon->box_max.y - weapon->box_min.y;
                    radius = (width > height ? width : height) * 0.5f;
                }
                if (weapon && radius > 0.0f) {
                    Vector3 swing = own_movement->velocity;
                    CVector3D place = Scaled(dir, radius) + Position(self->owner);
                    Vector3 aim(place.x, place.y, place.z);
                    Vector3 position(place.x, place.y, place.z);
                    Vector3 rotation(0.0f, 0.0f, atan2f(dir.y, dir.x));
                    if (UnkMeleeCollision_l92b970* collider = actor->collider) {
                        if (!fn_71010d0e38(reinterpret_cast<UnkMovement_71010d0e38*>(collider)) && actor->model) {
                            aim = actor->transform.GetTranslation();
                            f32 body = actor->model->radius;
                            if (radius > body)
                                aim.x = (dir.x > 0.0f ? 1.0f : -1.0f) * sqrtf(radius * radius - body * body) +
                                        self->owner->transform.m[0][3];
                            else
                                aim.x = self->owner->transform.m[0][3];
                        }
                        Vector3 at = actor->transform.GetTranslation();
                        Vector3 own = self->owner->transform.GetTranslation();
                        f32 reach = LengthSq(at - own);
                        if (LengthSq(aim - own) < reach)
                            aim = at;

                        if (actor->ai) {
                            if (UnkNavigation* navigation = fn_71010fccf8(reinterpret_cast<UnkAIComponent*>(actor->ai))) {
                                UnkDirParams_l92b970 params;
                                CVector3D towards = base::math::Normalized(Position(self->owner) - Position(actor));
                                CVector3D right = {1.0f, 0.0f, 0.0f};
                                Vector3 side(right.x, right.y, right.z);
                                params.dir.Set(base::math::Dot(towards, right) < 0.0f ? Vector3(-side.x, -side.y, -side.z)
                                                                                      : side);
                                fn_71006f4b0c(navigation, &params, 0);
                            }
                        }
                        if (self->field_0x98)
                            aim.x = swing.x * 100.0f + aim.x;

                        Vector3 pushed = swing;
                        if (animation) {
                            UnkStruct_71007142e8 motion;
                            fn_71007142e8(&motion);
                            fn_7101179d08(animation, &motion, &g_unk_717270ec18);
                            pushed = MotionOffset(motion, actor->transform.GetAngle());
                        }

                        UnkMeleeAI_l92b970* ai = collider->owner->ai;
                        if (ai && fn_710009d50c(ai->GetClass(), fn_71010f6b50()) && ai->Settings()->field_0x240 &&
                            !(self->field_0x98 && pushed.x * pushed.x + pushed.y * pushed.y + pushed.z * pushed.z > 0.1f &&
                              swing.x * pushed.x + swing.y * pushed.y + swing.z * pushed.z < 0.0f)) {
                            UnkStruct_71007142e8 motion;
                            fn_71007142e8(&motion);
                            fn_7100714700(0.01f, &motion, &g_unk_7101a1a680, UnkMotionMode(2));
                            UnkBlendStep_ovb0048 step = StepTo(collider, motion, actor->transform.GetTranslation(), aim);
                            if (step.time > 1.1920929e-07f) {
                                step.scale.x = 0.0f;
                                step.scale.y = 0.0f;
                                step.scale.z = 0.0f;
                                fn_71010d457c(reinterpret_cast<char*>(collider), reinterpret_cast<char*>(&step));
                            }
                            position.y = actor->transform.GetTranslation().y;
                            if (UnkMeleeModel_l92b970* model = actor->model) {
                                Vector3 bone(0.0f, 0.0f, 0.0f);
                                u64 bone_id = reinterpret_cast<const CStrId*>(GameManagerIdTable().pad_0x9f8)->data->Key();
                                if (fn_710117364c(model, &bone_id, reinterpret_cast<UnkGrappleAnswer_b50*>(&bone)))
                                    position.y = bone.y;
                            }
                            CVector3D travel = {aim.x - position.x, aim.y - position.y, aim.z - position.z};
                            if (animation)
                                travel = travel + CVector3D{pushed.x, pushed.y, pushed.z};
                            f32 length_sq = base::math::LengthSq(travel);
                            if (length_sq > 1.1920929e-07f) {
                                CVector3D heading = travel * (1.0f / sqrtf(length_sq));
                                rotation = Vector3(0.0f, -1.57079637f, atan2f(heading.y, heading.x));
                            }
                        }
                    }

                    UnkFxObject_ovb0041* fx =
                        SpawnFx(ModelManager(), fn_710092f204(reinterpret_cast<UnkMelee*>(self), reaction), position,
                                rotation, Vector3(1.0f, 1.0f, 1.0f));
                    Vector3 local = request->hit.point - actor->transform.GetTranslation();
                    UnkMatrix44Words matrix =
                        CopyMatrixWithoutTranslation(reinterpret_cast<const UnkMatrix44Words*>(&TransformOf(actor)));
                    fn_710007839c(reinterpret_cast<base::math::Matrix44*>(&matrix));
                    local = TransformPointByMatrixWithPerspectiveDivide(reinterpret_cast<const UnkMat4f*>(&matrix), &local);
                    AttachFx(actor->effects, fx, local, rotation);
                }

                // The attacker's follow-up.
                UnkAnimationComponent* own_animation = self->owner->animation;
                UnkStruct_7101176ea8* actions = reinterpret_cast<UnkStruct_7101176ea8*>(own_animation);
                UnkTrackQuery success = {fn_7100d1a278(), nullptr, -1.0f};
                UnkTrackQuery success_big = {fn_7100c3f0d8(), nullptr, -1.0f};
                if (own_animation) {
                    fn_710117b08c(own_animation, &success);
                    fn_710117b08c(own_animation, &success_big);
                }
                UnkMeleeNamedAction_l92b970 action(CStrId(CStrId::Empty()), UnkMeleeFlags_l92b970(),
                                                   g_action_blend_time_default, g_anim_time_ref_start);
                action.request.insertFlags.bits |= 1;
                const bool use_big = big && success_big.result;
                if (use_big)
                    Follow(action, success_big);
                else if (success.result)
                    Follow(action, success);
                if (!action.IsEmpty()) {
                    UnkMeleeAI_l92b970* ai = actor->ai;
                    UnkMeleeNamedAction_l92b970 own_action(CStrId(CStrId::Empty()), UnkMeleeFlags_l92b970(),
                                                           g_action_blend_time_default, g_anim_time_ref_start);
                    bool exclusive = false;
                    UnkMeleePlayerMovement_l92b970* player = self->owner->player_movement;
                    bool on_ground = !player || (!player->field_0xf9 && !fn_71009e12d0(player));
                    if (ai && on_ground)
                        ai->PickAction(reaction, &own_action, &exclusive);

                    const bool not_reaction2 = reaction != kReaction2;
                    bool takes_over = true;
                    if (!g_tunable_ability_component.field_0x40 && not_reaction2 &&
                        !HasTrack<fn_7100c13dd8>(self->owner->animation)) {
                        const bool has_own = !own_action.IsEmpty();
                        takes_over = exclusive && has_own;
                    }
                    if (takes_over) {
                        if (self->field_0x98) {
                            UnkMeleePlayerMovement_l92b970* mover = self->owner->player_movement;
                            if (mover && !g_tunable_ability_component.field_0x54)
                                mover->field_0x233c = TransformOf(self->owner).m[2];
                        }
                        bool behind = (TransformOf(self->owner).m[2] > 0.0f &&
                                       actor->transform.m[0][3] < self->owner->transform.m[0][3]) ||
                                      (TransformOf(self->owner).m[2] < 0.0f &&
                                       actor->transform.m[0][3] > self->owner->transform.m[0][3]);
                        if (!own_action.IsEmpty()) {
                            action = own_action;
                        }
                        bool played = false;
                        if (!(reaction == kReaction2)) {
                            if (behind) {
                                char text[128];
                                sprintf(text, "%sbackpush", action.name.Text());
                                played = PlayVariant(actions, action, CStrId(text, true));
                            }
                            if (!played) {
                                char text[128];
                                sprintf(text, "%spush", action.name.Text());
                                played = PlayVariant(actions, action, CStrId(text, true));
                            }
                        }
                        if (!played && behind) {
                            char text[128];
                            sprintf(text, "%sback", action.name.Text());
                            played = PlayVariant(actions, action, CStrId(text, true));
                        }
                        if (!played)
                            Send(actions, action);

                        // The hit stop: how fast the animation plays until the stop's end.
                        f32 rate = 1.0f;
                        if (UnkAnimationComponent* stopped = self->owner->animation) {
                            UnkTrackQuery stop = {fn_7100c3eaec(), nullptr, -1.0f};
                            if (fn_710117b08c(stopped, &stop)) {
                                f32 time = fn_7101177ea0(stopped, kFullBodyTrack);
                                f32 left = reinterpret_cast<UnkMeleeHitStopTrack_l92b970*>(stop.result)->end - time;
                                if (left > 0.0f) {
                                    fn_7101177d2c(stopped, kFullBodyTrack);
                                    rate = 1.0f / (reinterpret_cast<UnkMeleeHitStopTrack_l92b970*>(stop.result)->duration /
                                                   left / 0.0333333351f);
                                }
                            }
                        }
                        self->field_0x280 = rate;

                        // A big enemy turns the attacker towards it.
                        if (big) {
                            Vector3 place = actor->transform.GetTranslation();
                            if (UnkMeleeMovement_l92b970* movement = actor->movement)
                                place.x -=
                                    reinterpret_cast<UnkFrameTimer_l92b970*>(g_unk_7101d47328)->step * movement->field_0x10c;
                            if (ai && ai->behaviour && ai->behaviour->field_0x40a)
                                place = reinterpret_cast<const Vector3&>(
                                    static_cast<const UnkSluggerPos&>(fn_71011008a8(ai, 0)));
                            if (self->owner->player_movement && !fn_71009e12d0(self->owner->player_movement)) {
                                Vector3 turn(0.0f, Sign(place.x - self->owner->transform.m[0][3]) * 1.57079637f, 0.0f);
                                if (reaction == kReaction2 && ai && ai->behaviour && ai->behaviour->field_0x198) {
                                    f32 yaw = actor->transform.GetAngle().y;
                                    turn.x = 0.0f;
                                    turn.y = Sign(yaw) * -1.57079637f;
                                    turn.z = 0.0f;
                                }
                                self->owner->SetAngle(&turn, true);
                            }
                        }
                        if (UnkMeleeMovement_l92b970* movement = self->owner->movement) {
                            if (movement->field_0xf9) {
                                UnkTrackQuery air = {fn_7100d04b78(), nullptr, -1.0f};
                                if (fn_710117b08c(own_animation, &air) &&
                                    reinterpret_cast<UnkMeleeFlagTrack_l92b970*>(air.result)->value) {
                                    UnkMeleeMovement_l92b970* own = self->owner->movement;
                                    Vector3 speed(0.0f, own->field_0x1dc, own->field_0x1e0);
                                    fn_71010d08d4(reinterpret_cast<UnkMovement_71010d08d4*>(own),
                                                  reinterpret_cast<const UnkMovementVec_71010d08d4*>(&speed), true);
                                }
                            }
                        }

                        if (self->settings->field_0x58 && !fn_710117b348(actor->animation, fn_7100c26958())) {
                            UnkMeleeGunComponent_l92b970* gun = self->owner->gun;
                            if (gun)
                                fn_7100352b14(gun, reinterpret_cast<UnkActor*>(actor), reaction == kReaction2);
                            if (!not_reaction2) {
                                auto* point = reinterpret_cast<UnkMeleeAI_l92b970*>(
                                    base::reflection::refl_FindTyped<UnkRefl_fn_710034de30>(actor));
                                UnkMeleeAI_l92b970* own_ai = actor->ai;
                                bool other_point = true;
                                if (point && own_ai) {
                                    UnkMeleeAISettings_l92b970* settings = own_ai->Settings();
                                    auto* grapple_point = As<UnkMeleeGrapplePoint_l92b970, fn_7100827db4>(point->settings);
                                    other_point = settings->grapple_id != grapple_point->id;
                                }
                                UnkGunGroupsOwner* guns = self->owner->guns;
                                UnkGroupedGun* grapple =
                                    guns ? fn_7100931408(guns, &GameManagerIdTable().field_0x1240) : nullptr;
                                if (!grapple || !IsReady(grapple) || other_point)
                                    gun->field_0x691 = true;
                            }
                        } else {
                            static CStrId s_melee("MELEE", true);
                            static CStrId s_effect("diss", true);
                            if (CCameraComponent* holder = fn_7100defcec(g_unk_7101d47310)) {
                                UnkCameraCtrl* current = fn_71010e2080(holder);
                                if (!current || !fn_710009d50c(current->vf_0x0(), fn_7100927674())) {
                                    UnkCameraCtrl* found = fn_71010e389c(holder, &GameManagerIdTable().field_0x1780);
                                    if (found && found->vf_0x0() == fn_7100927674()) {
                                        auto* camera = reinterpret_cast<UnkMeleeCameraCtrl_l92b970*>(found);
                                        CSynchronizedBlockCameraCtrl_SetTarget(
                                            reinterpret_cast<UnkSyncBlockCameraTarget*>(camera), nullptr);
                                        camera->field_0x304 = 3.0f;
                                        camera->field_0x308 = 1400.0f;
                                        camera->SetBox();
                                        CVector3D forward = base::math::Normalized(Forward(self->owner));
                                        UnkTrackQuery preset = {fn_7100d233f8(), nullptr, -1.0f};
                                        if (self->owner->animation)
                                            fn_710117b08c(self->owner->animation, &preset);
                                        if (preset.result)
                                            camera->SetPreset(
                                                reinterpret_cast<UnkMeleePresetTrack_l92b970*>(preset.result)->preset,
                                                forward);
                                        else
                                            camera->SetPreset(s_melee, forward);
                                        camera->SetEffect(s_effect, 0.33f, 0.01f);
                                        fn_71010e4168(holder, &GameManagerIdTable().field_0x1780, false);
                                    }
                                }
                            }
                        }
                    } else if (!own_action.IsEmpty()) {
                        Send(actions, own_action);
                    }
                }
            }
        }
    }
    if (!actor->field_0x230 && reaction != kReaction0 &&
        (reaction == kReaction7 || !actor->ai || !actor->ai->Settings()->field_0x19c)) {
        if (self->hit_actors.count < 16) {
            self->hit_actors.items()[self->hit_actors.count] = actor;
            ++self->hit_actors.count;
        }
    }
    return reaction;
}

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
