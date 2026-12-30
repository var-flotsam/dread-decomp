// CAttack's unit (unit 444 of tools/tu_map.py): the base check whether an attack may start: what its character
// class asks of the owner, the target, the distance, the cooldowns, the camera and the sub-area, then whether
// one of its presets accepts.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAIManager/CTunableAIManager.h"
#include "game/CAnimationComponent.h"
#include "game/CAttack.h"
#include "game/CCharClassAttack.h"
#include "game/CEnemyMovement.h"
#include "game/CGrabComponent.h"
#include "game/CLifeComponent.h"
#include "game/CMovementComponent.h"
#include "game/CTeamManager/CTunableTeamManager.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkBufferStringPool.h"
#include "game/UnkCameraCtrl.h"
#include "game/UnkGameManager.h"
#include "game/UnkManager_71726af468.h"
#include "game/UnkTU0.h"
#include "game/UnkTU1501.h"
#include "game/UnkTU2577.h"
#include "game/UnkTU2656.h"
#include "game/UnkTU2702.h"
#include "game/UnkVec3fOps.h"
#include "game/UnkXformNode.h"
#include "game_s2/WeakHandle.h"
#include "reflected/CAttackPreset.h"
#include "reflected/CCharClassAttack.h"
#include "reflected/CCharClassIgnoreAttackTrack.h"
#include "reflected/CMovementComponent.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;
using base::reflection::CClass;
using base::reflection::ReflectedObject;

struct UnkEntity_b0165;
struct UnkEntityPos;
struct UnkProbeMovement_ovb0048;
struct UnkRecB_b189;

extern bool g_unk_7101cb1dc8;

f32 fn_71010d0e88(UnkProbeMovement_ovb0048* self, const base::math::Vector3* pos, f32 depth);
bool fn_7101178e74(UnkAnimationComponent* self);
base::math::Vector3 fn_7100d7b844(UnkEntityPos* self);
void* fn_7100362248(UnkEntity_b0165* entity);
void* fn_71003623b4(void* entity);
u32 fn_71003646a8(char* p0);
u32 fn_7100daae38(char* p0, char* p1);
bool fn_7101134ee4(char* p0);
bool fn_7101134ef4(char* p0);

struct UnkAIAttackState_l360b84 {
    u8 pad_0x0[0xec];
    s32 distance_mode;  // 0xec
};

// The AI component, as far as the check reads it.
struct UnkAttackAI_l360b84 : ReflectedObject {
    u8 pad_0x8[0x8];
    ReflectedObject* char_class;  // 0x10
    u8 pad_0x18[0x27];
    u8 target_reachable;  // 0x3f
    u8 pad_0x40[0x10d0];
    f32 time_since_reset;  // 0x1110
    u8 pad_0x1114[0x4];
    bool can_attack;  // 0x1118
    u8 pad_0x1119[0x23];
    f32 time_since_frozen;  // 0x113c
    u8 pad_0x1140[0x8];
    CAttack* attack;  // 0x1148
    u8 pad_0x1150[0x4];
    f32 field_0x1154;
    u8 pad_0x1158[0x18];
    u32 attack_count;  // 0x1170
    u8 pad_0x1174[0xaa];
    u8 target_detected;  // 0x121e
    u8 pad_0x121f[0x1b5];
    f32 time_since_melee_crazy;   // 0x13d4
    f32 time_since_melee_hit;     // 0x13d8
    f32 time_since_failed_melee;  // 0x13dc
    u8 pad_0x13e0[0x114];
    f32 time_in_frustum;  // 0x14f4
    u8 pad_0x14f8[0x118];
    UnkAIAttackState_l360b84* attack_state;  // 0x1610
    u8 pad_0x1618[0x168];
    CStrId sForcedAttack;     // 0x1780
    s32 iForcedAttackPreset;  // 0x1788
    u8 pad_0x178c;
    bool field_0x178d;
    u8 pad_0x178e[0x2];
    f32 field_0x1790;
    bool field_0x1794;
    u8 pad_0x1795[0x12d83];
    s32 field_0x14518;
    u8 pad_0x1451c[0x17d];
    bool bInBlindAttack;  // 0x14699
    u8 pad_0x1469a[0x8a];
    f32 time_near_arena_limit;  // 0x14724, a boss's
    u8 pad_0x14728[0x1b4];
    f32 time_in_combat;  // 0x148dc, a boss's

