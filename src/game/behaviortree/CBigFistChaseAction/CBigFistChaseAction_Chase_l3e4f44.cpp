// build-flags: debug-info
// behaviortree::CBigFistChaseAction's unit (tools/tu_map.py 590): fn_71003e4f44 runs the chase. The target and
// the owner are both moved onto the current segment of the AI's path; the point the chase distance short of the
// target, towards the owner, is stored (+0x34) and handed to the owner's navigation as a point target, facing
// the way the target lies.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVectorOps.h"
#include "base/math/UnkSegment2D.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkActor.h"
#include "game_s2/UnkParams.h"
#include "reflected/CAIGotoPointNavigationState/SPointTarget.h"
#include "types.h"

using namespace base::math;
using base::math::CVector2D;
using base::math::CVector3D;
using base::reflection::CType;
using base::reflection::UnkReflValue;

struct UnkBigFistChase_ovb0114;
f32 CBigFistChaseAction_ComputeDesiredChaseDistance(UnkBigFistChase_ovb0114* self);

struct UnkUnit110Vec2 {
    f32 x;
    f32 y;
    UnkUnit110Vec2() {}
    UnkUnit110Vec2(f32 x_, f32 y_) : x(x_), y(y_) {}
    UnkUnit110Vec2(const UnkUnit110Vec2& o) : x(o.x), y(o.y) {}
};
struct UnkUnit110Segment;
UnkUnit110Vec2 fn_71001261e8(const UnkUnit110Segment* seg, const UnkUnit110Vec2* p);

extern void* g_unk_7101a25b60[];  // CAIGotoPointNavigationState::SPointTarget's vtable

struct UnkBigFistPathPoint_l3e4f44 {
    CVector2D pos;
    f32 field_0x8;
};

// The AI component as the chase reads its path.
struct UnkBigFistPath_l3e4f44 {
    u8 pad_0x0[0x4c];
    s32 current;  // 0x4c
    u8 pad_0x50[0x18];
    UnkBigFistPathPoint_l3e4f44* points;  // 0x68
    u32 count;  // 0x70
};

struct UnkBigFistChase_l3e4f44 {
    u8 pad_0x0[0x18];
    UnkActor* owner;  // 0x18
    u8 pad_0x20[0xc];
    f32 fReachedDistance;  // 0x2c
    u8 pad_0x30[0x4];
    CVector3D goal;  // 0x34
};

// The navigation's point target.
struct UnkPointTarget_l3e4f44 {
    void** vtable;
    CVector3D pos;
};

// The parameter block's options: a value and whether it was given.
template <class T>
struct UnkOption_l3e4f44 {
    T value;
    bool set;

    UnkOption_l3e4f44() : set(false) {}
    void Set(T v) {
        value = v;
        set = true;
    }
};

struct UnkOptionVec_l3e4f44 {
    f32 x;
    f32 y;
    f32 z;
};

struct UnkOptionCallback_l3e4f44 {
    void* context;
    void (*fn)();

    UnkOptionCallback_l3e4f44() : context(nullptr), fn(nullptr) {}
};

struct UnkOptionValue_l3e4f44 : UnkReflValue {
    UnkOptionValue_l3e4f44() {
        data = nullptr;
        type = nullptr;
        alloc_flags = 2;
        by_reference = 1;
    }

    // Stores the object: in place when the value already holds a compatible type, else by rebuilding it.
    void SetObject(const CType* new_type, const void* object) {
        const CType* current = type;
        if (current && by_reference == 0 &&
            (current == new_type ? new_type->m_copyAssign != nullptr : fn_710009d52c(new_type, current))) {
            fn_71000a1cc8(this, new_type, object);
        } else {
            fn_71000a1c60(this);
            fn_71000a18d4(this, new_type, object, false);
        }
    }
};

// A direction and whether it was given.
struct UnkFacingOption_l3e4f44 {
    UnkOptionVec_l3e4f44 value;
    bool set;
};

// What every kind of block has.
struct UnkParamsBase_l3e4f44 {
    void** vtable;
    UnkFacingOption_l3e4f44 facing;  // 0x8
    UnkOption_l3e4f44<f32> field_0x18;
    UnkOptionCallback_l3e4f44 on_end;  // 0x20
    bool has_on_end;                   // 0x30
    u32 kind;

    explicit UnkParamsBase_l3e4f44(void** vtable_) : facing{{0.0f, 0.0f, 0.0f}, false}, has_on_end(false) { vtable = vtable_; }
};

