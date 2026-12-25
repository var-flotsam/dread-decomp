// Unit 2704 (tools/tu_map.py, the spawn point component): puts a spawned actor in its place: at the spawn point's
// position and angles, dropped to the ground below when the component asks for it, and lined up with the slope of
// what a probe down (or in four directions, for some AI classes) hits.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/UnkZeroVector3.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CCharacterMovement.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2704.h"
#include "game/UnkTU54.h"
#include "game/UnkXformNode.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::math::CVector3D;
using base::math::Vector3;
using base::reflection::ReflectedObject;

struct UnkActor;  // The callers' name for the actor.

struct UnkGroundEntity;
// A position returned through x8: its copy constructor is not trivial.
struct UnkGroundPoint : CVector3D {
    UnkGroundPoint(f32 x_, f32 y_, f32 z_) {
        x = x_;
        y = y_;
        z = z_;
    }
    UnkGroundPoint(const UnkGroundPoint& o) {
        x = o.x;
        y = o.y;
        z = o.z;
    }
};
bool fn_71010c8f4c(char* p0);
Vector3 fn_710007a8d0(const void* a, const void* b, const void* c);

// The axes of a rotation.
struct UnkAxes_l12b0c0 {
    Vector3 right;    // 0x0
    Vector3 up;       // 0xc
    Vector3 forward;  // 0x18
};
UnkAxes_l12b0c0 fn_710007a870(const Vector3& angles);

// The directions the probe goes in: down first.
extern const CVector3D g_unk_710164cf88 __attribute__((visibility("hidden")));
extern const CVector3D g_unk_710164cf94 __attribute__((visibility("hidden")));
extern const CVector3D g_unk_710164cfa0 __attribute__((visibility("hidden")));
extern const CVector3D g_unk_710164cfac __attribute__((visibility("hidden")));

struct UnkProbeRef_l12b0c0 {
    UnkRefObject* p;

    UnkProbeRef_l12b0c0() : p(nullptr) {}
    ~UnkProbeRef_l12b0c0() {
        if (UnkRefObject* object = p) {
            if (--object->ref_count == 0)
                object->vf_0x10();
        }
    }
};

// The collision hit fn_7100977e50 fills in (0x48 bytes, UnkCollisionHit of src/game/CCharacterMovement.cpp).
struct UnkProbeHit_l12b0c0 {
    UnkProbeRef_l12b0c0 object;
    UnkProbeRef_l12b0c0 field_0x8;
    s32 id;
    f32 values[12];  // 0x14: the point first, the normal from the seventh

    UnkProbeHit_l12b0c0() : id(-1), values() {}
    const Vector3& Point() const { return reinterpret_cast<const Vector3&>(values[0]); }
    const Vector3& Normal() const { return reinterpret_cast<const Vector3&>(values[6]); }
};
static_assert(sizeof(UnkProbeHit_l12b0c0) == 0x48, "layout");

struct UnkSpawnMovement_l12b0c0 {
    void** vtable;
    u8 pad_0x8[0x3d0 - 0x8];
    u32 collision_mask;  // 0x3d0

    UnkCharacterMovement* vf_0x2a8() {
        return reinterpret_cast<UnkCharacterMovement* (*)(UnkSpawnMovement_l12b0c0*)>(vtable[0x2a8 / 8])(this);
    }
};

struct UnkSpawnAIClass_l12b0c0 : ReflectedObject {
    u8 pad_0x8[0xec - 0x8];
    s32 field_0xec;
};

struct UnkSpawnAI_l12b0c0 {
    u8 pad_0x0[0x10];
    ReflectedObject* char_class;  // 0x10
};

struct UnkSpawnMover_l12b0c0 {
    u8 pad_0x0[0x100];
    f32 field_0x100;
};

struct UnkSpawnActor_l12b0c0 {
    void** vtable;
    u8 pad_0x8[0x30];
    Transform xform;  // 0x38
    u8 pad_0x94[0x1f0 - 0x94];
    UnkSpawnMover_l12b0c0* mover;  // 0x1f0
    UnkFlagged* shape;             // 0x1f8
    u8 pad_0x200[0x18];
    UnkSpawnMovement_l12b0c0* movement;  // 0x218
    u8 pad_0x220[0x20];
    UnkSpawnAI_l12b0c0* ai;  // 0x240

    void vf_0xd0(const Vector3* position, bool now) {
        reinterpret_cast<void (*)(UnkSpawnActor_l12b0c0*, const Vector3*, bool)>(vtable[0xd0 / 8])(this, position, now);
    }
    void vf_0xd8(const Vector3* angle, bool now) {
        reinterpret_cast<void (*)(UnkSpawnActor_l12b0c0*, const Vector3*, bool)>(vtable[0xd8 / 8])(this, angle, now);
    }
};
static_assert(__builtin_offsetof(UnkSpawnActor_l12b0c0, ai) == 0x240, "layout");

struct UnkSpawnPoint_l12b0c0 {
    u8 pad_0x0[0x30];
    UnkSpawnActor_l12b0c0* owner;  // 0x30
    u8 pad_0x38[0x108 - 0x38];
    bool drop_to_ground;  // 0x108
    bool align_to_ground;  // 0x109
};

inline Vector3 Scale_l12b0c0(f32 s, const Vector3& v) { return Vector3(s * v.x, s * v.y, s * v.z); }

inline Vector3 Add_l12b0c0(const Vector3& a, const Vector3& b) { return Vector3(a.x + b.x, a.y + b.y, a.z + b.z); }