    template <class Fn>
    Fn Slot(u32 offset) const {
        return reinterpret_cast<Fn>((*reinterpret_cast<void** const*>(this))[offset / 8]);
    }
    bool vf_0x1f8(CAttack* attack) {
        return Slot<bool (*)(UnkAttackAI_l360b84*, CAttack*)>(0x1f8)(this, attack);
    }
    bool vf_0x230() { return Slot<bool (*)(UnkAttackAI_l360b84*)>(0x230)(this); }
    // Whether the way from the owner to the target is clear.
    bool vf_0x448(s32 test, const CVector2D* from, const CVector2D* to, u32 steps, bool flag, void* a, void* b) {
        return Slot<bool (*)(UnkAttackAI_l360b84*, s32, const CVector2D*, const CVector2D*, u32, bool, void*, void*)>(
            0x448)(this, test, from, to, steps, flag, a, b);
    }
    bool vf_0x5b8(CAttack* attack) {
        return Slot<bool (*)(UnkAttackAI_l360b84*, CAttack*)>(0x5b8)(this, attack);
    }
};

// CCharClassAIComponent, as far as it is read here.
struct UnkAttackAIClass_l360b84 : ReflectedObject {
    u8 pad_0x8[0x169];
    bool field_0x171;
};

struct UnkEnemyMovement_l360b84 {
    u8 pad_0x0[0x6f8];
    u32 state;  // 0x6f8
};

struct UnkGrab_l360b84 {
    u8 pad_0x0[0x1a8];
    f32 time_since_grab;  // 0x1a8
};

struct UnkAttackActor_l360b84 {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
    u8 pad_0x94[0x1b8 - 0x94];
    void* life;  // 0x1b8
    u8 pad_0x1c0[0x30];
    CMovementComponent* movement;  // 0x1f0
    u8 pad_0x1f8[0x8];
    CMovementComponent* player_movement;  // 0x200
    void* field_0x208;
    u8 pad_0x210[0x8];
    UnkEnemyMovement_l360b84* enemy_movement;  // 0x218
    UnkAnimationComponent* animation;          // 0x220
    u8 pad_0x228[0x18];
    UnkAttackAI_l360b84* ai;  // 0x240
    u8 pad_0x248[0x18];
    UnkGrab_l360b84* grab;  // 0x260
    u8 pad_0x268[0x10];
    char* attack_component;  // 0x278
    u8 pad_0x280[0xfc];
    f32 radius;  // 0x37c
};
static_assert(__builtin_offsetof(UnkAttackActor_l360b84, radius) == 0x37c, "layout");

// What an attack check is asked with.
struct UnkAttackQuery_l360b84 {
    WeakHandle* owner;
    f32 max_distance;  // 0x8: compared with the longest distance the attack allows
    f32 min_distance;  // 0xc: compared with the shortest
    const CClass* attack_class;  // 0x10: only attacks of this class, when set
    u8 pad_0x18;
    bool check_view;  // 0x19
    u8 pad_0x1a;
    bool field_0x1b;

    UnkAttackActor_l360b84* Owner() const {
        return owner ? reinterpret_cast<UnkAttackActor_l360b84*>(owner->target) : nullptr;
    }
};

// The attack's character class with the slots called here.
struct UnkAttackDef_l360b84 : CCharClassAttack {
    virtual void vf_0x18();
    virtual f32 vf_0x20(CEntity* owner);
    virtual f32 vf_0x28(CEntity* owner);  // the shortest distance
    virtual f32 vf_0x30(CEntity* owner);  // the longest distance
    virtual bool vf_0x38();
};

struct UnkAttackPreset_l360b84 : CAttackPreset {
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual bool vf_0x30(UnkAttackQuery_l360b84* query, CCharClassAttack* def);
};

struct UnkAIManagerView_l360b84 {
    u8 pad_0x0[0x2410];
    WeakHandle* field_0x2410;
};

struct UnkTeamManagerView_l360b84 {
    u8 pad_0x0[0xf0];
    u8 field_0xf0;
};

// A sub-area record: its id comes first.
struct UnkSubAreaRec_l360b84 {
    CStrId id;
};

