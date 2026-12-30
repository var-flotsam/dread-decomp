// UnkTU1501 (CSamusMovement's unit): builds the action request for running up to a wall: probes the wall ahead at
// three heights and picks the track's action for what the hands find there.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "base/global/timeline/TLayers.h"
#include "base/math/CVector.h"
#include "base/math/Vector3.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/ActionInsertRequest.h"
#include "game/CBreakableTileGroup.h"
#include "game/CCharacterMovement.h"
#include "game/CFrozenComponent.h"
#include "game/CInventoryComponent.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkAssignedSlot.h"
#include "game/UnkGameManager.h"
#include "game/UnkItemProperties.h"
#include "game/UnkTU1501.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU365.h"
#include "game/UnkVec3fOps.h"
#include "game_s2/WeakHandle.h"
#include "reflected/CCharClassToRunNearWallTrack.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;

struct UnkNearWallMovement_l9ed9bc {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
    u8 pad_0x38[0x20];
    f32 view_x;  // 0x58
    u8 pad_0x5c[0x128 - 0x5c];
    WeakHandle* contact;  // 0x128, what it touches
    u8 pad_0x130[0xc];
    Vector3 position;  // 0x13c
    u8 pad_0x148[0x3cc - 0x148];
    u32 mask;  // 0x3cc
};
static_assert(__builtin_offsetof(UnkNearWallMovement_l9ed9bc, mask) == 0x3cc, "layout");

// The component a hit is on, and its actor.
struct UnkHitComponent_l9ed9bc : base::reflection::ReflectedObject {
    u8 pad_0x8[0x28];
    UnkActor* owner;  // 0x30
};
struct UnkHitTarget_l9ed9bc {
    virtual void vf_0x0();
    virtual void vf_0x8();
    UnkHitTarget_l9ed9bc* next;
    UnkHitComponent_l9ed9bc* component;  // 0x10

    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual u32 GetFlags();  // vf_0x58
};
struct UnkHitObject_l9ed9bc : base::RefCounted {
    UnkHitTarget_l9ed9bc* target;  // 0x10
};

// A reference to a counted object, released when the count drops to zero; assigned out of line.
struct UnkHitRef_l9ed9bc {
    UnkHitObject_l9ed9bc* ptr;

