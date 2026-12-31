// CObsydomithonAttack unit (tools/tu_map.py unit 945): whether the attack may start. Past the base check it needs
// a target it can hit; then, with a collision tree, each of the AI's candidate offsets is tried: a box placed by
// the pose for its angle must hit the tree, and the first one that does is kept.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAnimationComponent.h"
#include "game/CAttack.h"
#include "game/CChozoRobotSoldierCannonShotAttack.h"
#include "game/CLifeComponent.h"
#include "game/CObsydomithonAttack.h"
#include "game/UnkActor.h"
#include "game/UnkAimSampleArray.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU54.h"
#include "game/logic/collision/COBoxShape2D.h"
#include "types.h"

#include <new>

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Matrix44;
using base::reflection::ReflectedObject;

struct UnkObsydomithonAI_b69a4;
struct UnkVec2_b69a4;
bool CObsydomithonAIComponent_GetAngleToTargetWithStoredOffset(UnkObsydomithonAI_b69a4* self, f32* angle);
bool CObsydomithonAIComponent_GetAngleToTargetWithOffset(UnkObsydomithonAI_b69a4* self, const UnkVec2_b69a4* offset, f32* angle);

// The pose for a whole degree.
struct UnkPose_l628c0c {
    f32 angle;
    Matrix44 matrix;

    UnkPose_l628c0c() : angle(0.0f), matrix() {
        matrix.m[15] = 1.0f;
        matrix.m[10] = 1.0f;
        matrix.m[5] = 1.0f;
        matrix.m[0] = 1.0f;
    }
};

// The poses, an array that grows through fn_7100467cc4.
struct UnkPoseArray_l628c0c {
    UnkPose_l628c0c* data;  // 0x0
    u32 count;              // 0x8
    u32 capacity;           // 0xc
    u32 growStep;           // 0x10
    bool autoGrow;          // 0x14

    void Reserve(u32 n) { fn_7100467cc4(reinterpret_cast<UnkAimSamples_b8fb48*>(this), n); }

    void Resize(u32 newCount) {
        Reserve(newCount);
        for (u32 i = count; i < newCount; ++i)
            new (&data[i]) UnkPose_l628c0c();
        count = newCount;
    }

    UnkPose_l628c0c& At(u32 index) {
        if (autoGrow && index >= count) {
            u32 newCapacity = capacity;
            if (index >= newCapacity && growStep != 0)
                newCapacity = (index / growStep + 1) * growStep;
            Reserve(newCapacity);
            Resize(index + 1);
        }
        return data[index];
    }
};

__attribute__((visibility("hidden"))) extern UnkPoseArray_l628c0c g_unk_71726f8e38;
__attribute__((visibility("hidden"))) extern UnkPoseArray_l628c0c g_unk_71726f8e60;

struct UnkOffset_l628c0c {
    f32 x, y;

    UnkOffset_l628c0c(const UnkOffset_l628c0c& o) : x(o.x), y(o.y) {}
    UnkOffset_l628c0c& operator=(const UnkOffset_l628c0c& o) {
        x = o.x;
        y = o.y;
        return *this;
    }
};

// A vector of up to five offsets, built in place from +4.
struct UnkOffsetList_l628c0c {
    u32 count;
    u8 storage[5 * sizeof(UnkOffset_l628c0c)];

    UnkOffset_l628c0c* items() { return reinterpret_cast<UnkOffset_l628c0c*>(storage); }
    const UnkOffset_l628c0c* items() const { return reinterpret_cast<const UnkOffset_l628c0c*>(storage); }

    UnkOffsetList_l628c0c(const UnkOffsetList_l628c0c& other) {
        for (u64 i = 0; i < other.count; ++i)
            new (&items()[i]) UnkOffset_l628c0c(other.items()[i]);
        count = other.count;
    }
    UnkOffset_l628c0c* begin() { return &items()[0]; }
    UnkOffset_l628c0c* end() { return &items()[count]; }
};

// The box the attack sweeps: its size, the offsets to try and the one that hit.
struct UnkSweepBox_l628c0c {
    f32 width;
    f32 height;
    UnkOffsetList_l628c0c offsets;  // 0x8
    UnkOffset_l628c0c offset;       // 0x34
};