struct UnkSubAreaMgr_l360b84 {
    u8 pad_0x0[0x3f0];
    UnkSubAreaRec_l360b84* current;  // 0x3f0
};

// The sub-areas around a point, freed at the end of the scope.
struct UnkAreaList_l360b84 : base::global::CRntVector<UnkRecB_b189*> {
    UnkAreaList_l360b84() : CRntVector(0xf) {}
    ~UnkAreaList_l360b84() { Free(); }
};

static inline UnkAttackDef_l360b84* Def(CAttack* self) {
    return static_cast<UnkAttackDef_l360b84*>(self->char_class);
}

static inline UnkAttackActor_l360b84* Owner(CAttack* self) {
    return reinterpret_cast<UnkAttackActor_l360b84*>(self->owner);
}

static inline UnkManager_71726af468* AIManager() {
    UnkManager_71726af468* manager = g_unk_71726af468;
    if (!manager) {
        manager = static_cast<UnkManager_71726af468*>(AllocateObject(0x2610, 0x3f));
        fn_7100da7e2c(manager);
        g_unk_71726af468 = manager;
    }
    return manager;
}

static inline UnkTeamManagerView_l360b84* TeamManager() {
    char* manager = g_unk_71726b2398;
    if (!manager) {
        manager = static_cast<char*>(AllocateObject(0x108, 0x3f));
        fn_71011a664c(manager);
        g_unk_71726b2398 = manager;
    }
    return reinterpret_cast<UnkTeamManagerView_l360b84*>(manager);
}

static inline UnkSubAreaMgr_l360b84* SubAreaManager() {
    UnkManager* manager = g_unk_7101d47360;
    if (!manager) {
        manager = static_cast<UnkManager*>(AllocateObject(0xae8, 0x3f));
        fn_7100ee1f34(manager);
        g_unk_7101d47360 = manager;
    }
    return reinterpret_cast<UnkSubAreaMgr_l360b84*>(manager);
}

template <const CClass* (*GetClass)(), class T>
static inline T* Cast(T* object) {
    return object && fn_710009d50c(object->refl_GetDynamicClass(), GetClass()) ? object : nullptr;
}

template <const CClass* (*GetClass)()>
static inline UnkCameraCtrl* CastCamera(UnkCameraCtrl* camera) {
    return camera && fn_710009d50c(camera->vf_0x0(), GetClass()) ? camera : nullptr;
}

// The current camera controller when it is of the class, else null.
template <const CClass* (*GetClass)()>
static inline UnkCameraCtrl* CurrentCamera() {
    CCameraComponent* holder = fn_7100defcec(g_unk_7101d47310);
    return holder ? CastCamera<GetClass>(fn_71010e2080(holder)) : nullptr;
}

inline bool IsEmpty(const CStrId& id) {
    return id.data == &g_string_pool->empty;
}

static inline UnkAttackPreset_l360b84* PresetAt(CCharClassAttack* def, u32 index) {
    return static_cast<UnkAttackPreset_l360b84*>(
        fn_71003646b0(reinterpret_cast<UnkAttackTarget_A2_b68*>(def), index));
}

// The preset at `index`, or the AI's forced one when the attack it is forced to is this one.
static inline UnkAttackPreset_l360b84* FindPreset(CAttack* self, u32 index) {
    if (!self->char_class)
        return nullptr;
    if (UnkAttackActor_l360b84* owner = Owner(self)) {
        if (UnkAttackAI_l360b84* ai = owner->ai) {
            if (!IsEmpty(ai->sForcedAttack)) {
                ++ai->sForcedAttack.data->reads;
                const base::global::StringPoolEntry* forced = ai->sForcedAttack.data;
                CCharClassAttack* def = self->char_class;
                ++def->sName.data->reads;
                bool same = forced->Key() == def->sName.data->Key();
                if (same)
                    return PresetAt(self->char_class, ai->iForcedAttackPreset);
            }
        }
    }
    return PresetAt(self->char_class, index);
}

inline bool IsOfClass(const CAttack* attack, const CClass* const& cls) {
    const CClass* own_class = attack->refl_GetDynamicClass();
    return cls == own_class;
}