// A walk to a point: each option with the flag that says whether it was given.
struct UnkGotoParams_l3e4f44 : UnkParamsBase_l3e4f44 {
    f32 field_0x38;
    bool has_field_0x38;
    bool field_0x3d;
    bool has_field_0x3d;
    bool field_0x3f;
    bool has_field_0x3f;
    UnkOptionCallback_l3e4f44 field_0x48;
    bool has_field_0x48;  // 0x58
    u8 pad_0x59[0xf];
    bool has_field_0x60;  // 0x68
    bool field_0x69;
    bool has_field_0x69;
    UnkOption_l3e4f44<UnkOptionValue_l3e4f44> target;  // 0x70

    UnkGotoParams_l3e4f44()
        : UnkParamsBase_l3e4f44(g_unk_7101a25b38 + 2), has_field_0x38(false), has_field_0x3d(false),
          has_field_0x3f(false), has_field_0x48(false), has_field_0x60(false), has_field_0x69(false) {
        kind = 1;
    }
    ~UnkGotoParams_l3e4f44() {
        vtable = g_unk_7101a25b38 + 2;
        fn_71000a1c60(&target.value);
    }
};
static_assert(sizeof(UnkGotoParams_l3e4f44) == 0x90, "UnkGotoParams_l3e4f44 layout");

// The two facings: towards +x and towards -x.
__attribute__((visibility("hidden"))) extern const UnkOptionVec_l3e4f44 g_unk_7101649338;
__attribute__((visibility("hidden"))) extern const UnkOptionVec_l3e4f44 g_unk_7101649344;

static inline CVector3D Position(UnkActor* actor) {
    f32 x = actor->field_0x44;
    f32 y = actor->field_0x54;
    f32 z = actor->field_0x64;
    CVector3D pos;
    pos.x = x;
    pos.y = y;
    pos.z = z;
    return pos;
}

// A position on the map's plane.
struct UnkPlanePoint_l3e4f44 : CVector2D {
    explicit UnkPlanePoint_l3e4f44(const CVector3D& position) { fn_710007b430(this, &position); }
};

static inline UnkUnit110Vec2 Project(const UnkSegment2D& segment, const CVector2D& point) {
    return fn_71001261e8(reinterpret_cast<const UnkUnit110Segment*>(&segment),
                         reinterpret_cast<const UnkUnit110Vec2*>(&point));
}

// Moves the point onto the segment (in the plane, at height zero).
static inline void SnapToSegment(const UnkSegment2D& segment, CVector3D& point) {
    UnkUnit110Vec2 on = Project(segment, UnkPlanePoint_l3e4f44(point));
    point.x = on.x;
    point.y = on.y;
    point.z = 0.0f;
}

s32 fn_71003e4f44(UnkBigFistChase_l3e4f44* self) {
    if (!self->owner->field_0x240 || !self->owner->field_0x298)
        return 6;
    f32 distance = CBigFistChaseAction_ComputeDesiredChaseDistance(reinterpret_cast<UnkBigFistChase_ovb0114*>(self));
    auto* path = static_cast<UnkBigFistPath_l3e4f44*>(self->owner->field_0x240);
    if (path->current < 0)
        return 6;
    u32 index = path->current;

    // From the current point to the next one, the first after the last.
    UnkSegment2D segment(path->points[index].pos,
                         (path->count - 1 == index ? &path->points[0] : &path->points[index + 1])->pos);

    CVector3D target = Position(fn_7100d7c990(self->owner));
    SnapToSegment(segment, target);
    CVector3D own = Position(self->owner);
    SnapToSegment(segment, own);

    CVector3D delta = target - own;
    f32 length = base::math::Length(delta);
    f32 step = distance < length ? distance : length;
    CVector3D direction = delta * (1.0f / length);
    const f32 offset_x = direction.x * step;
    const f32 offset_y = direction.y * step;
    const f32 offset_z = direction.z * step;
    CVector3D goal;
    goal.x = target.x - offset_x;
    goal.y = target.y - offset_y;
    goal.z = target.z - offset_z;
    self->goal = goal;

    UnkGotoParams_l3e4f44 params;
    UnkPointTarget_l3e4f44 point = {g_unk_7101a25b60 + 2, goal};
    params.target.set = true;
    params.target.value.SetObject(CAIGotoPointNavigationState::SPointTarget::refl_GetClass(), &point);
    params.field_0x3f = false;
    params.has_field_0x3f = true;
    params.facing.value = delta.x > 0.0f ? g_unk_7101649338 : g_unk_7101649344;
    params.facing.set = true;
    params.field_0x38 = self->fReachedDistance;
    params.has_field_0x38 = true;
    params.field_0x18.Set(1.0f);
    fn_71006f4b0c(self->owner->field_0x298, &params, 1);
    return 2;
}
