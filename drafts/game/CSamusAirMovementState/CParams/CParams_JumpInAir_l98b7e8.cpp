// CSamusAirMovementState::CParams' unit (tools/tu_map.py unit 1455): the jump button in the air. Depending on what was
// pressed and how long ago, Samus jumps again, spins on with the space jump, kicks off the wall she touches or rolls
// out of the magnetic surface; on the ground it asks for the ground jump. Names and layouts are placeholders.
#include <math.h>

#include "base/UnkAtExit.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "base/global/timeline/TLayers.h"
#include "base/math/CVector.h"
#include "base/math/IsNear.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/snd/SoundHandle.h"
#include "game/ActionInsertRequest.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAbilitySpeedBooster.h"
#include "game/CAnimationComponent.h"
#include "game/CAutclastChargeAttack.h"
#include "game/CFXComponent.h"
#include "game/CInventoryComponent.h"
#include "game/CMovementComponent.h"
#include "game/UnkActionSend.h"
#include "game/UnkBox2D.h"
#include "game/UnkCollisionShape.h"
#include "game/UnkFxObject_ovb0041.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkHitArray_l9ebbd8.h"
#include "game/UnkItemProperties.h"
#include "game/UnkModelManager.h"
#include "game/UnkShape.h"
#include "game/UnkTU134.h"
#include "game/UnkTU1501.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2689.h"
#include "game/UnkTU2739.h"
#include "game/UnkTimelineComponent.h"
#include "game/UnkXformNode.h"
#include "game/logic/collision/CAABoxShape2D.h"
#include "reflected/CSamusAirMovementState/CTunableSamusAirMovementState.h"
#include "reflected/CSamusMovementState/CParams.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CStrId;
using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Matrix44;
using base::math::Vector3;

struct UnkAirParams_l98cb6c;
struct UnkAirState_l989278;
struct UnkSamusMovementTarget_b0105;
struct UnkSamusRunInfo;

f32 fn_7100796590(UnkSamusRunInfo* info);
char* fn_710033e468(char* p0);
char* fn_710033e478(char* p0);
char* fn_71009f07d8(char* p0);
void fn_7100989ef0(UnkAirState_l989278* state, bool keep);
base::snd::SoundHandle fn_710098cb6c(UnkAirParams_l98cb6c* self);
bool CSamusMovementState_ApplyOffsetToTarget(CSamusMovementState::CParams* self, UnkSamusMovementTarget_b0105* target);

extern CSamusAirMovementState::CTunableSamusAirMovementState g_tunable_samus_air_movement_state;
extern void* g_unk_7101a86478[];

// The timeline ids of the jumps: with the screw attack, the first one and the later ones.
extern const u64 g_unk_710164b340 __attribute__((visibility("hidden")));
extern const u64 g_unk_710164b348 __attribute__((visibility("hidden")));
extern const u64 g_unk_710164b350 __attribute__((visibility("hidden")));

static constexpr u64 kActionTrack = 0xf4061ff25a2163d6;

// CSamusMovementState::CParams (vtable g_unk_7101a22cb8), then the vtable of the class built on it.
struct UnkJumpParams_l98b7e8 {
    void* vtable;
    ActionInsertRequest request;  // 0x8
    u32 mode;                     // 0x38
    Vector3 speed;                // 0x3c

    explicit UnkJumpParams_l98b7e8(void* derived_vtable)
        : vtable(&g_unk_7101a22cb8[2]),
          request(ActionInsertRequest::DefaultTime(), ActionInsertRequest::DefaultStart(),
                  base::global::timeline::AllLayers().bits),
          mode(3),
          speed(0.0f, 0.0f, 0.0f) {
        vtable = derived_vtable;
    }
};
static_assert(sizeof(UnkJumpParams_l98b7e8) == 0x48, "layout");

// Up to two hits, collected by the query.
struct UnkHitPair_l98b7e8 {
    u32 count;
    u8 storage[2 * sizeof(UnkHitEntry_l9ebbd8)];  // 0x4

    UnkHitPair_l98b7e8() : count(0) {}
    ~UnkHitPair_l98b7e8() { Clear(); }
    UnkHitEntry_l9ebbd8* begin() { return reinterpret_cast<UnkHitEntry_l9ebbd8*>(storage); }
    void Clear() {
        for (u64 i = 0; i < count; ++i)
            begin()[i].~UnkHitEntry_l9ebbd8();
        count = 0;
    }
};