// Whether the floor is close below the actor.
static inline f32 FloorDistance(CMovementComponent* movement, const Vector3& position, f32 depth) {
    return fn_71010d0e88(reinterpret_cast<UnkProbeMovement_ovb0048*>(movement), &position, depth);
}
static inline bool IsNearFloor(UnkAttackActor_l360b84* actor) {
    return FloorDistance(actor->movement, actor->xform.GetTranslation(), 1000.0f) <= actor->radius * 4.0f;
}

// Whether the target is so near that the attack may follow a melee attack at once.
static inline bool IsNearAfterMelee(CAttack* self, UnkAttackQuery_l360b84* query, f32 radius) {
    if (!(self->char_class->max_distance_after_melee > 0.0f))
        return false;
    f32 limit = radius + self->char_class->max_distance_after_melee + Owner(self)->radius;
    return query->min_distance < limit;
}

// Whether the owner's last grab is less than the attack's fMinTimeSinceLastGrab ago.
static inline bool HasJustGrabbed(CAttack* self, UnkAttackQuery_l360b84* query) {
    UnkGrab_l360b84* grab = query->Owner()->grab;
    if (!grab || !(self->char_class->fMinTimeSinceLastGrab > 0.0f))
        return false;
    f32 min_time = self->char_class->fMinTimeSinceLastGrab;
    f32 time = fn_710113d83c(grab) ? 0.0f : grab->time_since_grab;
    return time < min_time;
}

// Whether the owner plays a track that ignores attacks.
static inline bool IgnoresAttacks(UnkAnimationComponent* animation) {
    UnkTrackQuery track;
    track.cls = CCharClassIgnoreAttackTrack::refl_GetClass();
    track.result = nullptr;
    track.value = -1.0f;
    if (animation) {
        fn_710117b08c(animation, &track);
        if (track.result) {
            if (!fn_71011782ec(animation, 0xf4061ff25a2163d6))
                return true;
            if (static_cast<CCharClassIgnoreAttackTrack*>(track.result)->bKeepApplyingAfterAnimationIsFinished)
                return true;
        }
    }
    return false;
}

inline Vector3 ViewDirection(const CMovementComponent* movement) {
    return Vector3(movement->view_dir.x, movement->view_dir.y, movement->view_dir.z);
}

// Whether the angles are not those of someone turned fully to the other side.
static inline bool FacesRight(const Vector3& angles) { return angles.y > -1.5f; }
static inline bool FacesLeft(const Vector3& angles) { return angles.y < 1.5f; }

// Whether the owner has been in the frustum for the attack's minimum.
static inline bool IsLongEnoughInFrustum(CAttack* self, UnkAttackAI_l360b84* ai) {
    return (self->char_class->skip_frustum_check_in_melee_camera && CurrentCamera<fn_7100927674>()) ||
           ai->time_in_frustum >= self->char_class->min_time_in_frustum;
}

// The AI of the query's owner and its class, when it has one.
static inline bool FindAI_l360b84(const UnkAttackQuery_l360b84* query, UnkAttackAI_l360b84*& ai,
                                  UnkAttackAIClass_l360b84*& ai_class) {
    UnkAttackActor_l360b84* actor = query->Owner();
    if (!actor)
        return false;
    ai = actor->ai;
    if (!ai)
        return false;
    ai_class = static_cast<UnkAttackAIClass_l360b84*>(Cast<fn_7100408b2c>(ai->char_class));
    return true;
}

// Whether the attack, when it is the one the AI is on, has had its time to reach its position.
static inline u8 IsInTime_l360b84(CAttack* self, UnkAttackAI_l360b84* ai, UnkAttackPreset_l360b84* preset) {
    if (ai->attack) {
        const bool reached = self->char_class->fMinTimeToReachDesiredAttackPos < ai->field_0x1154;
        if (ai->attack == self && !reached)
            return ai->field_0x14518 == 2 && ai->field_0x1154 > preset->field_0x44;
    }
    return true;
}

