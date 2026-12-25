// CBeamBoxComponent unit: a hit on the beam box. The first two hits of the breaking kind only play the
// hit effect; the third measures how far the box slides (along its path, then stopped by collision),
// plays the break effects, turns its collision off and stores the end point in the blackboard.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/FixedVector.h"
#include "base/RefCounted.h"
#include "base/global/CStrId.h"
#include "base/global/timeline/TLayers.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflTypeGlobals.h"
#include "game/CAbilityShinespark.h"
#include "game/CBeamBoxComponent.h"
#include "game/CBlackboard.h"
#include "game/CCollisionComponent.h"
#include "game/CNavMeshItemComponent.h"
#include "game/UnkBox2D.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkGameManager.h"
#include "game/UnkMatrix44_7100078c9c.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU372.h"
#include "game/UnkTU54.h"
#include "game/UnkTUInit.h"
#include "game/UnkTUProperty.h"
#include "game/UnkTimelineCalls.h"
#include "game/UnkTimelineComponent.h"
#include "game/UnkTypedValue.h"
#include "game/UnkXformNode.h"
#include "game/behaviortree/CGoToWallFronPathAction.h"
#include "game/logic/collision/CAABoxShape2D.h"
#include "game/logic/collision/UnkBvhTreeSweep.h"
#include "types.h"

using base::global::CStrId;
using base::global::StringPoolEntry;
using base::math::CVector2D;
using base::math::CVector3D;

// The unit's data (its statics, merged into one block).
struct UnkBeamBoxTU_l8ac5f0 {
    UnkTUHeader header;
    u64 field_0x18;
    CStrId light;       // 0x20
    CStrId collision;   // 0x28
    UnkReflType type;   // 0x30, the component's class
};

// Timeline effects: the hit (one per kind of beam), the start of the slide and the break.
extern u64 g_unk_710164afa8;
extern u64 g_unk_710164afb0;
extern u64 g_unk_710164afb8;
extern const u64 g_unk_710164afc0;
extern const u64 g_unk_710164afc8;
extern const u64 g_unk_710164afd0;
extern const u64 g_unk_710164af88;
extern const u64 g_unk_710164af90;
extern const u64 g_unk_710164af98;

static inline void PlayEffect(UnkTimelineComponent* timeline, const u64* id) {
    alignas(8) u32 mask = base::global::timeline::AllLayers().bits;
    fn_7100a2cb7c(timeline, id, &mask, false, -1.0f);
}

// A point on the box's path.
struct UnkPathPoint_l8a77c4 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual const f32* vf_0x18();  // the position
    virtual void vf_0x20();
    virtual s32 vf_0x28();  // how many points it has
    virtual UnkPathPoint_l8a77c4* vf_0x30(s32 index);
};

struct UnkPathHolder_l8a77c4 {
    u8 pad_0x0[0x30];
    UnkPathPoint_l8a77c4 path;
};

struct UnkBeamCollider_l8a77c4 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual s32 vf_0x18();  // the shape kind; 4 is a 2D box
    base::math::Matrix44 transform;  // 0x8
    u8 pad_0x48[0xa8 - 0x48];
    UnkBox2D box;  // 0xa8
};

struct UnkBeamCollisionObject_l8a77c4 {
    u8 pad_0x0[0x158];
    UnkBeamCollider_l8a77c4* collider;
};

// A collision shape built from a 2D box (fn_7100d5e1f8) and destroyed by fn_7100d5e2c8.
struct UnkBeamShape_l8a77c4 {
    void** vtable;
    base::math::Matrix44 transform;  // 0x8
    u8 pad_0x48[0xc0 - 0x48];

    explicit UnkBeamShape_l8a77c4(const UnkBox2D* box) {
        fn_7100d5e1f8(reinterpret_cast<UnkCollisionShape*>(this), box);
    }
    ~UnkBeamShape_l8a77c4() { fn_7100d5e2c8(reinterpret_cast<UnkCollisionShape*>(this)); }
    void SetTransform(const base::math::Matrix44& m) {
        base::math::CopyMatrix(&transform, m);
        reinterpret_cast<void (*)(UnkBeamShape_l8a77c4*)>(vtable[0x80 / 8])(this);
    }
};

// A reference to a counted object, released when the count drops to zero.
struct UnkHitRef_l8a77c4 {
    base::RefCounted* ptr;