    UnkHitRef_l9ed9bc() : ptr(nullptr) {}
    ~UnkHitRef_l9ed9bc() {
        if (UnkHitObject_l9ed9bc* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
    UnkHitRef_l9ed9bc& operator=(const UnkHitRef_l9ed9bc& other) asm("fn_71002a5d1c");
};

struct UnkHitVec_l9ed9bc {
    f32 x, y, z;

    UnkHitVec_l9ed9bc(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
    UnkHitVec_l9ed9bc& operator=(const UnkHitVec_l9ed9bc& o) {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }
};

// A collision hit (0x48 bytes): the object hit and a second reference, an id, the point, two vectors and flags.
struct UnkHit_l9ed9bc {
    UnkHitRef_l9ed9bc object;
    UnkHitRef_l9ed9bc field_0x8;
    s32 id;
    UnkHitVec_l9ed9bc point;
    UnkHitVec_l9ed9bc field_0x20;
    UnkHitVec_l9ed9bc normal;
    u32 field_0x38;
    u32 flags;
    u32 field_0x40;

    UnkHit_l9ed9bc()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), field_0x38(0),
          flags(0), field_0x40(0) {}
    UnkHit_l9ed9bc& operator=(const UnkHit_l9ed9bc& o) {
        object = o.object;
        field_0x8 = o.field_0x8;
        id = o.id;
        point = o.point;
        field_0x20 = o.field_0x20;
        normal = o.normal;
        field_0x38 = o.field_0x38;
        flags = o.flags;
        field_0x40 = o.field_0x40;
        return *this;
    }

    UnkHitTarget_l9ed9bc* Target() const {
        UnkHitObject_l9ed9bc* p = *reinterpret_cast<UnkHitObject_l9ed9bc* const*>(&object);
        return p ? p->target : nullptr;
    }
    const Vector3& Normal() const { return reinterpret_cast<const Vector3&>(normal); }
};
static_assert(sizeof(UnkHit_l9ed9bc) == 0x48, "UnkHit_l9ed9bc layout");

// A query's callback object: the closest hit so far.
struct UnkHitQuery_l9ed9bc {
    void** vtable;
    UnkHit_l9ed9bc hit;
    bool field_0x50;
    u32 field_0x54;

    UnkHitQuery_l9ed9bc() { vtable = g_unk_7101a20ed8 + 2; }
    ~UnkHitQuery_l9ed9bc() { vtable = g_unk_7101a20ed8 + 2; }
};

// The segment query's: with the segment's origin.
struct UnkSegmentQuery_l9ed9bc : UnkHitQuery_l9ed9bc {
    CVector3D origin;
    u64 field_0x68;

    explicit UnkSegmentQuery_l9ed9bc(const Vector3& o) {
        vtable = g_unk_7101a20fa8 + 2;
        field_0x50 = false;
        origin.x = o.x;
        origin.y = o.y;
        origin.z = o.z;
        field_0x68 = 0;
    }
    ~UnkSegmentQuery_l9ed9bc() {}
};
static_assert(sizeof(UnkSegmentQuery_l9ed9bc) == 0x70, "UnkSegmentQuery_l9ed9bc layout");

// The segment fn_7100d5c518 tests: its two ends and the vector between them.
struct UnkSegment_l9ed9bc {
    CVector2D start;
    CVector2D end;
    CVector2D delta;

    UnkSegment_l9ed9bc(const Vector3& s, const Vector3& e) {
        start.x = s.x;
        start.y = s.y;
        end.x = e.x;
        end.y = e.y;
        delta.x = e.x - s.x;
        delta.y = e.y - s.y;
    }
};

// The collision box of the movement's shape under its own transform.
struct UnkBounds_l9ed9bc {
    CVector3D min;
    CVector3D max;

    f32 Height() const { return max.y - min.y; }
};
struct UnkCollisionShape_l9ed9bc {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual UnkBounds_l9ed9bc GetBounds(const UnkMtx44& xf);  // vf_0x28
    u8 transform[0x40];  // 0x8
};
struct UnkCollider_l9ed9bc {
    u8 pad_0x0[0x158];
    UnkCollisionShape_l9ed9bc* shape;  // 0x158
};

// The track as the request's filler (slot 0x18) sees it.
struct UnkRequestTrack_l9ed9bc {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void FillRequest(ActionInsertRequest* request);  // vf_0x18
};

static inline const CCharClassToRunNearWallTrack* Track(const UnkTrackQuery& found) {
    return static_cast<const CCharClassToRunNearWallTrack*>(found.result);
}

static inline f32 Sign(f32 v) {
    return static_cast<f32>((v > 0.0f) - (v < 0.0f));
}

static inline CGameBBPropID& QualifiedId_l9ed9bc(UnkPropertyEx<>& item) {
    CGameBBPropID& qid = ItemQualifiedId(item);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(item), g_empty_str_id);
    return qid;
}

static inline bool Probe(UnkTree* tree, u32 mask, const UnkSegment_l9ed9bc& segment, UnkSegmentQuery_l9ed9bc& query) {
    return fn_7100d5c518(tree, mask, reinterpret_cast<const UnkBox*>(&segment), &query, 2);
}

// The component a hit is on, when it is of the class.
static inline UnkHitComponent_l9ed9bc* ComponentOf(const UnkHit_l9ed9bc& hit, const base::reflection::CClass* (*cls)()) {
    UnkHitTarget_l9ed9bc* target = hit.Target();
    if (!target || !target->component)
        return nullptr;
    UnkHitComponent_l9ed9bc* component = target->component;
    return fn_710009d50c(component->refl_GetDynamicClass(), cls()) ? component : nullptr;
}

// Whether a hit is on an enemy that is not frozen, which no hand goes on.
inline bool IsLiveEnemy_l9ed9bc(const UnkHit_l9ed9bc& hit) {
    UnkHitComponent_l9ed9bc* component = ComponentOf(hit, fn_710085fc44);
    if (!component || !component->owner || !component->owner->field_0x240)
        return false;
    void* frozen = component->owner->field_0x2c8;
    return !frozen || !fn_71007f9f20(frozen);
}

// Takes what a query hit as the wall, with the action to play there.
static inline void PlayAt(ActionInsertRequest& request, const base::global::CStrId& action, UnkHit_l9ed9bc& wall,
                          const UnkSegmentQuery_l9ed9bc& query) {
    request.action = action.data->Key();
    wall = query.hit;
}

// The same, with the track's own action.
static inline void PlayDefaultAt(ActionInsertRequest& request, const UnkTrackQuery& found, UnkHit_l9ed9bc& wall,
                                 const UnkSegmentQuery_l9ed9bc& query) {
    reinterpret_cast<UnkRequestTrack_l9ed9bc*>(found.result)->FillRequest(&request);
    wall = query.hit;
}

ActionInsertRequest fn_71009ed9bc(UnkMovement_l9b3df0* movement, bool flag) {
    UnkNearWallMovement_l9ed9bc* self = reinterpret_cast<UnkNearWallMovement_l9ed9bc*>(movement);
    UnkTrackQuery found = {CCharClassToRunNearWallTrack::refl_GetClass(), nullptr, -1.0f};
    fn_710117b08c(static_cast<UnkAnimationComponent*>(self->owner->field_0x220), &found);
    ActionInsertRequest request(ActionInsertRequest::DefaultTime(), ActionInsertRequest::DefaultStart(),
                                base::global::timeline::AllLayers().bits);
    if (!found.result)
        return request;
    reinterpret_cast<UnkRequestTrack_l9ed9bc*>(found.result)->FillRequest(&request);
    request.action = -1;
    if (flag)
        request.insertFlags.bits |= 1;
    if (!self->contact || !self->contact->target)
        return request;

    UnkTree* tree = static_cast<UnkTree*>(g_unk_7101d47310->field_0x608->field_0x820);
    Vector3 ahead = Vector3(1.0f, 0.0f, 0.0f) * Sign(self->view_x);
    Vector3 reach = ahead * 100.0f;

    Vector3 chest = self->position + Vector3(0.0f, 149.9f, 0.0f);
    UnkSegment_l9ed9bc middle_segment(chest, chest + reach);
    UnkSegmentQuery_l9ed9bc middle(chest);
    bool middle_hit = Probe(tree, self->mask, middle_segment, middle);
    if (!flag) {
        UnkHitTarget_l9ed9bc* target = middle.hit.Target();
        if (target && (target->GetFlags() & 0x200000))
            return request;
    }

    UnkHit_l9ed9bc wall;
    if (middle_hit && Dot(middle.hit.Normal(), ahead) <= -0.85f) {
        PlayDefaultAt(request, found, wall, middle);
    } else {
        UnkCollisionShape_l9ed9bc* shape =
            reinterpret_cast<UnkCollider_l9ed9bc*>(fn_7100976588(reinterpret_cast<UnkFlagged*>(movement)))->shape;
        Vector3 top =
            self->position +
            Vector3(0.0f, 1.0f, 0.0f) *
                (shape->GetBounds(reinterpret_cast<const UnkMtx44&>(shape->transform)).Height() - 0.001f);
        UnkSegment_l9ed9bc high_segment(top, self->position + Vector3(0.0f, 209.99998f, 0.0f) + reach);
        UnkSegmentQuery_l9ed9bc high(top);
        bool high_hit = Probe(tree, self->mask, high_segment, high);

        Vector3 knee = self->position + Vector3(0.0f, 50.0f, 0.0f);
        UnkSegment_l9ed9bc low_segment(knee, knee + reach);
        UnkSegmentQuery_l9ed9bc low(knee);
        bool low_hit = Probe(tree, self->mask, low_segment, low);

        Vector3 down(0.0f, -1.0f, 0.0f);
        if (high_hit && low_hit) {
            if (fn_71011428bc(self->owner->field_0x270, QualifiedId_l9ed9bc(g_unk_717275a8d8))) {
                if (Dot(low.hit.Normal(), down) >= 0.0f)
                    PlayAt(request, Track(found)->sLowAction, wall, low);
            } else if (Dot(high.hit.Normal(), down) >= 0.0f) {
                const base::global::CStrId& action =
                    IsLiveEnemy_l9ed9bc(high.hit) ? Track(found)->sNoHandAction : Track(found)->sHighAction;
                request.action = action.data->Key();
                wall = high.hit;
            }
        } else if (low_hit) {
            const CCharClassToRunNearWallTrack* track = Track(found);
            PlayAt(request,
                   track->*(middle_hit ? &CCharClassToRunNearWallTrack::sLowAction
                                       : &CCharClassToRunNearWallTrack::sNoHandAction),
                   wall, low);
        } else if (high_hit) {
            PlayAt(request, Track(found)->sHighAction, wall, high);
        } else if (middle_hit) {
            PlayDefaultAt(request, found, wall, middle);
        }
    }

    // A tile that is about to break is no wall.
    if (UnkHitComponent_l9ed9bc* tiles = ComponentOf(wall, fn_7100ca0484)) {
        if (!fn_7100ca2048(tiles, &wall.point, 1))
            request.action = -1;
    }
    return request;
}