// Whether the target is where the attack needs it: its height, what its movement is, the owner's view
// direction, the straight-line distance and, for a boss, the time near the arena's limit.
static inline bool IsTargetInPlace(CAttack* self, UnkAttackQuery_l360b84* query, UnkAttackActor_l360b84* target,
                                   bool has_movement, CMovementComponent* movement,
                                   CMovementComponent* side_movement, f32 min_distance, f32 max_distance) {
    if (self->char_class->max_target_height >= 0.0f &&
        target->xform.m[1][3] - Owner(self)->xform.m[1][3] > self->char_class->max_target_height)
        return false;

    u32 states = self->char_class->required_player_states;
    if (states) {
        const bool on_floor = states & 1;
        const bool in_air = states & 2;
        CMovementComponent* player = target ? target->player_movement : nullptr;
        bool fits = true;
        if (on_floor && player) {
            fits = !player->in_air;
            if (!player->in_air && player->floor.object && player->floor.object->target)
                fits &= !(Dot(player->floor.normal, CVector3D{0.0f, 1.0f, 0.0f}) <= 0.0f);
        }
        if (in_air && player)
            fits = player->in_air;
        if (!fits)
            return false;
    }

    if (query->check_view) {
        UnkAttackActor_l360b84* owner = query->Owner();
        const bool has_both = target && owner;
        if (has_movement & has_both) {
            if (self->char_class->bCheckViewDirection) {
                Vector3 target_position = target->xform.GetTranslation();
                Vector3 owner_position = owner->xform.GetTranslation();
                Vector3 view =
                    (*reinterpret_cast<Vector3 (***)(CMovementComponent*)>(movement))[0x210 / 8](movement);
                Vector3 to_target = target_position - owner_position;
                CVector2D view2d;
                fn_710007b430(&view2d, reinterpret_cast<CVector3D*>(&view));
                CVector2D to_target2d;
                fn_710007b430(&to_target2d, reinterpret_cast<CVector3D*>(&to_target));
                f32 dot = Dot(view2d, to_target2d);
                UnkAttackActor_l360b84* actor = query->Owner();
                UnkAnimationComponent* animation = actor ? actor->animation : nullptr;
                // The view is turned round while the animation inverts the rotation.
                if (animation && fn_7101178e74(animation)) {
                    if (!(dot < 1.1920929e-07f))
                        return false;
                } else if (!(dot > -1.1920929e-07f)) {
                    return false;
                }
            } else if (self->char_class->bCheckNotViewDirection) {
                Vector3 target_position = target->xform.GetTranslation();
                Vector3 owner_position = owner->xform.GetTranslation();
                Vector3 view = ViewDirection(movement);
                Vector3 angles = owner->xform.GetAngle();
                Vector3 shown_angles = fn_7100d7b844(reinterpret_cast<UnkEntityPos*>(query->Owner()));
                bool right = !side_movement && (FacesRight(angles) || FacesRight(shown_angles));
                if ((view.x > 0.0f || right) && target_position.x > owner_position.x)
                    return false;
                bool left = !side_movement && (FacesLeft(angles) || FacesLeft(shown_angles));
                if ((view.x < 0.0f || left) && target_position.x < owner_position.x)
                    return false;
            }
        }
    }

    if (self->char_class->check_straight_line_distance && target) {
        f32 distance = Length(target->xform.GetTranslation() - query->Owner()->xform.GetTranslation());
        if (min_distance > 0.0f && distance < min_distance)
            return false;
        if (max_distance > 0.0f && distance > max_distance)
            return false;
    }

    if (self->char_class->min_time_near_arena_limit >= 0.0f ||
        self->char_class->max_time_near_arena_limit >= 0.0f) {
        if (UnkAttackActor_l360b84* actor = query->Owner()) {
            if (UnkAttackAI_l360b84* boss = static_cast<UnkAttackAI_l360b84*>(
                    fn_7100362248(reinterpret_cast<UnkEntity_b0165*>(actor)))) {
                f32 time = boss->time_near_arena_limit;
                f32 min_time = self->char_class->min_time_near_arena_limit;
                f32 max_time = self->char_class->max_time_near_arena_limit;
                bool late_enough = !(min_time >= 0.0f && time < min_time);
                bool early_enough = !(max_time >= 0.0f && time >= max_time);
                return late_enough && early_enough;
            }
        }
    }
    return true;
}

static inline s32 PresetCount(CAttack* self) {
    return self->char_class ? fn_71003646a8(reinterpret_cast<char*>(self->char_class)) : 0;
}

