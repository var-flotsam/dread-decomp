// Unit 958: chooses the mark an actor goes to around its target and gives its offset: the actor's own mark while
// it can still be reached, else (after checking every mark again) a free one, which the actor then takes.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/RefCounted.h"
#include "base/UnkNoArg.h"
#include "base/math/CVectorOps.h"
#include "base/math/Vector3.h"
#include "base/reflection/CClass.h"
#include "game/CCharClassPoisonFlyAIComponent.h"
#include "game/CCharacterMovement.h"
#include "game/UnkActor.h"
#include "game/UnkGameManager.h"
#include "game/UnkMatrix44_7100078c9c.h"
#include "game/UnkShape.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU365.h"
#include "game/UnkTU54.h"
#include "game/UnkTU958.h"
#include "game/logic/collision/UnkBvhTreeSweep.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;

struct UnkMark_b256 {
    u32 field_0x8, field_0xc, field_0x10;
    f32 x, y, z;
    WeakHandle* handle;  // 0x20
    u8 flag;                // 0x28

    UnkMark_b256(const f32* v, bool f) : field_0x8(0), field_0xc(0), field_0x10(0), x(v[0]), y(v[1]), z(v[2]), handle(nullptr), flag(f) {}
    UnkMark_b256(const UnkMark_b256& o)
        : field_0x8(o.field_0x8), field_0xc(o.field_0xc), field_0x10(o.field_0x10), x(o.x), y(o.y), z(o.z), handle(nullptr) {
        AssignRef(&handle, o.handle);
        __builtin_memcpy(&flag, &o.flag, 1);
    }
    virtual ~UnkMark_b256() {
        if (handle && --handle->ref_count == 0)
            handle->vf_0x10();
    }
};

struct UnkMarkArray_b256 {
    UnkMark_b256* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool field_0x14;
    u32 flags;
    base::IAllocator* allocator;
};

struct UnkNearSelf_l63ab04;
struct UnkNearEntity_l63ab04;
struct UnkMarkRegistry_ae24;
struct UnkMarkRegistry_l63bc1c;
struct UnkPathTester_l63b7ac;
struct UnkPath_l63b7ac;

struct UnkAreaOfInterest_b67a2 {
    void** vtable;

    bool vf_0x50(const CVector2D* point) {
        return reinterpret_cast<bool (*)(UnkAreaOfInterest_b67a2*, const CVector2D*)>(vtable[0x50 / 8])(this, point);
    }
};

UnkAreaOfInterest_b67a2* fn_7101102f3c(void* ai);

bool fn_710063ab04(UnkNearSelf_l63ab04* self, base::math::Vector3 pos, UnkNearEntity_l63ab04* ignore);
bool fn_710063ae24(UnkMarkRegistry_ae24* self, UnkMark_b256* mark);
bool fn_710063b7ac(UnkPathTester_l63b7ac* self, const CVector3D* goal, UnkActor* from, UnkPath_l63b7ac* path);
UnkMark_b256* fn_710063bc1c(UnkMarkRegistry_l63bc1c* self, UnkActor* actor, bool same_side);
void fn_710063bf8c(UnkNoArg, UnkWeakTarget* target, UnkMark_b256* mark);

struct UnkHitComponent_l63b7ac : base::reflection::ReflectedObject {
    u8 pad_0x8[0x28];
    UnkActor* owner;  // 0x30
};

struct UnkHitNode_l63b7ac {
    u8 pad_0x0[0x10];
    UnkHitComponent_l63b7ac* component;  // 0x10
};

struct UnkHitObject_l63b7ac : base::RefCounted {
    UnkHitNode_l63b7ac* node;  // 0x10
};

template <class T>
struct UnkHitRef_l63b7ac {
    T* ptr;