inline f32 Dot_l12b0c0(const Vector3& a, const Vector3& b) { return a.x * b.x + a.y * b.y + a.z * b.z; }

inline Vector3 Cross_l12b0c0(const Vector3& a, const Vector3& b) {
    return Vector3(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
}

inline bool IsNear_l12b0c0(f32 a, f32 b) { return a - 0.001f <= b && a + 0.001f >= b; }

static inline UnkSpawnAIClass_l12b0c0* AsAIClass(ReflectedObject* object) {
    if (!object)
        return nullptr;
    return fn_710009d50c(object->refl_GetDynamicClass(), fn_7100408b2c()) ? static_cast<UnkSpawnAIClass_l12b0c0*>(object)
                                                                          : nullptr;
}

static inline bool ProbesAround(UnkSpawnActor_l12b0c0* actor) {
    if (!actor->ai)
        return false;
    UnkSpawnAIClass_l12b0c0* ai_class = AsAIClass(actor->ai->char_class);
    return ai_class && ai_class->field_0xec == 2;
}

static inline bool Probe(UnkSpawnMovement_l12b0c0* movement, f32 reach, const Vector3& from, UnkProbeHit_l12b0c0* hit,
                         const CVector3D* direction) {
    return fn_7100977e50(movement->vf_0x2a8(), 1.0f, reach, 3.40282347e+38f, 0.0f, movement->collision_mask,
                         reinterpret_cast<const CVector3D*>(&from), nullptr, reinterpret_cast<UnkCollisionHit*>(hit),
                         direction);
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_710112b0c0(CSpawnPointComponent* component, UnkActor* spawned) {
    auto* self = reinterpret_cast<UnkSpawnPoint_l12b0c0*>(component);
    auto* actor = reinterpret_cast<UnkSpawnActor_l12b0c0*>(spawned);
    Vector3 spawn_position(0.0f, 0.0f, 0.0f);
    Vector3 spawn_angle(0.0f, 0.0f, 0.0f);
    fn_710112ab08(component, &spawn_position, &spawn_angle);
    Vector3 position = spawn_position;
    Vector3 angle = spawn_angle;
    if (self->drop_to_ground)
        position = reinterpret_cast<const Vector3&>(static_cast<const UnkGroundPoint&>(
            fn_7100d7b540(reinterpret_cast<UnkGroundEntity*>(actor), reinterpret_cast<const UnkGroundPoint*>(&position))));

    UnkSpawnMovement_l12b0c0* movement;
    if (self->align_to_ground && (movement = actor->movement) && fn_71010c8f4c(reinterpret_cast<char*>(movement))) {
        UnkProbeHit_l12b0c0 hit;
        bool found = false;
        if (ProbesAround(actor)) {
            found = Probe(movement, 50.0f, spawn_position, &hit, &g_unk_710164cf88) ||
                    Probe(movement, 50.0f, spawn_position, &hit, &g_unk_710164cf94) ||
                    Probe(movement, 50.0f, spawn_position, &hit, &g_unk_710164cfa0) ||
                    Probe(movement, 50.0f, spawn_position, &hit, &g_unk_710164cfac);
        } else if (movement->vf_0x2a8()) {
            UnkCharacterMovement* character = movement->vf_0x2a8();
            u32 mask = movement->collision_mask;
            f32 height = fn_7100977bec(reinterpret_cast<UnkFlagged*>(movement));
            Vector3 from(spawn_position.x - height * 0.0f, spawn_position.y - height * -1.0f,
                         spawn_position.z - height * 0.0f);
            found = fn_7100977e50(character, 1.0f, 500.0f, 3.40282347e+38f, 0.0f, mask,
                                  reinterpret_cast<const CVector3D*>(&from), nullptr,
                                  reinterpret_cast<UnkCollisionHit*>(&hit), &g_unk_710164cf88);
        }
        if (found) {
            Vector3 normal = hit.Normal();
            position = hit.Point();
            if (actor->shape) {
                f32 height = fn_7100977bec(actor->shape);
                position = Add_l12b0c0(Scale_l12b0c0(height, normal), position);
            }
            UnkAxes_l12b0c0 axes = fn_710007a870(angle);
            if (IsNear_l12b0c0(fabsf(Dot_l12b0c0(normal, axes.forward)), 1.0f)) {
                // The actor faces along the normal: it is turned to face the way the spawn point's owner does.
                Vector3 forward = Cross_l12b0c0(normal, Vector3(0.0f, 0.0f, -1.0f));
                const base::math::Matrix44& owner = self->owner->xform.GetMatrix();
                if (Dot_l12b0c0(Vector3(owner.m[2], owner.m[6], owner.m[10]), forward) < 0.0f)
                    forward = Vector3(-forward.x, -forward.y, -forward.z);
                Vector3 right = Cross_l12b0c0(normal, forward);
                base::math::Matrix44 matrix;
                fn_71000769f0(&matrix, &right, &normal, &forward, &g_unk_7101647790);
                angle = fn_7100079b18(reinterpret_cast<Transform*>(&matrix), 0.0f);
            } else {
                axes.up = normal;
                axes.right = Cross_l12b0c0(axes.up, axes.forward);
                axes.forward = Cross_l12b0c0(axes.right, axes.up);
                angle = fn_710007a8d0(&axes.right, &axes.up, &axes.forward);
            }
        }
    }

    actor->vf_0xd0(&position, true);
    actor->vf_0xd8(&angle, true);
    if (actor->mover)
        actor->mover->field_0x100 = position.z;
}