// Whether the query's distances are within the attack's.
inline bool IsInRange_l360b84(const UnkAttackQuery_l360b84* query, const f32& min_distance, const f32& max_distance,
                              bool is_current, u32 movement_state) {
    if (min_distance < 0.0f && max_distance < 0.0f)
        return true;
    if (min_distance < 0.0f)
        return query->max_distance < 0.0f || max_distance >= query->max_distance;
    if (max_distance < 0.0f) {
        bool in_range = query->min_distance < 0.0f || min_distance <= query->min_distance;
        in_range |= is_current && movement_state == 6;
        return in_range;
    }
    if ((query->max_distance < 0.0f || max_distance >= query->max_distance) &&
        (query->min_distance < 0.0f || min_distance <= query->min_distance))
        return true;
    if (!(is_current && movement_state == 6))
        return false;
    const bool no_limit = query->min_distance < 0.0f;
    const bool is_far = min_distance <= query->min_distance;
    return is_far || no_limit;
}

// Whether one of the sub-areas around the owner is the current one.
static inline u8 IsInCurrentSubArea(CAttack* self) {
    bool found = false;
    UnkAreaList_l360b84 areas;
    UnkSubAreaMgr_l360b84* manager = SubAreaManager();
    Vector3 position = Owner(self)->xform.GetTranslation();
    CVector2D position2d;
    fn_710007b430(&position2d, reinterpret_cast<CVector3D*>(&position));
    if (fn_7100ee2bd8(reinterpret_cast<UnkObjMgrB_b189*>(manager), &areas, &position2d, 4, nullptr)) {
        for (UnkRecB_b189* area : areas) {
            if (reinterpret_cast<UnkSubAreaRec_l360b84*>(area)->id == SubAreaManager()->current->id)
                found = true;
        }
    }
    return found;
}

// Whether the target is in none of the states the attack refuses.
static inline bool AcceptsTargetState_l360b84(CAttack* self, UnkAttackActor_l360b84* target) {
    if ((self->char_class->refusing_target_states & 2) && target->movement && !target->movement->in_air)
        return false;
    if ((self->char_class->refusing_target_states & 4) && target->movement && target->movement->in_air)
        return false;
    if ((self->char_class->refusing_target_states & 0x20) && target->field_0x208 &&
        fn_71009e12d0(target->field_0x208))
        return false;
    if ((self->char_class->refusing_target_states & 8) && target->field_0x208 &&
        fn_71009e84e4(static_cast<char*>(target->field_0x208)))
        return false;
    if ((self->char_class->refusing_target_states & 0x10) && fn_71003623b4(target))
        return false;
    return true;
}