struct UnkHitList_l98b7e8 {
    void** vtable;
    UnkHitPair_l98b7e8 hits;  // 0x8

    UnkHitList_l98b7e8() : vtable(g_unk_7101a86478 + 2) {}
    ~UnkHitList_l98b7e8() { vtable = g_unk_7101a86478 + 2; }
};

// A box to look for overlaps with.
struct UnkBoxArea_l98b7e8 {
    UnkCollisionShape shape;

    explicit UnkBoxArea_l98b7e8(const UnkBox2D& box) { fn_7100d5e1f8(&shape, &box); }
    ~UnkBoxArea_l98b7e8() { fn_7100d5e2c8(&shape); }
};

struct UnkAirOwner_l98b7e8;
struct UnkAirOwnerVtable_l98b7e8 {
    void* pad_0x0[0xd8 / 8];
    void (*SetRotation)(UnkAirOwner_l98b7e8* self, const Vector3* angles, bool now);  // 0xd8
};

struct UnkAirOwner_l98b7e8 {
    UnkAirOwnerVtable_l98b7e8* vtable;
    u8 pad_0x8[0x30];
    Transform xform;  // 0x38
    u8 pad_0x94[0x220 - 0x94];
    void* animation;  // 0x220
    u8 pad_0x228[0x48];
    UnkInventory* inventory;  // 0x270
    u8 pad_0x278[0x8];
    char* effects;  // 0x280

    UnkActor* Actor() { return reinterpret_cast<UnkActor*>(this); }
};
static_assert(__builtin_offsetof(UnkAirOwner_l98b7e8, animation) == 0x220, "layout");
static_assert(__builtin_offsetof(UnkAirOwner_l98b7e8, effects) == 0x280, "layout");

struct UnkAirMovement_l98b7e8;
struct UnkAirMovementVtable_l98b7e8 {
    void* pad_0x0[0x3b0 / 8];
    bool (*vf_0x3b0)(UnkAirMovement_l98b7e8* self);
    bool (*IsBusy)(UnkAirMovement_l98b7e8* self);  // 0x3b8
};

struct UnkAirMovement_l98b7e8 {
    UnkAirMovementVtable_l98b7e8* vtable;
    u8 pad_0x8[0x38];
    f32 push;  // 0x40
    u8 pad_0x44[0x7c - 0x44];
    f32 hold;  // 0x7c
    u8 pad_0x80[0x1d8 - 0x80];
    Vector3 speed;  // 0x1d8
    u8 pad_0x1e4[0x200 - 0x1e4];
    f32 field_0x200;
    u8 pad_0x204[0x3cc - 0x204];
    u32 mask;  // 0x3cc
    u8 pad_0x3d0[0x2304 - 0x3d0];
    f32 field_0x2304;
    bool field_0x2308;
    u8 pad_0x2309[0x2324 - 0x2309];
    bool field_0x2324;
    bool field_0x2325;

    void SetSpeed(const Vector3& value) {
        fn_71010d08d4(reinterpret_cast<UnkMovement_71010d08d4*>(this),
                      reinterpret_cast<const UnkMovementVec_71010d08d4*>(&value), true);
    }
    void SetField0x2304(f32 value) { field_0x2304 = value; }
    UnkFlagged* Flagged() { return reinterpret_cast<UnkFlagged*>(this); }
    UnkMagnetMovement_l9a8ba4* Magnet() { return reinterpret_cast<UnkMagnetMovement_l9a8ba4*>(this); }
};
static_assert(__builtin_offsetof(UnkAirMovement_l98b7e8, field_0x2304) == 0x2304, "layout");
static_assert(__builtin_offsetof(UnkAirMovement_l98b7e8, field_0x2325) == 0x2325, "layout");

struct UnkAirConfig_l98b7e8 {
    u8 pad_0x0[0x98];
    f32 field_0x98;
    u8 pad_0x9c[0x4];
    CFilePathStrId magnet_effect;  // 0xa0
    u8 pad_0xa8[0x4];
    f32 jump_speed;        // 0xac
    f32 space_jump_speed;  // 0xb0
    u8 pad_0xb4[0xc];
    f32 field_0xc0;
};
static_assert(__builtin_offsetof(UnkAirConfig_l98b7e8, field_0xc0) == 0xc0, "layout");