struct UnkObsydomithonAI_l628c0c : ReflectedObject {
    u8 pad_0x8[0x14768 - 0x8];
    UnkSweepBox_l628c0c sweep;  // 0x14768
};
static_assert(__builtin_offsetof(UnkObsydomithonAI_l628c0c, sweep) == 0x14768, "layout");

f32 fn_710062c8c8(UnkObsydomithonAI_l628c0c* ai);

struct UnkObsydomithonAttack_l628c0c {
    void* vtable;
    UnkActor* owner;  // 0x8
    u8 pad_0x10[0x50 - 0x10];
    u32 stage;  // 0x50
};

struct UnkObsydomithonAttack_l629600;
bool fn_7100629600(UnkObsydomithonAttack_l629600* self, f32 angle);

struct UnkTargetLife_l628c0c {
    u8 pad_0x0[0x68];
    f32 min_distance;  // 0x68
};

struct UnkTargetView_l628c0c {
    u8 pad_0x0[0x1c8];
    UnkTargetLife_l628c0c* life;  // 0x1c8
};

// The collision query's oriented box, built from a description and placed by a matrix.
struct UnkHitBox_l628c0c;
void fn_7100d683c0(UnkHitBox_l628c0c* self, const Matrix44* pose, const UnkRotatedShapeDesc_a48fe0* desc);

struct UnkHitBox_l628c0c {
    u8 body[0xd8];

    UnkHitBox_l628c0c(const Matrix44* pose, const UnkRotatedShapeDesc_a48fe0* desc) { fn_7100d683c0(this, pose, desc); }
    ~UnkHitBox_l628c0c() { fn_7100d6845c(reinterpret_cast<UnkRotatedShape_a48fe0*>(this)); }
};

inline CVector3D Position_l628c0c(const UnkActor* actor) {
    CVector3D p;
    p.x = actor->field_0x44;
    p.y = actor->field_0x54;
    p.z = actor->field_0x64;
    return p;
}

// Turns m by the rotation angles.
inline void Rotate(Matrix44* m, const base::math::Vector3& angles) {
    base::math::CopyMatrix(m, fn_71000127c8(fn_7100078e54(angles.x, angles.y, angles.z), *m));
}

inline UnkObsydomithonAI_l628c0c* AsObsydomithonAI_l628c0c(void* object) {
    auto* ai = static_cast<ReflectedObject*>(object);
    if (ai && !fn_710009d50c(ai->refl_GetDynamicClass(), fn_710062c51c()))
        ai = nullptr;
    return static_cast<UnkObsydomithonAI_l628c0c*>(ai);
}

// The angle to the target from the AI's stored offset; false when there is none.
inline bool GetAngle_l628c0c(UnkObsydomithonAI_l628c0c* ai, f32* angle) {
    *angle = -1.0f;
    return CObsydomithonAIComponent_GetAngleToTargetWithStoredOffset(reinterpret_cast<UnkObsydomithonAI_b69a4*>(ai),
                                                                     angle);
}

static inline bool IsNear_l628c0c(UnkObsydomithonAttack_l628c0c* self, UnkActor* target) {
    UnkTargetLife_l628c0c* life = reinterpret_cast<UnkTargetView_l628c0c*>(target)->life;
    return life && fn_7101161088(life) && life->min_distance > fn_7100629368(reinterpret_cast<UnkObsydomithonAttack_b39*>(self));
}

static inline bool CanHit_l628c0c(UnkObsydomithonAttack_l628c0c* self, UnkObsydomithonAI_l628c0c* ai, UnkActor* target, bool valid) {
    f32 angle;
    if (!valid)
        return false;
    if (self->stage != 0)
        return true;
    if (IsNear_l628c0c(self, target))
        return false;
    if (ai)
        return GetAngle_l628c0c(ai, &angle) && fn_7100629600(reinterpret_cast<UnkObsydomithonAttack_l629600*>(self), angle);
    return true;
}

// The pose for the angle, turned half a turn and moved to the owner.
static inline void GetPose_l628c0c(UnkObsydomithonAttack_l628c0c* self, UnkAnimFlagsHolder_b47a3* animation, u32 index, Matrix44& pose) {
    if (fn_7101178524(animation, 2))
        base::math::CopyMatrix(&pose, g_unk_71726f8e38.At(index).matrix);
    else
        base::math::CopyMatrix(&pose, g_unk_71726f8e60.At(index).matrix);
    Rotate(&pose, base::math::Vector3(0.0f, 3.14159274f, 0.0f));
    const CVector3D position = Position_l628c0c(self->owner);
    pose.m[3] = position.x + pose.m[3];
    pose.m[7] = position.y + pose.m[7];
    pose.m[11] = position.z + pose.m[11];
}