// NON_MATCHING(minor): order only: the zeroing of the AI locals, two loads, one orr's operands, one block.
bool fn_7100360b84(CAttack* self, void* arg, u32 mode) {
    UnkAttackQuery_l360b84* query = static_cast<UnkAttackQuery_l360b84*>(arg);
    if (!g_unk_7101cb1dc8)
        return false;
    if (self->char_class && Def(self)->vf_0x20(self->owner) == 0.0f)
        return false;

    UnkAttackAIClass_l360b84* ai_class = nullptr;
    UnkAttackAI_l360b84* ai = nullptr;
    const u8 has_ai = FindAI_l360b84(query, ai, ai_class);
    CMovementComponent* side_movement = nullptr;
    CMovementComponent* movement = nullptr;
    bool has_movement = false;
    UnkAttackActor_l360b84* actor = query->Owner();
    if (actor) {
        movement = actor->movement;
        if (movement) {
            side_movement = Cast<fn_71009b57c4>(movement);
            has_movement = true;
        }
    }

    if (has_ai) {
        if (!IsEmpty(ai->sForcedAttack) && !(ai->sForcedAttack == self->char_class->sName))
            return false;
    }
    if (!ai->can_attack)
        return false;

    if (IgnoresAttacks(query->Owner()->animation))
        return false;

    if (has_ai) {
        if (ai->field_0x178d)
            return false;
        if (ai->field_0x1790 > 0.0f)
            return false;
        if (ai->field_0x1794)
            return false;
    }

    WeakHandle* handle = reinterpret_cast<UnkAIManagerView_l360b84*>(AIManager())->field_0x2410;
    if (handle && handle->target)
        return false;
    if (fn_7100da9254(AIManager()))
        return false;
    if (ai_class && ai_class->field_0x171) {
        if (!(fn_7100daae38(reinterpret_cast<char*>(AIManager()), reinterpret_cast<char*>(self->owner)) & 1))
            return false;
    }

    bool is_current = has_ai && ai->attack == self;
    UnkEnemyMovement_l360b84* enemy_movement = Owner(self)->enemy_movement;
    u32 movement_state = enemy_movement ? enemy_movement->state : 0;
    actor = query->Owner();
    UnkAttackActor_l360b84* target =
        actor ? reinterpret_cast<UnkAttackActor_l360b84*>(fn_7100d7c990(reinterpret_cast<UnkActor*>(actor)))
              : nullptr;

    bool ok = !TeamManager()->field_0xf0;
    if (ok && has_ai && self->char_class->bCheckTargetReachable && !ai->bInBlindAttack)
        ok = ai->target_reachable != 0;
    if (ok && has_ai && self->char_class->bCheckTargetOnFloor && !ai->bInBlindAttack)
        ok = IsNearFloor(target);
    if (ok && has_ai && self->char_class->bCheckTargetDetected && !ai->bInBlindAttack)
        ok = ai->target_detected != 0;
    if (ok && self->char_class->bCheckTargetNotInvulnerable && target && target->life &&
        !(has_ai && ai->bInBlindAttack))
        ok = !fn_7101161088(target->life);
    if (ok && has_ai && self->char_class->waits_for_cooldown)
        ok = ai->vf_0x230();
    if (ok && Owner(self)->enemy_movement && self->char_class->bCheckNotTurning &&
        fn_71010cab0c(Owner(self)->enemy_movement))
        ok = fn_710117b348(Owner(self)->animation, fn_7100bfac38());

    f32 radius = target ? target->radius : 0.0f;
    if (ok && has_ai && self->char_class->min_time_since_melee_crazy > 0.0f)
        ok = ai->time_since_melee_crazy <= 0.0f ||
             self->char_class->min_time_since_melee_crazy <= ai->time_since_melee_crazy ||
             IsNearAfterMelee(self, query, radius);
    if (ok && has_ai && self->char_class->min_time_since_melee_hit > 0.0f)
        ok = ai->time_since_melee_hit <= 0.0f ||
             self->char_class->min_time_since_melee_hit <= ai->time_since_melee_hit ||
             IsNearAfterMelee(self, query, radius);
    if (ok && has_ai && self->char_class->min_time_since_failed_melee > 0.0f &&
        !(ai->time_since_failed_melee <= 0.0f))
        ok = self->char_class->min_time_since_failed_melee <= ai->time_since_failed_melee;
    if (ok && has_ai && IsEmpty(ai->sForcedAttack) && HasJustGrabbed(self, query))
        ok = false;
    if (ok && has_ai && self->char_class->min_time_before_first_attack > 0.0f && !ai->attack_count &&
        !(ai->time_since_reset > self->char_class->min_time_before_first_attack))
        ok = false;
    if (ok) {
        const u8 check_frustum = self->char_class->bCheckInFrustum;
        if (has_ai && check_frustum)
            ok = IsLongEnoughInFrustum(self, ai);
    }
    if (ok && has_ai && ai->time_since_frozen >= 0.0f)
        ok = ai->time_since_frozen >= self->char_class->fTimeSinceLastFrozen;

    actor = query->Owner();
    char* attack_component = actor ? actor->attack_component : nullptr;
    if (ok && attack_component && (fn_7101134ee4(attack_component) || fn_7101134ef4(attack_component)))
        ok = false;
    if (ok && query->attack_class)
        ok = IsOfClass(self, query->attack_class);
    if (has_movement & ok) {
        switch (self->char_class->owner_flying_condition) {
        case 1:
            ok = !fn_71010d0e38(reinterpret_cast<UnkMovement_71010d0e38*>(movement));
            break;
        case 2:
            ok = fn_71010d0e38(reinterpret_cast<UnkMovement_71010d0e38*>(movement));
            break;
        }
    }
    if (ok && self->char_class->fMinTimeBossInCombatToAttack > 0.0f) {
        UnkAttackAI_l360b84* boss = Cast<fn_71003ab524>(Owner(self)->ai);
        if (boss && boss->time_in_combat < self->char_class->fMinTimeBossInCombatToAttack)
            ok = false;
    }

    f32 min_distance =
        Def(self)->vf_0x28(self->owner) >= 0.0f ? radius + Def(self)->vf_0x28(self->owner) : -1.0f;
    f32 max_distance =
        Def(self)->vf_0x30(self->owner) >= 0.0f ? radius + Def(self)->vf_0x30(self->owner) : -1.0f;
    if (ok)
        ok = IsInRange_l360b84(query, min_distance, max_distance, is_current, movement_state);

    // Along a path, the distances to its ends count too.
    if (has_ai && ai->attack_state->distance_mode != 2) {
        bool has_target = ok && target;
        if (max_distance > 0.0f && (has_movement & has_target)) {
            f32 end;
            if (movement->view_dir.x < 0.0f) {
                if (CAIComponent_GetPathFirstLegStartX(reinterpret_cast<UnkChozoWarriorAI_b66a2*>(ai), &end) &&
                    target->xform.m[0][3] < end)
                    ok = !(fabsf(target->xform.m[0][3] - end) > max_distance);
            } else {
                if (fn_71010fc284(reinterpret_cast<UnkChozoWarriorAI_b66a2*>(ai), &end) &&
                    target->xform.m[0][3] > end)
                    ok = !(fabsf(target->xform.m[0][3] - end) > max_distance);
            }
        }
        has_target = ok && target;
        if (min_distance > 0.0f && (has_movement & has_target)) {
            bool in_reach = true;
            f32 end;
            bool found = movement->view_dir.x < 0.0f
                             ? fn_71010fc284(reinterpret_cast<UnkChozoWarriorAI_b66a2*>(ai), &end)
                             : CAIComponent_GetPathFirstLegStartX(reinterpret_cast<UnkChozoWarriorAI_b66a2*>(ai), &end);
            if (found) {
                f32 owner_x = query->Owner()->xform.m[0][3];
                f32 to_end = fabsf(owner_x - end);
                f32 to_target = fabsf(target->xform.m[0][3] - owner_x);
                f32 missing = min_distance - to_end;
                in_reach = !(missing > 0.0f) | !(missing > to_target);
            }
            if (!(is_current && movement_state == 6) && !in_reach)
                ok = false;
        }
    }

    if (ok)
        ok = IsTargetInPlace(self, query, target, has_movement, movement, side_movement, min_distance, max_distance);

    bool blocked = Def(self)->vf_0x38();
    if (ok && blocked && target && CurrentCamera<fn_7100927674>())
        ok = false;
    if (ok && !(self->char_class->skip_frustum_check_in_melee_camera && CurrentCamera<fn_7100927674>())) {
        CCameraComponent* holder = fn_7100defcec(g_unk_7101d47310);
        if (holder && CastCamera<fn_7100a208b8>(fn_71010e2080(holder)))
            ok = false;
    }

    UnkAttackPreset_l360b84* preset = FindPreset(self, mode);
    if (ok && preset) {
        ok = preset->vf_0x30(query, self->char_class);
        if (!ok && has_ai && !IsEmpty(ai->sForcedAttack) && ai->sForcedAttack == self->char_class->sName) {
            for (s32 i = 0; i < PresetCount(self) && !ok; ++i) {
                preset = FindPreset(self, i);
                ok = preset->vf_0x30(query, self->char_class);
            }
        }
        if (ok && has_ai && query->field_0x1b)
            ok = IsInTime_l360b84(self, ai, preset);
    }
    if (ok && has_ai)
        ok = ai->vf_0x1f8(self);

    if (target && ok && self->char_class->refusing_target_states)
        ok = AcceptsTargetState_l360b84(self, target);
    if (!ok)
        return false;

    if (Owner(self)->enemy_movement && fn_71010cc3a4(Owner(self)->enemy_movement) == 4 &&
        !fn_710117b348(Owner(self)->animation, fn_7100bfb148()) && !Owner(self)->ai->vf_0x5b8(self))
        return false;
    if (self->char_class->clear_path_test && query->Owner()) {
        if (!ai->vf_0x448(self->char_class->clear_path_test, &self->char_class->clear_path_owner_offset,
                          &self->char_class->clear_path_target_offset, self->char_class->clear_path_steps, true,
                          nullptr, nullptr))
            return false;
    }
    if (fn_7101053a7c(g_unk_7101d47310->field_0x1040))
        return false;
    if (!self->char_class->bCheckInSubarea)
        return true;

    // The owner has to be in the current sub-area.
    if (!SubAreaManager()->current)
        return false;
    return IsInCurrentSubArea(self);
}