struct UnkAirState_l98b7e8;
struct UnkAirStateVtable_l98b7e8 {
    void* pad_0x0[0x30 / 8];
    void (*vf_0x30)(UnkAirState_l98b7e8* self, UnkJumpParams_l98b7e8* params);
};

struct UnkAirState_l98b7e8 {
    UnkAirStateVtable_l98b7e8* vtable;
    u8 pad_0x8[0x28];
    UnkAirOwner_l98b7e8* owner;        // 0x30
    UnkAirMovement_l98b7e8* movement;  // 0x38
    UnkAirConfig_l98b7e8* config;      // 0x40
    u8 pad_0x48[0x158 - 0x48];
    bool field_0x158;
    u8 pad_0x159[0x190 - 0x159];
    f32 field_0x190;
    u8 pad_0x194[0x8];
    s32 jumps;                   // 0x19c
    bool has_wall;               // 0x1a0
    Vector3 facing;              // 0x1a4, when the wall was found
    Vector3 lowest_point;        // 0x1b0
    UnkHitEntry_l9ebbd8 magnet_hit;  // 0x1c0
    bool has_magnet_hit;         // 0x208
    u8 pad_0x209[0x7];
    bool field_0x210;
    bool field_0x211;
    bool field_0x212;
    bool field_0x213;
    bool field_0x214;
    bool field_0x215;
    bool field_0x216;
    bool field_0x217;
    bool field_0x218;
    bool field_0x219;
};
static_assert(__builtin_offsetof(UnkAirState_l98b7e8, magnet_hit) == 0x1c0, "layout");
static_assert(__builtin_offsetof(UnkAirState_l98b7e8, field_0x219) == 0x219, "layout");

struct UnkBoosterState_l98b7e8 {
    u8 pad_0x0[0x10];
    s32 state;
};

// The speed booster.
struct UnkBooster_l98b7e8 {
    u8 pad_0x0[0x20];
    UnkBoosterState_l98b7e8* field_0x20;
    u8 pad_0x28[0x8c];
    s32 field_0xb4;

    s32 State() const {
        s32 state = field_0xb4;
        if (state == 7 && field_0x20)
            state = field_0x20->state;
        return state;
    }
    char* Raw() { return reinterpret_cast<char*>(this); }
};

struct UnkBoosterTunable_l98b7e8 {
    u8 pad_0x0[0x30];
    f32 wall_jump_factor;
};

struct UnkMovementTunable_l98b7e8 {
    u8 pad_0x0[0x58];
    f32 field_0x58;
};

// The game manager's mode bytes and a flag.
struct UnkGameModes_l98b7e8 {
    u8 pad_0x0[0xc4];
    bool enabled;  // 0xc4
    u8 pad_0xc5;
    bool field_0xc6;
    u8 pad_0xc7;
    s32 field_0xc8;
    u8 pad_0xcc[0x40];
    bool field_0x10c;
    u8 pad_0x10d[0x430 - 0x10d];
    bool field_0x430;

    bool IsLimited() const { return (field_0xc8 != 0 || field_0x10c) && enabled && !field_0xc6; }
};

static inline UnkGameModes_l98b7e8* GameModes() {
    return reinterpret_cast<UnkGameModes_l98b7e8*>(g_unk_7101d47310);
}

static inline f32 Sign(f32 v) {
    return static_cast<f32>((v > 0.0f) - (v < 0.0f));
}

inline Vector3 Sum(const Vector3& a, const Vector3& b) {
    return Vector3(a.x + b.x, a.y + b.y, a.z + b.z);
}

static inline const CGameBBPropID& ItemId(UnkPropertyEx<>& item) {
    CGameBBPropID& qid = ItemQualifiedId(item);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(item), CStrId::Empty());
    return qid;
}

// Whether the press goes on from an earlier one: for a fresh press, whether there was a jump before it.
static inline u8 IsHeld(u8 held, u8 pressed, u8 jumped_before) {
    if (pressed && !held)
        return jumped_before;
    return held;
}