// An upright box of the sweep's size.
inline UnkRotatedShapeDesc_a48fe0 BoxAround_l628c0c(const CVector3D& center, const UnkSweepBox_l628c0c& sweep) {
    CVector2D center2D;
    fn_710007b430(&center2D, &center);
    const f32 width = sweep.width;
    const f32 height = sweep.height;
    UnkRotatedShapeDesc_a48fe0 desc;
    desc.center.x = center2D.x;
    desc.center.y = center2D.y;
    desc.axis_x.x = 1.0f;
    desc.axis_x.y = 0.0f;
    desc.axis_y.x = -desc.axis_x.y;
    desc.axis_y.y = desc.axis_x.x;
    desc.size.x = width;
    desc.size.y = height;
    desc.angle = 0.0f;
    desc.field_0x24 = 0;
    return desc;
}

// CLEANUP(steering): double negation, else arm: `valid` keeps the second test of `target` that the original has
bool fn_7100628c0c(UnkObsydomithonAttack_l628c0c* self, void* arg, u32 mode) {
    bool ok = fn_7100360b84(reinterpret_cast<CAttack*>(self), arg, mode);
    UnkObsydomithonAI_l628c0c* ai = AsObsydomithonAI_l628c0c(self->owner->field_0x240);
    UnkActor* target = fn_7100d7c990(self->owner);
    const bool valid = !(!ok || !target);
    if (target)
        ok = CanHit_l628c0c(self, ai, target, valid);
    else
        ok = valid;
    UnkGameManagerSub_0x608* world = g_unk_7101d47310->field_0x608;
    if (!world)
        return ok;
    UnkTree* tree = static_cast<UnkTree*>(world->field_0x820);
    const bool ready = target && ok && ai;
    if (!ready || !tree)
        return ok;
    UnkSweepBox_l628c0c& sweep = ai->sweep;
    UnkOffsetList_l628c0c offsets = sweep.offsets;
    CVector2D from;
    {
        const CVector3D position = Position_l628c0c(self->owner);
        fn_710007b430(&from, &position);
    }
    CVector2D to;
    {
        const CVector3D position = Position_l628c0c(target);
        fn_710007b430(&to, &position);
    }
    bool found = false;
    for (UnkOffset_l628c0c* it = offsets.begin(); it != offsets.end(); ++it) {
        UnkOffset_l628c0c offset = *it;
        f32 angle = -1.0f;
        if (CObsydomithonAIComponent_GetAngleToTargetWithOffset(reinterpret_cast<UnkObsydomithonAI_b69a4*>(ai),
                                                                reinterpret_cast<const UnkVec2_b69a4*>(&offset), &angle)) {
            const u32 index = static_cast<s32>(__builtin_roundf(angle));
            Matrix44 pose;
            base::math::CopyMatrix(&pose, g_unk_7101a1a680);
            auto* animation = static_cast<UnkAnimFlagsHolder_b47a3*>(self->owner->field_0x220);
            GetPose_l628c0c(self, animation, index, pose);
            CVector3D center;
            // The box lies half its width past the reach, along the pose's x axis.
            center.x = 0.0f;
            center.y = 0.0f;
            center.z = 0.0f;
            const f32 reach = sweep.width * 0.5f + fn_710062c8c8(ai);
            center = CVector3D{pose.m[0], pose.m[4], pose.m[8]} * reach + center;
            UnkRotatedShapeDesc_a48fe0 desc = BoxAround_l628c0c(center, sweep);
            UnkHitBox_l628c0c box(&pose, &desc);
            if (QueryCollisionTreeForTransformedShapeOverlaps(tree, 0x20, reinterpret_cast<UnkShape*>(&box),
                                                              reinterpret_cast<const UnkMtx44*>(&g_unk_7101a1a680), nullptr, 0)) {
                sweep.offset = offset;
                found = true;
            }
        }
        if (found)
            break;
    }
    return found;
}