    UnkHitRef_l63b7ac() : ptr(nullptr) {}
    ~UnkHitRef_l63b7ac() {
        if (T* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
};

struct UnkHitVec_l63b7ac {
    f32 x, y, z;
    UnkHitVec_l63b7ac(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
};

struct UnkCollisionHit_l63b7ac {
    UnkHitRef_l63b7ac<UnkHitObject_l63b7ac> object;
    UnkHitRef_l63b7ac<base::RefCounted> field_0x8;
    s32 id;
    UnkHitVec_l63b7ac point;
    UnkHitVec_l63b7ac field_0x20;
    UnkHitVec_l63b7ac normal;
    u32 field_0x38;
    u32 flags;
    u32 field_0x40;

    UnkCollisionHit_l63b7ac()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), field_0x38(0),
          flags(0), field_0x40(0) {}
};

struct UnkOverlapQuery_l63b7ac {
    void** vtable;
    UnkCollisionHit_l63b7ac hit;
    bool field_0x50;
    u32 field_0x54;
    CVector3D origin;
    u64 field_0x68;

    explicit UnkOverlapQuery_l63b7ac(const Vector3& at) {
        vtable = g_unk_7101a20fa8 + 2;
        field_0x50 = false;
        origin.x = at.x;
        origin.y = at.y;
        origin.z = at.z;
        field_0x68 = 0;
    }
    ~UnkOverlapQuery_l63b7ac() { vtable = g_unk_7101a20ed8 + 2; }
};
static_assert(sizeof(UnkOverlapQuery_l63b7ac) == 0x70, "layout");

struct UnkMover_l63b1b0 {
    u8 pad_0x0[0x3cc];
    u32 mask;  // 0x3cc
};

struct UnkMoverOwner_l63b1b0 {
    u8 pad_0x0[0x218];
    UnkMover_l63b1b0* movement;  // 0x218
};

struct UnkMoverComponent_l63b1b0 {
    u8 pad_0x0[0x10];
    UnkMoverOwner_l63b1b0* owner;  // 0x10
};

struct UnkMarkChooser_l63b1b0 {
    u8 pad_0x0[8];
    UnkMarkArray_b256 marks;  // 0x8
    u8 pad_0x30[0x70];
    UnkMoverComponent_l63b1b0* component;  // 0xa0

    // The mark the actor holds, or null.
    UnkMark_b256* FindMarkOf(const UnkActor* actor) const {
for (UnkMark_b256* m = marks.data; m != marks.data + marks.count; ++m) { if (TargetOf(m) == actor) return m; } return nullptr;
    }
    // Whether no actor holds a mark.
    bool AreAllFree() const {
        for (UnkMark_b256 *mark = marks.data, *end = mark + marks.count; mark != end; ++mark) {
            if (TargetOf(mark))
                return false;
        }
        return true;
    }
    static const UnkActor* TargetOf(const UnkMark_b256* mark) {
        return mark->handle ? reinterpret_cast<const UnkActor*>(mark->handle->target) : nullptr;
    }
};

struct UnkOffsetVec_b65a4;

struct UnkOffsetView_l63b1b0 {
    f32 x, y, z;
};

struct UnkPoisonFlyTunable_l63b1b0 : UnkTunable {
    u8 pad_0x8[0x48];
    f32 field_0x50;  // how far above the target the way is tested
};

// The segment fn_7100d5c518 tests: its two ends and the vector between them.
struct UnkHitSegment_l63b1b0 {
    CVector2D start;
    CVector2D end;
    CVector2D delta;

    UnkHitSegment_l63b1b0(const CVector2D& s, const CVector2D& e) {
        start = s;
        end = e;
        delta.x = e.x - s.x;
        delta.y = e.y - s.y;
    }
};

static inline Vector3 Translation(const UnkActor* actor) {
    return Vector3(actor->field_0x44, actor->field_0x54, actor->field_0x64);
}

static inline CVector3D PositionOf(const UnkActor* actor) {
    f32 x = actor->field_0x44;
    f32 y = actor->field_0x54;
    f32 z = actor->field_0x64;
    return CVector3D{x, y, z};
}

inline CVector3D PositionOf(const UnkMark_b256* mark) {
    return CVector3D{mark->x, mark->y, mark->z};
}

inline CVector3D ToCVector3D(const Vector3& v) {
    return CVector3D{v.x, v.y, v.z};
}

// Whether an actor finds a way to `goal`, which is copied for the call.
static inline bool HasPath(UnkMarkChooser_l63b1b0* self, Vector3 goal, UnkActor* actor, void* path) {
    return fn_710063b7ac(reinterpret_cast<UnkPathTester_l63b7ac*>(self), reinterpret_cast<const CVector3D*>(&goal), actor,
                         static_cast<UnkPath_l63b7ac*>(path));
}

inline Vector3 ToVector3(const CVector3D& v) {
    return Vector3(v.x, v.y, v.z);
}

// Whether the area holds a position, seen in its plane.
inline bool Contains(UnkAreaOfInterest_b67a2* area, const CVector3D& position) {
    CVector2D point;
    fn_710007b430(&point, &position);
    return area->vf_0x50(&point);
}

// A point projected on the plane.
struct UnkFlatPoint_l63b1b0 : CVector2D {
    explicit UnkFlatPoint_l63b1b0(const CVector3D& v) { fn_710007b430(this, &v); }
};

static inline void SetOffset(UnkOffsetVec_b65a4* out, const UnkMark_b256* mark) {
    UnkOffsetView_l63b1b0* offset = reinterpret_cast<UnkOffsetView_l63b1b0*>(out);
    offset->x = mark->x;
    offset->y = mark->y;
    offset->z = mark->z;
}

static inline UnkTree* CollisionTree() {
    UnkGameManagerSub_0x608* sub = g_unk_7101d47310->field_0x608;
    return sub ? static_cast<UnkTree*>(sub->field_0x820) : nullptr;
}

bool fn_710063b1b0(u8* registry, void* owner, u32 flags, UnkOffsetVec_b65a4* pos, UnkOffsetScratch_b65a4* scratch) {
    UnkMarkChooser_l63b1b0* self = reinterpret_cast<UnkMarkChooser_l63b1b0*>(registry);
    UnkActor* actor = static_cast<UnkActor*>(owner);

    if (UnkMark_b256* mark = self->FindMarkOf(actor)) {
        const Vector3 target = Translation(fn_7100d7c990(actor));
        const f32 height = static_cast<const UnkPoisonFlyTunable_l63b1b0&>(g_tunable_char_class_poison_fly_ai_component).field_0x50;
        const CVector3D way = PositionOf(mark) + ToCVector3D(target) - PositionOf(actor);
        const f32 distance = Length(way);
        const CVector3D direction = Normalized(way);

        UnkMover_l63b1b0* mover = self->component->owner->movement;
        UnkOverlapQuery_l63b7ac query(Translation(actor));
        Vector3 goal = target;
        goal.y += height;
        UnkShape* shape = fn_7100976588(reinterpret_cast<UnkFlagged*>(mover));
        UnkTree* tree = CollisionTree();
        const UnkMatrix44_7100078c9c transform = BuildTranslationMatrixFromVec3(Translation(actor));
        bool hit;
        {
            const CVector2D sweep = UnkFlatPoint_l63b1b0(direction) * distance;
            hit = SweepShapeAgainstCollisionTree(tree, 0x20, reinterpret_cast<UnkShape*>(shape->field_0x158),
                                                 reinterpret_cast<const UnkMtx44*>(&transform),
                                                 reinterpret_cast<const Vec2*>(&sweep), &query, false);
        }
        bool blocked;
        {
            const UnkHitSegment_l63b1b0 segment(CVector2D{target.x, target.y}, CVector2D{goal.x, goal.y});
            blocked = fn_7100d5c518(tree, mover->mask, reinterpret_cast<const UnkBox*>(&segment), nullptr, 2);
        }
        // Nothing in the way, or no room above the target: straight to the mark.
        if (blocked || !hit)
            goal = ToVector3(PositionOf(mark) + ToCVector3D(target));

        const UnkActor* player = reinterpret_cast<const UnkActor*>(fn_7100dec788(g_unk_7101d47310));
        const bool near = fn_710063ab04(reinterpret_cast<UnkNearSelf_l63ab04*>(self),
                                    ToVector3(PositionOf(player) + PositionOf(mark)),
                                    reinterpret_cast<UnkNearEntity_l63ab04*>(actor));
        UnkAreaOfInterest_b67a2* area = actor->field_0x240 ? fn_7101102f3c(actor->field_0x240) : nullptr;
        bool valid = !near;
        if (area && valid)
            valid = Contains(area, PositionOf(fn_7100d7c990(actor)) + PositionOf(mark));
        if (valid && fn_710063ae24(reinterpret_cast<UnkMarkRegistry_ae24*>(self), mark) &&
            (!(flags & 1) || HasPath(self, goal, actor, scratch))) {
            SetOffset(pos, mark);
            return true;
        }
        ResetRef(&mark->handle);
    }

    for (UnkMark_b256* mark = self->marks.data; mark != self->marks.data + self->marks.count; ++mark)
        fn_710063ae24(reinterpret_cast<UnkMarkRegistry_ae24*>(self), mark);

    const bool same_side = self->AreAllFree();
    UnkMark_b256* mark = fn_710063bc1c(reinterpret_cast<UnkMarkRegistry_l63bc1c*>(self), actor, same_side);
    if (!mark && same_side)
        mark = fn_710063bc1c(reinterpret_cast<UnkMarkRegistry_l63bc1c*>(self), actor, false);
    if (!mark)
        return false;
    fn_710063bf8c(UnkNoArg(), reinterpret_cast<UnkWeakTarget*>(actor), mark);
    SetOffset(pos, mark);
    return true;
}
