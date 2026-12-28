// CSamusMagnetGloveMovementState::CParams' unit (tools/tu_map.py unit 1466): entering the state. Takes over the
// surface the state was asked for, stops Samus, plays the action that lands them on a ceiling, a slope or a wall and
// turns them to it, and tells what the surface belongs to.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <algorithm>
#include <math.h>

#include "../../../../src/game_s7/UnkIter.h"
#include "base/CountedRef.h"
#include "base/global/CRntFile.h"
#include "base/global/CStrId.h"
#include "base/global/timeline/TLayers.h"
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "base/math/UnkSegment2D.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/ActionInsertRequest.h"
#include "game/CAbilityEnergyWave.h"
#include "game/CAnimationComponent.h"
#include "game/CCharacterMovement.h"
#include "game/CHydrogigaPolypsAttack.h"
#include "game/CMovementComponent.h"
#include "game/CSamusMagnetGloveMovementState/CParams.h"
#include "game/CScorpiusAIComponent.h"
#include "game/PropertyBag.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkAssignedSlot.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkMovementVec_71010d08d4.h"
#include "game/UnkShape.h"
#include "game/UnkStruct_71007142e8.h"
#include "game/UnkTU1141.h"
#include "game/UnkTU365.h"
#include "game/UnkTU54.h"
#include "game/UnkTU56.h"
#include "game/UnkTU811.h"
#include "game/UnkXformNode.h"
#include "game/logic/collision/CCapsuleShape2D.h"
#include "game/malloc.h"
#include "reflected/CCharClassTweakGrappleToMagnetCeilingActionTrack.h"
#include "reflected/CCharClassTweakGrappleToMagnetWallActionTrack.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector3D;
using base::math::Vector3;
using base::math::operator-;

struct CSamusMovementState2;
void fn_71009b0c74(CSamusMovementState2* self);
char* fn_7100309690(char* ability);
char* fn_7100924674(char* self, char* owner);
char* fn_7100925674(char* self, char* owner);
void fn_7100d6c334(void* shape, const Vector3* offset);

// The unit's constants: the zero vector and the forward one, and the name of the angle a grapple starts with.
__attribute__((visibility("hidden"))) extern const Vector3 g_unk_710164b3a4;
__attribute__((visibility("hidden"))) extern const Vector3 g_unk_710164b3d0;
__attribute__((visibility("hidden"))) extern CStrId g_unk_717273c6f8;

enum : s32 {
    kWall = 0,
    kCeiling = 1,
    kSlope = 2,
};

// How the state is entered: 5 is with the grapple beam.
static const s32 kFromGrapple = 5;
static const u64 kMainTrack = 0xf4061ff25a2163d6;

// A weak reference, through its handle.
struct UnkWeakRef_l9a9cdc {
    struct Handle {
        u8 pad_0x0[0x10];
        void* target;  // 0x10
    };
    Handle* handle;

    void* Get() const { return handle ? handle->target : nullptr; }
};

// A magnet surface: the edge, and what it belongs to.
struct UnkMagnetSurface_l9a9cdc {
    s32 kind;
    Vector3 normal;               // 0x4
    u8 segment[0x14];             // 0x10, a UnkSegment2D without its last word
    u32 edge;                     // 0x24
    UnkWeakRef_l9a9cdc entity;    // 0x28
    UnkWeakRef_l9a9cdc collider;  // 0x30
    Vector3 entity_position;      // 0x38
};
static_assert(sizeof(UnkMagnetSurface_l9a9cdc) == 0x48, "layout");

// What the state is asked for with.
struct UnkMagnetParams_l9a9cdc {
    u8 pad_0x0[0x48];
    s32 kind;                     // 0x48
    Vector3 point;                // 0x4c
    Vector3 normal;               // 0x58
    u8 segment[0x14];             // 0x64
    u32 edge;                     // 0x78
    u8 pad_0x7c[4];
    UnkWeakRef_l9a9cdc entity;    // 0x80
    UnkWeakRef_l9a9cdc collider;  // 0x88
    Vector3 entity_position;      // 0x90
    u8 turns_to_point;            // 0x9c
    u8 pad_0x9d[3];
    s64 action;  // 0xa0: -1 for none
};
static_assert(__builtin_offsetof(UnkMagnetParams_l9a9cdc, action) == 0xa0, "layout");

