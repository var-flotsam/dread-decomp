// CSamusFloorSlideMovementState (unit 1459): looks at the floor ahead of Samus while she slides. A slope of
// about 45 or 26 degrees, or no floor beyond her front edge, picks the action that starts or ends the slide on
// a slope and the state to go to.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/RefCounted.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/ActionInsertRequest.h"
#include "game/CAnimationComponent.h"
#include "game/CMovementComponent.h"
#include "game/UnkActionSend.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU2689.h"
#include "game/UnkTU365.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

// A reference to a counted object, released when the count drops to zero.
struct UnkSlopeHitRef_l9933dc {
    base::RefCounted* ptr;

    UnkSlopeHitRef_l9933dc() : ptr(nullptr) {}
    ~UnkSlopeHitRef_l9933dc() {
        if (base::RefCounted* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
};

struct UnkSlopeHitVec_l9933dc {
    f32 x, y, z;

    UnkSlopeHitVec_l9933dc(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
};

// A collision hit (0x48 bytes).
struct UnkSlopeHit_l9933dc {
    UnkSlopeHitRef_l9933dc object;
    UnkSlopeHitRef_l9933dc field_0x8;
    s32 id;
    UnkSlopeHitVec_l9933dc point;
    UnkSlopeHitVec_l9933dc field_0x20;
    UnkSlopeHitVec_l9933dc normal;
    u32 field_0x38;
    u32 flags;
    u32 field_0x40;

    UnkSlopeHit_l9933dc()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), field_0x38(0),
          flags(0), field_0x40(0) {}
};
static_assert(sizeof(UnkSlopeHit_l9933dc) == 0x48, "UnkSlopeHit_l9933dc layout");

// The segment query's callback object: the closest hit and the segment's origin.
struct UnkSlopeQuery_l9933dc {
    void** vtable;
    UnkSlopeHit_l9933dc hit;
    bool field_0x50;
    u32 field_0x54;
    CVector3D origin;
    u64 field_0x68;

    explicit UnkSlopeQuery_l9933dc(const CVector3D& o) {
        vtable = g_unk_7101a20fa8 + 2;
        field_0x50 = false;
        origin.x = o.x;
        origin.y = o.y;
        origin.z = o.z;
        field_0x68 = 0;
    }
    ~UnkSlopeQuery_l9933dc() { vtable = g_unk_7101a20ed8 + 2; }
};

// The segment fn_7100d5c518 tests: its two ends and the vector between them.
struct UnkSlopeSegment_l9933dc {
    CVector2D start;
    CVector2D end;
    CVector2D delta;

    UnkSlopeSegment_l9933dc(const CVector2D& s, const CVector2D& e) {
        start.x = s.x;
        start.y = s.y;
        end.x = e.x;
        end.y = e.y;
        delta.x = e.x - s.x;
        delta.y = e.y - s.y;
    }
};

// The init track of the 45-degree slide: fills the start request in.
struct UnkSlideInitTrack_l9933dc {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18(ActionInsertRequest* request);
};

// What fn_71010d7aac returns: the movement's box, refreshed when its flag is set.
struct UnkSlideBox_l9933dc {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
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
    virtual void vf_0x90();
    virtual void vf_0x98();
    u8 pad_0x8[0x38];
    CVector2D min;  // 0x40
    CVector2D max;  // 0x48
    u8 pad_0x50[0x10];
    bool dirty;  // 0x60
};
static_assert(__builtin_offsetof(UnkSlideBox_l9933dc, dirty) == 0x60, "box layout");

struct UnkSlideFloorPart_l9933dc {
    u8 pad_0x0[0x10];
    void* field_0x10;
};

struct UnkSlideFloor_l9933dc {
    u8 pad_0x0[0x128];
    UnkSlideFloorPart_l9933dc* field_0x128;
    u8 pad_0x130[0x24];
    CVector3D normal;  // 0x154
};
static_assert(__builtin_offsetof(UnkSlideFloor_l9933dc, normal) == 0x154, "floor layout");

// The owner as this state uses it: its components.
struct UnkSlideOwner_l9933dc {
    u8 pad_0x0[0x1f8];
    UnkSlideFloor_l9933dc* floor;      // 0x1f8
    UnkPlayerMovementCache* cache;     // 0x200
    UnkGroundPlayer_b52* movement;     // 0x208
    u8 pad_0x210[0x10];
    UnkAnimationComponent* animation;  // 0x220
};
static_assert(__builtin_offsetof(UnkSlideOwner_l9933dc, animation) == 0x220, "owner layout");

struct UnkFloorSlide_l9933dc {
    u8 pad_0x0[0x30];
    UnkSlideOwner_l9933dc* owner;  // 0x30
    UnkMove_b152* movement;        // 0x38
    u8 pad_0x40[0x158];
    s32 state;  // 0x198

    const UnkActor* Actor() const { return reinterpret_cast<const UnkActor*>(owner); }
    const base::math::Matrix44& Placement() const {
        return *reinterpret_cast<const base::math::Matrix44*>(Actor()->field_0x38);
    }
};
static_assert(__builtin_offsetof(UnkFloorSlide_l9933dc, state) == 0x198, "state layout");

struct UnkFloorSlide_l9931f4;

static constexpr u64 kMainTrack = 0xf4061ff25a2163d6;

static inline s32 Sign(f32 v) {
    return (v > 0.0f) - (v < 0.0f);
}

static inline f32 Clamp(f32 v, f32 low, f32 high) {
    return v <= low ? low : v >= high ? high : v;
}

// The angle between two unit vectors.
static inline f32 AngleBetween(const CVector3D& a, const CVector3D& b) {
    return acosf(Clamp(base::math::Dot(a, b), -1.0f, 1.0f));
}

static inline bool IsNear(f32 v, f32 target, f32 tolerance) {
    return v - tolerance <= target && v + tolerance >= target;
}

// Whether the movement refuses the hit.
static inline bool IsRefused(UnkMove_b152* movement, UnkSlopeHit_l9933dc* hit) {
    u64 blocker = 0;
    return fn_71010d9638(movement, reinterpret_cast<UnkHitInfo_b152*>(hit), &blocker);
}

void fn_71009933dc(UnkFloorSlide_l9931f4* slide) {
    UnkFloorSlide_l9933dc* self = reinterpret_cast<UnkFloorSlide_l9933dc*>(slide);
    if (self->state == 3)
        return;
    UnkAnimationComponent* animation = self->owner->animation;
    if (!animation)
        return;
    UnkSlideFloor_l9933dc* floor = self->owner->floor;
    if (!floor || !floor->field_0x128 || !floor->field_0x128->field_0x10 || !self->owner->cache)
        return;
    auto* box = static_cast<UnkSlideBox_l9933dc*>(fn_71010d7aac(self->owner->cache));
    if (!box)
        return;
    UnkGroundPlayer_b52* movement = self->owner->movement;
    if (!movement)
        return;
    if (box->dirty)
        box->vf_0x98();

    s32 facing = Sign(fn_710002614c(&self->Placement()).m[2]);
    f32 y = self->Placement().m[7];
    CVector2D ahead{self->Placement().m[3] + (facing < 0 ? -130.0f : 130.0f), y};
    UnkSlopeSegment_l9933dc down(ahead, CVector2D{ahead.x, ahead.y - 300.0f});
    UnkGameManagerSub_0x608* collision = g_unk_7101d47310->field_0x608;
    UnkTree* tree = collision ? static_cast<UnkTree*>(collision->field_0x820) : nullptr;
    const CVector3D right{1.0f, 0.0f, 0.0f};
    const CVector3D direction = right * static_cast<f32>(facing);
    UnkSlopeQuery_l9933dc query(CVector3D{ahead.x, ahead.y, 0.0f});

    if (fn_7100d5c518(tree, 0x409, reinterpret_cast<const UnkBox*>(&down), &query, 2)) {
        if (IsRefused(self->movement, &query.hit))
            return;
        const CVector3D floor_normal = floor->normal;
        const CVector3D normal{query.hit.normal.x, query.hit.normal.y, query.hit.normal.z};
        f32 slope = AngleBetween(floor_normal, normal);
        if (!(slope > 0.1f))
            return;
        if (!(AngleBetween(normal, direction) < 1.6707964f))
            return;

        if (IsNear(slope, 0.78539819f, 0.1f)) {
            bool on_slope = fn_71010d1598(movement);
            bool sliding = fn_710117b348(animation, fn_7100c1a968());
            if (on_slope) {
                if (!sliding)
                    return;
                if (self->state == 1) {
                    UnkSendAction(animation, 0xa2829c68ac092d1c, kMainTrack, 1, g_action_blend_time_default,
                                  g_anim_time_ref_from_playing_seconds, base::global::timeline::AllLayers().bits);
                } else {
                    UnkSendAction(animation, 0xbb50d5bb5473c359, kMainTrack, 0,
                                  base::global::timeline::AllLayers().bits);
                    self->state = 2;
                }
            } else {
                if (sliding)
                    return;
                if (self->state == 1) {
                    ActionInsertRequest request(0x20ee4036297fa79b, ActionInsertRequest::DefaultTime(),
                                                g_anim_time_ref_from_playing_seconds, 1,
                                                base::global::timeline::AllLayers().bits);
                    UnkTrackQuery track = {fn_7100c57edc(), nullptr, -1.0f};
                    if (fn_710117b08c(animation, &track))
                        reinterpret_cast<UnkSlideInitTrack_l9933dc*>(track.result)->vf_0x18(&request);
                    CAnimationComponent_SendActionRequestRecordToTrack(
                        reinterpret_cast<UnkStruct_7101176ea8*>(animation),
                        reinterpret_cast<const UnkRequest_7101176ea8*>(&request), kMainTrack);
                } else {
                    UnkSendAction(animation, 0x9e44db7c24e1f6cd, kMainTrack, 0,
                                  base::global::timeline::AllLayers().bits);
                    self->state = 2;
                }
            }
        } else {
            bool on_slope = fn_71010d15b4(movement);
            bool sliding = fn_710117b348(animation, fn_7100c1a458());
            if (on_slope) {
                if (!sliding || !IsNear(base::math::Dot(normal, right), 0.0f, 0.1f))
                    return;
                if (self->state == 1) {
                    UnkSendAction(animation, 0xa2829c68ac092d1c, kMainTrack, 1, g_action_blend_time_default,
                                  g_anim_time_ref_from_playing_seconds, base::global::timeline::AllLayers().bits);
                } else {
                    UnkSendAction(animation, 0x63a7d4cbea48447d, kMainTrack, 0,
                                  base::global::timeline::AllLayers().bits);
                    self->state = 2;
                }
            } else {
                if (sliding)
                    return;
                if (self->state == 1) {
                    UnkSendAction(animation, 0x135b897efe508968, kMainTrack, 1, g_action_blend_time_default,
                                  g_anim_time_ref_from_playing_seconds, base::global::timeline::AllLayers().bits);
                } else {
                    UnkSendAction(animation, 0xb1411bd3eaea3152, kMainTrack, 0,
                                  base::global::timeline::AllLayers().bits);
                    self->state = 2;
                }
            }
        }
        return;
    }

    // No floor under her front: she falls off unless there is some beyond the edge of her box.
    const f32 top = box->max.y;
    const CVector2D edge{facing > 0 ? box->min.x : box->max.x, top};
    const CVector2D reach{facing > 0 ? 300.0f : -300.0f, 0.0f};
    UnkSlopeSegment_l9933dc beyond(edge, edge + reach);
    if (fn_7100d5c518(tree, 0x409, reinterpret_cast<const UnkBox*>(&beyond), &query, 2) &&
        !(query.hit.normal.y < 0.001f))
        return;
    if (fn_710117b348(animation, fn_7100d2fa08()))
        return;
    if (fn_710117b348(animation, fn_7100c1a968())) {
        UnkSendAction(animation, 0xf85faf4733567310, kMainTrack, 0, base::global::timeline::AllLayers().bits);
        self->state = 5;
    } else if (fn_710117b348(animation, fn_7100c1a458())) {
        UnkSendAction(animation, 0x2e63b85dc34d3423, kMainTrack, 0, base::global::timeline::AllLayers().bits);
        self->state = 5;
    }
}