static inline UnkPlayer* Player() {
    return reinterpret_cast<UnkPlayer*>(g_unk_7101d47310);
}

static inline UnkBooster_l98b7e8* Booster() {
    return reinterpret_cast<UnkBooster_l98b7e8*>(fn_7100df5928(Player()));
}

static inline Matrix44 Identity() {
    Matrix44 xf = {};
    xf.m[15] = 1.0f;
    xf.m[10] = 1.0f;
    xf.m[5] = 1.0f;
    xf.m[0] = 1.0f;
    return xf;
}

// Puts the effect at the place, without following a node.
static inline void PlaceEffect(char* effects, char* effect, Vector3 position, Vector3 rotation) {
    fn_710115217c(effects, effect, 0, 0, &CStrId::Empty(), reinterpret_cast<const CVector3D&>(position),
                  reinterpret_cast<const CVector3D&>(rotation), nullptr);
}

// The positive angle from a surface whose normal is (x, y), mirrored, to the up direction.
static inline f32 AngleToUp(f32 x, f32 y) {
    f32 angle = atan2f(1.0f, 0.0f) - atan2f(y, -x);
    if (angle < 0.0f)
        angle += 6.283185307179586;
    return angle;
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

// Plays the effect of the path once.
static inline void PlayEffect(UnkModelManager* manager, const void* path, Vector3 position, Vector3 rotation,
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

void fn_710098b7e8(UnkAirState_l98b7e8* self) {
    if (self->movement->vtable->IsBusy(self->movement))
        return;
    if (!self->field_0x211 && !self->field_0x212)
        return;
    if (self->field_0x219 && self->movement->push == 0.0f)
        return;
    fn_7100989ef0(reinterpret_cast<UnkAirState_l989278*>(self), false);
    self->field_0x210 = false;

    if (self->field_0x214 && !self->field_0x213) {
        UnkJumpParams_l98b7e8 params(g_unk_7101a22ce8 + 0x10);
        if (fn_71009ed058(reinterpret_cast<UnkGroundMovement_ovb0138*>(self->movement),
                          reinterpret_cast<UnkGroundRequest_ovb0138*>(&params))) {
            CAnimationComponent_SendActionRequestRecordToTrack(
                static_cast<UnkStruct_7101176ea8*>(self->owner->animation),
                reinterpret_cast<const UnkRequest_7101176ea8*>(&params.request), kActionTrack);
            if (self->field_0x158)
                CSamusMovementState_ApplyOffsetToTarget(reinterpret_cast<CSamusMovementState::CParams*>(&params),
                                                        reinterpret_cast<UnkSamusMovementTarget_b0105*>(self->movement));
            else
                self->vtable->vf_0x30(self, &params);
        }
        self->movement->field_0x2308 = false;
        const f32 reached = self->movement->field_0x200;
        const f32 limit = self->config->field_0xc0 + 1.1920929e-7f;
        self->movement->field_0x200 = reached > limit ? reached : limit;
        return;
    }

    f32 jump_speed = self->config->jump_speed;
    f32 space_jump_speed = self->config->space_jump_speed;
    const f32 run_speed = fn_7100796590(reinterpret_cast<UnkSamusRunInfo*>(self->config));
    if (GameModes()->IsLimited()) {
        space_jump_speed = fabsf(self->movement->speed.y);
        jump_speed = space_jump_speed;
    }
    bool space_jump = false;
    bool screw_attack = false;
    if (UnkInventory* inventory = self->owner->inventory) {
        space_jump = fn_71011428bc(inventory, ItemId(g_unk_717275a958));
        screw_attack = fn_71011428bc(inventory, ItemId(g_unk_717275a918));
    }

    const bool first = self->field_0x215 && !self->field_0x213 && !self->field_0x216;
    const u8 again = IsHeld(self->field_0x213, self->field_0x215, self->field_0x216);
    const bool has_wall = self->has_wall;
    bool can_spin = self->field_0x218;
    can_spin = !self->field_0x213 && can_spin;
    bool spin = false;
    if (can_spin && fn_71009e75e8(self->movement->Flagged()) && !self->field_0x217) {
        if (g_tunable_samus_air_movement_state.bAllowKickJumpWithSpaceJump) {
            UnkPlayer* player = Player();
            spin = !has_wall | !fn_7100df5874(player);
        } else {
            spin = !has_wall;
        }
    }
    u8 settle = true;
    if (!self->field_0x213) {
        settle = self->field_0x218 && has_wall;
        if (!has_wall && self->field_0x218)
            settle = self->field_0x217;
    }
    UnkBooster_l98b7e8* booster = Booster();

    if (first) {
        Vector3 speed = self->movement->speed;
        speed.y = space_jump ? space_jump_speed : jump_speed;
        self->movement->SetSpeed(speed);
        ++self->jumps;
        fn_7100d7c828(self->owner->Actor(), screw_attack ? &g_unk_710164b340 : &g_unk_710164b348, false);
        if (booster)
            fn_710033e478(booster->Raw());
        self->movement->field_0x2308 = false;
        if (g_tunable_samus_air_movement_state.bAllowKickJumpWithSpaceJump)
            self->has_wall = false;
        self->field_0x190 = 0.0f;
        return;
    }

    bool jumped = false;
    if (spin) {
        Vector3 speed = self->movement->speed;
        speed.y = space_jump ? space_jump_speed : jump_speed;
        self->movement->SetSpeed(speed);
        ++self->jumps;
        GameModes()->field_0x430 = true;
        if (self->movement->push != 0.0f && fn_71009e9fe0(self->movement->Magnet()))
            UnkSendAction(self->owner->animation, GameManagerIdTable().field_0x21a0.data->Key(), kActionTrack, 1,
                          base::global::timeline::AllLayers().bits);
        else if (!fn_71009e75e8(self->movement->Flagged()))
            UnkSendAction(self->owner->animation, GameManagerIdTable().field_0x1570.data->Key(), kActionTrack, 1,
                          base::global::timeline::AllLayers().bits);
        fn_7100d7c828(self->owner->Actor(), screw_attack ? &g_unk_710164b340 : &g_unk_710164b350, false);
        self->movement->field_0x2308 = false;
        if (g_tunable_samus_air_movement_state.bAllowKickJumpWithSpaceJump)
            self->has_wall = false;
        jumped = true;
    }
    if (jumped || settle || again)
        self->field_0x190 = 0.0f;

    const bool boosted = booster && fn_710033cf20(reinterpret_cast<UnkAbility*>(booster));
    if (self->has_wall) {
        // The wall jump: only with room on the side it goes to.
        const f32 side = Sign(self->facing.x);
        UnkBox2D box;
        const f32 x = self->owner->xform.m[0][3] - side * 56.0f;
        const f32 y = self->owner->xform.m[1][3];
        box.x0 = x + -56.0f;
        box.y0 = y + -28.0f;
        box.x1 = x + 56.0f;
        box.y1 = y + 28.0f;
        UnkBoxArea_l98b7e8 area(box);
        UnkTree* tree = static_cast<UnkTree*>(g_unk_7101d47310->field_0x608->field_0x820);
        UnkHitList_l98b7e8 hits;
        const bool blocked = QueryCollisionTreeForTransformedShapeOverlaps(
                                 tree, self->movement->mask, reinterpret_cast<UnkShape*>(&area),
                                 reinterpret_cast<const UnkMtx44*>(&(const Matrix44&)Identity()), &hits, 1) &&
                             hits.hits.count >= 2;
        if (!blocked) {
            UnkSendAction(self->owner->animation, 0xe89744df5df60463, kActionTrack, 0,
                          base::global::timeline::AllLayers().bits);
            Vector3 angles(0.0f, side * -1.57079637f, 0.0f);
            self->field_0x190 = 0.0f;
            if (g_tunable_samus_air_movement_state.bWallDoubleJump) {
                self->jumps = 0;
                GameModes()->field_0x430 = false;
            }
            Vector3 speed = self->movement->speed;
            speed.x = angles.y > 0.0f ? run_speed : -run_speed;
            if (boosted)
                speed.x *=
                    reinterpret_cast<const UnkBoosterTunable_l98b7e8&>(g_tunable_ability_speed_booster).wall_jump_factor;
            speed.y = space_jump ? space_jump_speed : jump_speed;
            self->movement->SetSpeed(speed);
            self->owner->vtable->SetRotation(self->owner, &angles, true);
            self->movement->field_0x2324 = true;
            self->movement->field_0x2325 = true;

            const u64 wall_jump = 0x513f480ff302b2eb;
            const u64 boosted_wall_jump = 0xd194df69ae8d8b03;
            fn_7100d7c828(self->owner->Actor(), booster && booster->State() == 6 ? &boosted_wall_jump : &wall_jump,
                          false);

            if (char* effects = self->owner->effects) {
                static CFilePathStrId s_wall_jump("actors/characters/samus/fx/walljump.bcptl", true);
                static CFilePathStrId s_boosted_wall_jump(
                    "actors/characters/samus/fx/speedbooster_jumpwall_energy.bcptl", true);
                const bool boosting = booster && booster->State() == 6;
                char* effect = fn_71011520a8(
                    effects, 0, reinterpret_cast<char*>(boosting ? &s_boosted_wall_jump : &s_wall_jump), true);
                if (effect) {
                    Vector3 position = self->owner->xform.GetTranslation();
                    const f32 facing = Sign(self->owner->xform.GetMatrix().m[2]);
                    if (boosting)
                        position = Sum(position, Vector3(-50.0f * facing, -50.0f, 0.0f));
                    else
                        position = Sum(position, Vector3(-40.0f * facing, -40.0f, 0.0f));
                    Vector3 rotation = self->owner->xform.GetAngle();
                    rotation = Sum(rotation, Vector3(0.0f, 1.57f, 0.0f));
                    if (self->lowest_point.y > position.y)
                        position.y = self->lowest_point.y;
                    PlaceEffect(effects, effect, position, rotation);
                    UnkFxObject_ovb0041* fx = reinterpret_cast<UnkFxObject_ovb0041*>(effect);
                    const Vector3 scale(1.0f, 1.0f, 1.0f);
                    fx->vtable->set_scale(fx, &scale);
                    CFXComponent_AddNamedEffect(reinterpret_cast<UnkRinkaControl_ovb0090*>(effects), fx,
                                                reinterpret_cast<UnkRinkaEntry_ruc**>(&CStrId::Empty()), nullptr, 0);
                    fn_7101152c0c(reinterpret_cast<UnkObject*>(effects), effect, true, true);
                }
            }
            if (booster)
                fn_710033e468(booster->Raw());
            fn_71009f07d8(reinterpret_cast<char*>(self->movement));
            self->has_wall = false;
        }
        self->movement->field_0x2308 = false;
        return;
    }

    if (!(jumped && !g_tunable_samus_air_movement_state.bSpinDoubleJump) &&
        fn_71009e9fe0(self->movement->Magnet()) && !boosted) {
        UnkSendAction(self->owner->animation, GameManagerIdTable().field_0x21a0.data->Key(), kActionTrack, 1,
                      base::global::timeline::AllLayers().bits);
        const f32 delay = self->config->field_0x98 - 0.2f;
        self->field_0x190 = delay < 0.0f ? 0.0f : delay;
        if (!self->movement->vtable->vf_0x3b0(self->movement) && self->movement->hold >= 0.5f) {
            const f32 run = run_speed * self->movement->push;
            Vector3 speed = self->movement->speed;
            speed.x = run;
            self->movement->SetSpeed(speed);
        }
        return;
    }

    if (self->has_magnet_hit && (self->magnet_hit.flags & 0x10)) {
        // The oil that drops off a magnetic wall.
        const UnkHitVec_ld5b268& normal = self->magnet_hit.normal;
        if (IsNear(normal.y, 0.0f)) {
            Vector3 position(self->magnet_hit.point.x, self->owner->xform.m[1][3], self->magnet_hit.point.z);
            const f32 angle = AngleToUp(normal.x, normal.y);
            PlayEffect(ModelManager(), &self->config->magnet_effect, position, Vector3(0.0f, 0.0f, angle),
                       Vector3(1.0f, 1.0f, 1.0f));
            fn_710098cb6c(reinterpret_cast<UnkAirParams_l98cb6c*>(self));
        }
        self->has_magnet_hit = false;
    } else {
        self->movement->SetField0x2304(
            reinterpret_cast<const UnkMovementTunable_l98b7e8&>(g_tunable_player_movement).field_0x58);
    }
}
