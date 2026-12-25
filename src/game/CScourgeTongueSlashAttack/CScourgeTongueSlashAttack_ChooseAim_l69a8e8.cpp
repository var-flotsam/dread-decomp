// CScourgeTongueSlashAttack unit (tools/tu_map.py unit 1031): chooses the tongue's angle and distance from the Scourge
// AI: its own aim when it is within the character class's limits and nothing blocks it, else straight ahead, up or
// back, whichever way the target lies, at the longest distance. False when nothing fits.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkActor.h"
#include "game/UnkTileOutline.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::math::Vector3;
using base::reflection::ReflectedObject;

struct UnkScourgeAI_b66a4;
struct UnkScourgeAI_l69b410;
struct UnkScourgeAI_ovb0115;
struct UnkScourgeCharClass_ovb0115;
struct UnkScourgeSlash_b0115;

bool fn_710069f680(UnkScourgeAI_b66a4* self, void* a, void* b);
f32 fn_710069e868(UnkScourgeCharClass_ovb0115* self);
f32 fn_710069e874(UnkScourgeCharClass_ovb0115* self);
f32 fn_710069e87c(UnkScourgeCharClass_ovb0115* self);
void fn_710069fa90(void* self, const base::math::CVector3D* center, const base::math::CVector3D* from,
                   const base::math::CVector3D* to, UnkTileOutline* out, f32 angle, f32 length, f32 width);
bool fn_71006a0480(UnkScourgeAI_l69b410* ai, UnkTileOutline* outline, s32 mode);
bool fn_710069fbf4(UnkScourgeAI_ovb0115* self, f32 angle, f32 range, f32 width, const base::math::Vector3* pos,
                   const base::math::Vector3* forward, const base::math::Vector3* up, f32* distance, bool flag);

struct UnkScourgeCharClass_l69a8e8 : ReflectedObject {
    u8 pad_0x8[0x658 - 0x8];
    f32 sweep_width;  // 0x658
    u8 pad_0x65c[0x8];
    f32 tongue_width;  // 0x664

    UnkScourgeCharClass_ovb0115* AsShared() { return reinterpret_cast<UnkScourgeCharClass_ovb0115*>(this); }
    f32 MinAngle() { return fn_710069e874(AsShared()); }
    f32 MaxAngle() { return fn_710069e87c(AsShared()); }
    f32 MaxDistance() { return fn_710069e868(AsShared()); }
};
static_assert(__builtin_offsetof(UnkScourgeCharClass_l69a8e8, tongue_width) == 0x664, "layout");

struct UnkScourgeAI_l69a8e8 : ReflectedObject {
    u8 pad_0x8[0x8];
    ReflectedObject* char_class;  // 0x10
};

struct UnkScourgeSlash_l69a8e8 {
    void** vtable;
    UnkActor* actor;  // 0x8
    u8 pad_0x10[0x18];
    void* field_0x28;
};

// The address of a point passed by address.
static inline const base::math::CVector3D* At(const Vector3& v) {
    return reinterpret_cast<const base::math::CVector3D*>(&v);
}

static inline Transform& TransformOf(UnkActor* actor) {
    return *reinterpret_cast<Transform*>(actor->field_0x38);
}

// A column of the actor's matrix: 2 is forward, 1 is up.
static inline Vector3 Axis(UnkActor* actor, u32 column) {
    const base::math::Matrix44& m = TransformOf(actor).GetMatrix();
    return Vector3(m.m[column], m.m[column + 4], m.m[column + 8]);
}