struct UnkMagnetMovement_l9a9cdc;
struct UnkMagnetMovementVtable_l9a9cdc {
    void* slots_0x0[0x208 / 8];
    void (*vf_0x208)(UnkMagnetMovement_l9a9cdc* self, const Vector3& direction);
    void* slots_0x210[(0x220 - 0x210) / 8];
    void (*vf_0x220)(UnkMagnetMovement_l9a9cdc* self);
};

struct UnkMagnetMovement_l9a9cdc {
    UnkMagnetMovementVtable_l9a9cdc* vtable;
    u8 pad_0x8[0x40 - 0x8];
    CVector3D field_0x40;
    u8 pad_0x4c[0x58 - 0x4c];
    CVector3D field_0x58;
    u8 pad_0x64[0xf9 - 0x64];
    bool field_0xf9;
    u8 pad_0xfa[0x104 - 0xfa];
    bool field_0x104;
    u8 pad_0x105[0x10c - 0x105];
    Vector3 field_0x10c;
    u8 pad_0x118[0x208 - 0x118];
    Vector3 field_0x208;
    u8 pad_0x214[0x284 - 0x214];
    Transform aim;  // 0x284
    Vector3 field_0x2e0;
    Vector3 field_0x2ec;
    u8 pad_0x2f8[0x338 - 0x2f8];
    Transform body;  // 0x338
    u8 pad_0x394[2];
    bool enabled;  // 0x396
    u8 pad_0x397[0x2324 - 0x397];
    bool field_0x2324;
    bool field_0x2325;

    CVector3D Facing() const { return field_0x40; }
    CVector3D Direction() const { return field_0x58; }
    void SetFacing(const Vector3& direction) { vtable->vf_0x208(this, direction); }
};
static_assert(__builtin_offsetof(UnkMagnetMovement_l9a9cdc, field_0x2e0) == 0x2e0, "layout");
static_assert(__builtin_offsetof(UnkMagnetMovement_l9a9cdc, enabled) == 0x396, "layout");
static_assert(__builtin_offsetof(UnkMagnetMovement_l9a9cdc, field_0x2324) == 0x2324, "layout");

// A capsule collision shape: its kind (slot 0x18), its offset (slot 0x68) and what recomputes it after its
// dimensions change (slot 0x80).
struct UnkCapsule_l9a9cdc {
    void** vtable;
    u8 pad_0x8[0xa8 - 0x8];
    Vector3 size;  // 0xa8
    u32 field_0xb4;

    s32 GetKind() { return reinterpret_cast<s32 (*)(UnkCapsule_l9a9cdc*)>(vtable[0x18 / 8])(this); }
    Vector3 GetOffset() { return reinterpret_cast<Vector3 (*)(UnkCapsule_l9a9cdc*)>(vtable[0x68 / 8])(this); }
    void Update() { reinterpret_cast<void (*)(UnkCapsule_l9a9cdc*)>(vtable[0x80 / 8])(this); }
    Vector3 GetSize() const { return size; }
    void SetSize(const Vector3& new_size, u32 new_field_0xb4) {
        size = new_size;
        field_0xb4 = new_field_0xb4;
        Update();
    }
};

struct UnkCharge_l9a9cdc {
    u8 pad_0x0[0x10];
    s32 stage;  // 0x10
};

struct UnkGun_l9a9cdc {
    u8 pad_0x0[0x50];
    UnkCharge_l9a9cdc* charge;  // 0x50
};

struct UnkMagnetAnimation_l9a9cdc {
    u8 pad_0x0[0x80];
    PropertyBag bag;  // 0x80
};