    UnkHitRef_l8a77c4() : ptr(nullptr) {}
    ~UnkHitRef_l8a77c4() {
        if (base::RefCounted* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
};

struct UnkHitVec_l8a77c4 {
    f32 x, y, z;
    UnkHitVec_l8a77c4(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
};

struct UnkBeamHit_l8a77c4 {
    UnkHitRef_l8a77c4 object;
    UnkHitRef_l8a77c4 field_0x8;
    s32 id;
    UnkHitVec_l8a77c4 point;  // 0x14
    UnkHitVec_l8a77c4 field_0x20;
    UnkHitVec_l8a77c4 normal;
    u32 field_0x38;
    u32 field_0x3c;
    u32 field_0x40;

    UnkBeamHit_l8a77c4()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), field_0x38(0),
          field_0x3c(0), field_0x40(0) {}
};
static_assert(sizeof(UnkBeamHit_l8a77c4) == 0x48, "");

// The hits of a collision query: up to eight.
struct UnkBeamHitList_l8a77c4 {
    void** vtable;
    base::FixedVector<UnkBeamHit_l8a77c4, 8> hits;

    UnkBeamHitList_l8a77c4() { vtable = g_unk_7101a23478 + 2; }
    ~UnkBeamHitList_l8a77c4() { vtable = g_unk_7101a23478 + 2; }
};

struct UnkBeamSource_l8a77c4 {
    u8 pad_0x0[0x30];
    u64 kind;
};

struct UnkBeamShot_l8a77c4 {
    u8 pad_0x0[0x20];
    UnkBeamSource_l8a77c4* source;
};

struct UnkBeamHitMessage_l8a77c4 {
    u8 pad_0x0[0x60];
    UnkBeamShot_l8a77c4* shot;
    u8 pad_0x68[0x78 - 0x68];
    f32 direction;
    u8 pad_0x7c[0x94 - 0x7c];
    u8 field_0x94;
    u8 pad_0x95[0xb4 - 0x95];
    u32 flags;
};

struct UnkBeamOwner_l8a77c4 {
    u8 pad_0x0[0x38];
    Transform xform;
    u8 pad_0x94[0x2a0 - 0x94];
    UnkCollisionContainer* collision;
    u8 pad_0x2a8[0x2e8 - 0x2a8];
    UnkTimelineComponent* timeline;

    CVector3D Position() const { return CVector3D{xform.m[0][3], xform.m[1][3], xform.m[2][3]}; }
};

struct UnkBeamValue_l8a77c4 {
    UnkPropertyName name;
    u8 pad_0x8[8];
};

struct UnkBeamBoxComponent_l8a77c4 {
    u8 pad_0x0[0x30];
    UnkBeamOwner_l8a77c4* owner;
    u8 pad_0x38[0x240 - 0x38];
    u32 mask;
    u8 pad_0x244[0x3c0 - 0x244];
    UnkBeamValue_l8a77c4* values;
    StringPoolEntry** keys;
    u32 count;
    u8 pad_0x3d4[0x428 - 0x3d4];
    u32 field_0x428;
    u8 pad_0x42c[0x434 - 0x42c];
    s32 hits;
    bool field_0x438;
    bool active;  // 0x439
    bool broken;  // 0x43a
    CVector3D slide;  // 0x43c
    CVector3D start;  // 0x448
    CVector3D end;    // 0x454
};
static_assert(__builtin_offsetof(UnkBeamBoxComponent_l8a77c4, end) == 0x454, "");

// The index of `key`, or the count when it is not there.
static inline u64 IndexOf(StringPoolEntry* const* keys, u32 count, const StringPoolEntry* key) {
    for (u64 i = 0; i < count; i++) {
        if (keys[i] == key)
            return i;
    }
    return count;
}

// Stores a 2D point under `name` in a section of the blackboard.
static inline void StorePoint(CBlackboard* blackboard, const CStrId& section, UnkPropertyName* name,
                              CVector2D* point) {
    if (CBlackboard::CSection* s = fn_71010472e0(blackboard, section)) {
        if (!blackboard->field_0xe8) {
            UnkTypedValue v;
            v.type = base::reflection::ValueType<CVector2D>();
            v.value = point;
            fn_7100332c80(s, name, &v);
        }
    }
}

static inline f32 Sign(f32 v) {
    return (f32)((v > 0.0f) - (v < 0.0f));
}

// Plays the effect for the kind of beam that hit.
static inline void PlayHitEffect(UnkTimelineComponent* timeline, const UnkBeamHitMessage_l8a77c4& msg, const u64* a,
                                 const u64* b, const u64* c) {
    UnkBeamShot_l8a77c4* shot = msg.shot;
    if (shot->source->kind == 0x480772a0506c844aull)
        PlayEffect(timeline, a);
    if (shot->source->kind == 0xfb293e1e53cbdb25ull)
        PlayEffect(timeline, b);
    if (shot->source->kind == 0xbc8344f7f82c2411ull)
        PlayEffect(timeline, c);
}

// Whether a shot that may hit the box struck the collider named `part`.
static inline bool HitsPart(const StringPoolEntry* collider, const StringPoolEntry* part, bool may_hit) {
    return collider == part && may_hit;
}

bool fn_71008a77c4(UnkBeamBoxComponent_l8a77c4* self, const UnkBeamHitMessage_l8a77c4& msg) {
    if (self->field_0x438 || self->broken || !self->active)
        return false;
    if (!(msg.flags & self->mask))
        return false;
    UnkCollisionContainer* collision = self->owner->collision;
    if (!collision)
        return false;
    if (!HitsPart(fn_7100864018(collision, msg.shot)->data, g_unk_717272eb48.light.data, msg.field_0x94 & 0x20))
        return false;
    if (Sign(self->owner->xform.GetMatrix().m[0]) != Sign(msg.direction))
        return false;

    if (!(msg.flags & 0x400)) {
        UnkTimelineComponent* timeline = self->owner->timeline;
        if (!timeline)
            return false;
        PlayHitEffect(timeline, msg, &g_unk_710164afc0, &g_unk_710164afc8, &g_unk_710164afd0);
        return false;
    }
    if (++self->hits <= 2) {
        UnkTimelineComponent* timeline = self->owner->timeline;
        if (!timeline)
            return false;
        PlayHitEffect(timeline, msg, &g_unk_710164afa8, &g_unk_710164afb0, &g_unk_710164afb8);
        return false;
    }

    CVector3D& start = self->start;
    start = self->owner->Position();
    if (UnkPathHolder_l8a77c4* holder =
            reinterpret_cast<UnkPathHolder_l8a77c4*>(fn_7100382150(reinterpret_cast<UnkActor*>(self->owner)))) {
        UnkPathPoint_l8a77c4* path = &holder->path;
        if (path->vf_0x28()) {
            UnkPathPoint_l8a77c4* first = path->vf_0x30(0);
            f32 x = start.x;
            f32 distance = fabsf(x - *first->vf_0x30(1)->vf_0x18());
            self->end = self->slide * distance + start;
        }
    }

    UnkGameManagerSub_0x608* tracker = g_unk_7101d47310->field_0x608;
    if (tracker && tracker->field_0x820 && self->owner->collision) {
        UnkTree* tree = static_cast<UnkTree*>(tracker->field_0x820);
        if (UnkCollisionObject* object = fn_7100864194(self->owner->collision, &g_unk_717272eb48.collision)) {
            CVector2D delta;
            {
                const CVector3D offset = self->end - start;
                fn_710007b430(&delta, &offset);
            }
            UnkBeamCollider_l8a77c4* collider =
                reinterpret_cast<UnkBeamCollisionObject_l8a77c4*>(object)->collider;
            UnkBeamCollider_l8a77c4* shape = collider->vf_0x18() == 4 ? collider : nullptr;
            const f32 cx = (shape->box.x0 + shape->box.x1) * 0.5f;
            const f32 cy = (shape->box.y0 + shape->box.y1) * 0.5f;
            const UnkBox2D shrunk{cx + (shape->box.x0 - cx) * 0.99f, cy + (shape->box.y0 - cy) * 0.99f,
                                  cx + (shape->box.x1 - cx) * 0.99f, cy + (shape->box.y1 - cy) * 0.99f};
            UnkBeamShape_l8a77c4 swept(&shrunk);
            swept.SetTransform(shape->transform);
            UnkBeamHitList_l8a77c4 found;
            const UnkMatrix44_7100078c9c xf =
                BuildTranslationMatrixFromVec3(reinterpret_cast<const base::math::Vector3&>(start));
            if (SweepShapeAgainstCollisionTree(tree, 1, reinterpret_cast<UnkShape*>(&swept),
                                               reinterpret_cast<const UnkMtx44*>(&xf),
                                               reinterpret_cast<const Vec2*>(&delta), &found, false)) {
                const f32 half_width = fabsf((shape->box.x0 + shape->box.x1) * 0.5f - shape->box.x0);
                self->end.x = found.hits.At(0).point.x - half_width * self->slide.x;
            }
        }
    }

    UnkTimelineComponent* timeline = self->owner->timeline;
    if (!timeline) {
        self->active = false;
        self->field_0x428 = 0;
        self->hits = 0;
        return false;
    }
    fn_7100a2b7b8(timeline, &g_unk_710164afa8);
    fn_7100a2b7b8(timeline, &g_unk_710164afb0);
    fn_7100a2b7b8(timeline, &g_unk_710164afb8);
    PlayEffect(timeline, &g_unk_710164af88);
    PlayEffect(timeline, &g_unk_710164af90);
    PlayEffect(timeline, &g_unk_710164af98);
    {
        u32 flags = 0x200000;
        fn_71008635a4(collision, &g_unk_717272eb48.light, &flags);
    }
    {
        u32 flags = 0x200000;
        fn_71008635a4(collision, &g_unk_717272eb48.collision, &flags);
    }
    self->active = false;
    self->broken = true;
    self->field_0x428 = 0;
    self->hits = 0;

    UnkGameManager* gm = g_unk_7101d47310;
    CBlackboard* blackboard = &gm->field_0x968;
    {
        CStrId section = fn_7100de9c30(gm);
        const u64 index = IndexOf(self->keys, self->count, g_unk_717272e168.name.data);
        UnkPropertyName* name = &self->values[index].name;
        CVector2D end;
        fn_710007b430(&end, &self->end);
        StorePoint(blackboard, section, name, &end);
    }

    if (void* switcher = fn_71002b3b84(reinterpret_cast<UnkWeakTarget*>(self->owner))) {
        fn_71009c0f1c(switcher, 0xb15b31b835c17820ull);
        fn_71009c0974(switcher, true);
    }
    return false;
}