static inline f32 Dot(const Vector3& a, const Vector3& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

static inline Vector3 Difference(const Vector3& a, const Vector3& b) {
    return Vector3(a.x - b.x, a.y - b.y, a.z - b.z);
}

static inline Vector3 Normalized(const Vector3& v) {
    f32 scale = 1.0f / (sqrtf(Dot(v, v)) + 0.0001f);
    return Vector3(v.x * scale, v.y * scale, v.z * scale);
}

// The object as T when its class is (or derives from) the getter's class, else null.
template <class T, const base::reflection::CClass* (*GetClass)()>
static inline T* DynCast(ReflectedObject* object) {
    if (object && fn_710009d50c(object->refl_GetDynamicClass(), GetClass()))
        return static_cast<T*>(object);
    return nullptr;
}

static inline bool IsWithin(f32 angle, f32 min_angle, f32 max_angle, f32 distance, f32 max_distance) {
    return angle >= min_angle && angle <= max_angle && distance <= max_distance;
}

// Where the aim comes from: the AI's own, or worked out from where the target lies.
enum AimKind_l69a8e8 : s32 {
    kAimAtTarget = 0,
    kAimFromAI = 1,
};

// The aim against `target`; false when the tongue can't reach it, true with no aim (-1) when the AI has none.
static inline bool ChooseAim(UnkScourgeSlash_l69a8e8* self, UnkScourgeAI_l69a8e8* ai,
                             UnkScourgeCharClass_l69a8e8* char_class, UnkActor* target, f32* out_angle,
                             f32* out_distance) {
    Vector3 pos = TransformOf(self->actor).GetTranslation();
    f32 angle = -1.0f;
    f32 distance = -1.0f;
    if (fn_710069f680(reinterpret_cast<UnkScourgeAI_b66a4*>(ai), &angle, &distance)) {
        AimKind_l69a8e8 kind = kAimAtTarget;
        // The AI's own aim: within the limits, its outline free and the target in the way.
        if (IsWithin(angle, char_class->MinAngle(), char_class->MaxAngle(), distance, char_class->MaxDistance())) {
            f32 hit = 3.40282347e+38f;
            UnkTileOutline outline;
            fn_710069fa90(ai, At(pos), At(Axis(self->actor, 2)), At(Axis(self->actor, 1)), &outline, angle, distance,
                          char_class->tongue_width);
            if (fn_71006a0480(reinterpret_cast<UnkScourgeAI_l69b410*>(ai), &outline, 0)) {
                Vector3 forward = Axis(self->actor, 2);
                Vector3 up = Axis(self->actor, 1);
                if (fn_710069fbf4(reinterpret_cast<UnkScourgeAI_ovb0115*>(ai), angle, distance,
                                  char_class->sweep_width, &pos, &forward, &up, &hit, false)) {
                    distance = hit;
                    kind = kAimFromAI;
                }
            }
        }

        switch (kind) {
        case kAimAtTarget: {
            // Straight ahead, back or up, whichever way the target lies, as far as it goes.
            angle = -1.0f;
            distance = -1.0f;
            Vector3 dir = Normalized(Difference(TransformOf(target).GetTranslation(), pos));
            f32 ahead = Dot(Axis(self->actor, 2), dir);
            if (ahead > 0.5f)
                angle = 0.0f;
            else if (ahead < -0.5f)
                angle = 180.0f;
            else if (Dot(Axis(self->actor, 1), dir) > 0.5f)
                angle = 90.0f;
            else
                return false;
            distance = char_class->MaxDistance();

            f32 hit = 3.40282347e+38f;
            {
                Vector3 forward = Axis(self->actor, 2);
                Vector3 up = Axis(self->actor, 1);
                if (!fn_710069fbf4(reinterpret_cast<UnkScourgeAI_ovb0115*>(ai), angle, distance,
                                   char_class->sweep_width, &pos, &forward, &up, &hit, true))
                    return false;
            }
            distance = hit;
            UnkTileOutline outline;
            fn_710069fa90(ai, At(pos), At(Axis(self->actor, 2)), At(Axis(self->actor, 1)), &outline, angle, distance,
                          char_class->tongue_width);
            if (!fn_71006a0480(reinterpret_cast<UnkScourgeAI_l69b410*>(ai), &outline, 1))
                return false;
            break;
        }
        case kAimFromAI:
            break;
        }
    }
    *out_angle = angle;
    *out_distance = distance;
    return true;
}

bool fn_710069a8e8(UnkScourgeSlash_b0115* attack, void* out_angle, void* out_distance) {
    UnkScourgeSlash_l69a8e8* self = reinterpret_cast<UnkScourgeSlash_l69a8e8*>(attack);
    UnkActor* target = fn_7100d7c990(self->actor);
    auto* ai = DynCast<UnkScourgeAI_l69a8e8, fn_710069ef44>(static_cast<ReflectedObject*>(self->actor->field_0x240));
    auto* char_class = ai ? DynCast<UnkScourgeCharClass_l69a8e8, fn_710069de24>(ai->char_class) : nullptr;
    if (target && char_class && self->field_0x28)
        return ChooseAim(self, ai, char_class, target, static_cast<f32*>(out_angle), static_cast<f32*>(out_distance));
    return true;
}