struct UnkMagnetOwner_l9a9cdc {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
    u8 pad_0x94[0x220 - 0x94];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x2b0 - 0x228];
    UnkGun_l9a9cdc* gun;  // 0x2b0
    u8 pad_0x2b8[0x2e0 - 0x2b8];
    UnkAbilitySet* abilities;  // 0x2e0
};
static_assert(__builtin_offsetof(UnkMagnetOwner_l9a9cdc, abilities) == 0x2e0, "layout");

// The part of the state that holds on to something: it begins at the movement.
struct UnkMagnetHold_l9a9cdc {
    UnkMagnetMovement_l9a9cdc* movement;
    u8 pad_0x8[0x1b0 - 0x8];
    UnkWeakRef_l9a9cdc entity;  // 0x1b0, the surface's
};

struct UnkMagnetState_l9a9cdc {
    u8 pad_0x0[0x30];
    UnkMagnetOwner_l9a9cdc* owner;        // 0x30
    UnkMagnetMovement_l9a9cdc* movement;  // 0x38
    u8 pad_0x40[0x188 - 0x40];
    UnkMagnetParams_l9a9cdc* params;  // 0x188
    f32 landing;                      // 0x190
    f32 field_0x194;
    u8 pad_0x198[8];
    bool entered;  // 0x1a0
    u8 pad_0x1a1[0x1c0 - 0x1a1];
    UnkMagnetSurface_l9a9cdc surface;  // 0x1c0
    u8 pad_0x208[0x254 - 0x208];
    bool turning;  // 0x254
    u8 pad_0x255[0x26c - 0x255];
    Vector3 way;               // 0x26c
    UnkCapsule_l9a9cdc shape;  // 0x278

    UnkMagnetHold_l9a9cdc* Hold() { return reinterpret_cast<UnkMagnetHold_l9a9cdc*>(&movement); }
};
static_assert(__builtin_offsetof(UnkMagnetState_l9a9cdc, shape) == 0x278, "layout");

struct UnkGloveTunable_l9a9cdc {
    u8 pad_0x0[0x50];
    f32 field_0x50;
};

// The ids of the game manager's table that the state uses.
struct UnkMagnetIds_l9a9cdc {
    u8 pad_0x0[0x1210];
    CStrId field_0x1210;
};

struct UnkManagerFlags_l9a9cdc {
    u8 pad_0x0[0x430];
    bool field_0x430;
};

// The track that fills a request in.
struct UnkGrappleTrack_l9a9cdc {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18(ActionInsertRequest* request);
};

// A sliding block's movement, which is told who holds on to it.
struct UnkHeldBlock_l9a9cdc {
    void** vtable;

    void vf_0x168(UnkMagnetOwner_l9a9cdc* owner) {
        reinterpret_cast<void (*)(UnkHeldBlock_l9a9cdc*, UnkMagnetOwner_l9a9cdc*)>(vtable[0x168 / 8])(this, owner);
    }
};

inline Vector3 operator*(f32 s, const Vector3& v) { return Vector3(s * v.x, s * v.y, s * v.z); }
inline Vector3 operator+(const Vector3& a, const Vector3& b) { return Vector3(a.x + b.x, a.y + b.y, a.z + b.z); }

inline bool IsNear_l9a9cdc(f32 a, f32 b, f32 tolerance) { return a - tolerance <= b && a + tolerance >= b; }

inline f32 Sign_l9a9cdc(f32 value) { return (value > 0.0f) - (value < 0.0f); }

// fn_710007a7f0 reads the direction in place (UnkTU54.h declares it by value).
inline Vector3 DirectionAngles_l9a9cdc(const Vector3& direction) {
    return reinterpret_cast<Vector3 (*)(const Vector3&)>(fn_710007a7f0)(direction);
}

inline f32 Along_l9a9cdc(const CVector3D& a, const Vector3& b) { return a.x * b.x + a.y * b.y + a.z * b.z; }

// The same product with its three terms worked out first.
inline f32 Across_l9a9cdc(const CVector3D& a, const CVector3D& b) {
    const CVector3D terms = {a.x * b.x, a.y * b.y, a.z * b.z};
    return terms.x + terms.y + terms.z;
}

// The forward direction turned by the angles.
inline Vector3 Forward_l9a9cdc(const Vector3& angles) {
    return fn_710007a450(const_cast<Vector3*>(&g_unk_710164b3d0), &angles);
}

// The record of the value whose name hashes to `key`, or the end of the records when there is none.
static inline PropertyRecord* FindRecord_l9a9cdc(PropertyBag& bag, u64 key) {
    PropertyRecord* records = bag.records.data;
    UnkIter<PropertyRecord> first{records};
    UnkIter<PropertyRecord> last{&records[bag.records.count]};
    return std::find_if(first, last, [key](const PropertyRecord& r) { return r.key == key; }).p;
}

// Reads the number stored under `key` (a float, or an integer made a float) into `out`, if there is one.
inline bool ReadNumber_l9a9cdc(PropertyBag& bag, const CStrId& key, f32* out) {
    PropertyRecord* it = FindRecord_l9a9cdc(bag, key.data->Key());
    if (it == &bag.records.data[bag.records.count])
        return false;
    switch (it->kind) {
    case 'f':
        CRntFile_Seek(&bag.stream, it->position, 0);
        fn_710007c70c(&bag.stream, out, 4);
        return true;
    case 'i': {
        s32 value;
        CRntFile_Seek(&bag.stream, it->position, 0);
        fn_710007c70c(&bag.stream, &value, 4);
        *out = value;
        return true;
    }
    }
    return false;
}

static inline void Send(UnkMagnetState_l9a9cdc* self, const ActionInsertRequest& request) {
    CAnimationComponent_SendActionRequestRecordToTrack(
        reinterpret_cast<UnkStruct_7101176ea8*>(self->owner->animation),
        reinterpret_cast<const UnkRequest_7101176ea8*>(&request), kMainTrack);
}

void fn_71009a9cdc(UnkMagnetState_l9a9cdc* self, s32 how) {
    fn_71009b0c74(reinterpret_cast<CSamusMovementState2*>(self));
    UnkMagnetHold_l9a9cdc* hold = self->Hold();
    self->movement->field_0x2324 = false;
    self->movement->field_0x2325 = false;

    self->surface.kind = self->params->kind;
    self->surface.normal = self->params->normal;
    fn_7100125b44(reinterpret_cast<UnkSegment2D*>(self->surface.segment),
                  reinterpret_cast<const UnkSegment2D*>(self->params->segment));
    self->surface.edge = self->params->edge;
    fn_710031d208(reinterpret_cast<base::CountedRef*>(&hold->entity),
                  reinterpret_cast<const base::CountedRef*>(&self->params->entity));
    const UnkWeakRef_l9a9cdc& collider = self->params->collider;
    fn_71002a5d1c(reinterpret_cast<UnkAssignedSlot*>(&self->surface.collider),
                  reinterpret_cast<const UnkAssignedSlot*>(&collider));
    self->surface.entity_position = self->params->entity_position;

    UnkMagnetMovement_l9a9cdc* movement = self->movement;
    if (movement->enabled) {
        movement->field_0x2e0 = Vector3(0.0f, 0.0f, 0.0f);
        movement->field_0x2ec = Vector3(0.0f, 0.0f, 0.0f);
    }
    self->landing = 0.1f;
    self->field_0x194 = 0.0f;
    fn_71010d08d4(reinterpret_cast<UnkMovement_71010d08d4*>(self->movement),
                  reinterpret_cast<const UnkMovementVec_71010d08d4*>(&g_unk_710164b3a4), true);
    self->movement->field_0x208 = Vector3(0.0f, 0.0f, 0.0f);

    // The state's own shape is Samus' capsule, slightly smaller.
    UnkCapsule_l9a9cdc* capsule = reinterpret_cast<UnkCapsule_l9a9cdc*>(
        fn_7100976588(reinterpret_cast<UnkFlagged*>(self->movement))->field_0x158);
    if (capsule && capsule->GetKind() == 8) {
        self->shape.SetSize(capsule->GetSize(), capsule->field_0xb4);
        const Vector3 offset = capsule->GetOffset();
        fn_7100d6c334(&self->shape, &offset);
        fn_7100d60184(&self->shape, 0.999f);
    }

    if (UnkAbilitySet* abilities = self->owner->abilities) {
        const UnkMagnetIds_l9a9cdc& ids = reinterpret_cast<const UnkMagnetIds_l9a9cdc&>(GameManagerIdTable());
        if (UnkAbility* ability = fn_71003012f8(abilities, ids.field_0x1210))
            fn_7100309690(reinterpret_cast<char*>(ability));
    }

    switch (self->surface.kind) {
    case kCeiling:
    case kSlope: {
        const UnkCharge_l9a9cdc* charge = self->owner->gun->charge;
        const bool aiming = charge && charge->stage == 2;
        self->field_0x194 =
            reinterpret_cast<const UnkGloveTunable_l9a9cdc&>(g_tunable_samus_magnet_glove_movement_state).field_0x50;

        ActionInsertRequest request(ActionInsertRequest::DefaultTime(), ActionInsertRequest::DefaultStart(),
                                    base::global::timeline::AllLayers().bits);
        request.action = aiming ? 0xac5125a8ec96858b : 0x9e113822e8f190c5;
        if (how == kFromGrapple) {
            request.action = 0xe38a9da46c7bdd36;
            UnkTrackQuery query = {CCharClassTweakGrappleToMagnetCeilingActionTrack::refl_GetClass(), nullptr, -1.0f};
            fn_710117b08c(self->owner->animation, &query);
            if (query.result) {
                reinterpret_cast<UnkGrappleTrack_l9a9cdc*>(query.result)->vf_0x18(&request);
            } else {
                PropertyBag& bag = reinterpret_cast<UnkMagnetAnimation_l9a9cdc*>(self->owner->animation)->bag;
                f32 angle;
                if (ReadNumber_l9a9cdc(bag, g_unk_717273c6f8, &angle)) {
                    if (angle > 65.0f)
                        request.action = 0x1de0218d852e1765;
                    else if (angle < -10.0f)
                        request.action = 0xc524ab14f1f4c0e0;
                }
            }
            request.insertFlags.bits |= 8;
        } else {
            UnkMagnetMovement_l9a9cdc* mover = self->movement;
            const CVector3D facing = mover->Facing();
            const CVector3D direction = mover->Direction();
            const f32 onward = aiming ? Along_l9a9cdc(direction, mover->field_0x10c)
                                      : Across_l9a9cdc(facing, direction);
            const f32 distance = fabsf(self->params->point.x - self->owner->xform.m[0][3]);
            UnkShape* body = fn_7100976588(reinterpret_cast<UnkFlagged*>(mover));
            if (body->field_0x60)
                body->vf_0x98();
            const bool may_turn = self->params->turns_to_point != 0;
            const f32 reach = (body->field_0x48 - body->field_0x40) * 0.5f;
            const bool outside = distance >= reach;
            const bool turns = may_turn && outside;
            if (turns) {
                // The point is outside of Samus' width: they turn to it.
                const Vector3 position = self->owner->xform.GetTranslation();
                const Vector3& point = self->params->point;
                const CVector3D way = base::math::Normalized(
                    CVector3D{point.x - position.x, point.y - position.y, point.z - position.z});
                const base::math::Matrix44& matrix = self->owner->xform.GetMatrix();
                const Vector3 forward(matrix.m[2], matrix.m[6], matrix.m[10]);
                f32 along;
                if (fn_710117b348(self->owner->animation, fn_7100d2b3a8())) {
                    UnkStruct_71007142e8 motion;
                    fn_71007142e8(&motion);
                    fn_7101179d08(self->owner->animation, &motion, &g_unk_717270ec68);
                    along = Along_l9a9cdc(way, Forward_l9a9cdc(movement->body.GetAngle() + motion.xform.GetAngle()));
                } else {
                    along = Along_l9a9cdc(way, forward);
                }
                if (!IsNear_l9a9cdc(along, 0.0f, 0.1f)) {
                    const u64 on = 0xd1527958b6f7c161;
                    const u64 on_aiming = 0x486fdd0efd20a9eb;
                    const u64 back = 0x3ac9300398e6b7db;
                    const u64& action = along > 0.0f ? (aiming ? on_aiming : on) : back;
                    request.action = action;
                }
            } else if (onward > 0.0f) {
                request.action = aiming ? 0xc534f700dd7860e3 : 0x530cc5ce8f872d32;
            }
        }
        request.insertFlags.bits |= 1;
        Send(self, request);

        self->movement->SetFacing(Sign_l9a9cdc(movement->body.GetAngle().y) * Vector3(1.0f, 0.0f, 0.0f));
        break;
    }
    case kWall: {
        ActionInsertRequest request(ActionInsertRequest::DefaultTime(), ActionInsertRequest::DefaultStart(),
                                    base::global::timeline::AllLayers().bits);
        // Whether they aim away from the wall.
        const bool enabled = movement->enabled;
        bool turned = false;
        if (enabled) {
            turned = (self->surface.normal.x < 0.0f && movement->aim.GetAngle().y > 1.5f) ||
                     (self->surface.normal.x >= 0.0f && movement->aim.GetAngle().y < -1.5f);
        }
        if (enabled && self->params->action == -1) {
            request.action = 0xff4b2d55ce041fba;
            if (fabsf(self->params->point.y - self->owner->xform.m[1][3]) > 40.0f)
                request.action = turned ? 0x6b6dbe5e0f4839b3 : 0xf98f85e4cb7c8f50;
            else if (turned)
                request.action = 0xa435dd817fde6a86;
        } else if (self->params->action != -1) {
            request.action = self->params->action;
        }
        if (how == kFromGrapple) {
            request.action = 0x352f42ee49f1e9ea;
            UnkTrackQuery query = {CCharClassTweakGrappleToMagnetWallActionTrack::refl_GetClass(), nullptr, -1.0f};
            fn_710117b08c(self->owner->animation, &query);
            if (query.result)
                reinterpret_cast<UnkGrappleTrack_l9a9cdc*>(query.result)->vf_0x18(&request);
            turned = false;
        }
        request.insertFlags.bits |= 9;
        Send(self, request);

        const Vector3 angles = DirectionAngles_l9a9cdc(self->surface.normal);
        const f32 side = turned ? -1.0f : 1.0f;
        movement->body.SetAngle(side * angles);
        self->movement->SetFacing(side * self->surface.normal);
        break;
    }
    }

    if (self->movement->field_0xf9)
        self->movement->vtable->vf_0x220(self->movement);
    self->movement->field_0x104 = false;
    reinterpret_cast<UnkManagerFlags_l9a9cdc*>(g_unk_7101d47310)->field_0x430 = false;

    // What the surface belongs to is told that Samus holds on to it.
    if (hold->entity.Get()) {
        if (UnkSlidingBlockMovement* block = fn_710054a2cc(hold->entity.Get()))
            reinterpret_cast<UnkHeldBlock_l9a9cdc*>(block)->vf_0x168(self->owner);
        if (UnkSmTarget_b60* target = fn_71005b6320(hold->entity.Get()))
            fn_7100924674(reinterpret_cast<char*>(target), reinterpret_cast<char*>(self->owner));
        if (void* target = fn_7100692bb0(hold->entity.Get()))
            fn_7100925674(static_cast<char*>(target), reinterpret_cast<char*>(self->owner));
    }
    self->entered = true;
    self->turning = false;
    self->way = self->movement->field_0x10c;
}
