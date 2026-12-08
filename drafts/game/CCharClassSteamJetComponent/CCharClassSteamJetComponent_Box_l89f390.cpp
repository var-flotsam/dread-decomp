// CCharClassSteamJetComponent unit (tools/tu_map.py, unit 1350): sizes the jet's trigger box from its strength,
// along the owner's rotation with the owner's scale divided out, and turns it by the owner's z angle.
// Names and layouts are placeholders.
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "game/UnkTU54.h"
#include "game/UnkXformNode.h"
#include "types.h"

struct UnkMat4f;
struct UnkSteamJet_ovb0008;

void fn_7100a48fe0(void* self, f32 angle, f32 a, f32 b, const base::math::CVector2D* dir);
extern const base::math::Vector3 g_unk_710164af38 __attribute__((visibility("hidden")));

struct UnkSteamJetBoxOwner_l89f390 {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
};

struct UnkSteamJetBox_l89f390 {
    u8 pad_0x0[0x30];
    UnkSteamJetBoxOwner_l89f390* owner;  // 0x30
    u8 pad_0x38[0xbac];
    f32 strength;  // 0xbe4
    f32 field_0xbe8;
};
static_assert(__builtin_offsetof(UnkSteamJetBox_l89f390, strength) == 0xbe4, "UnkSteamJetBox_l89f390 layout");
static_assert(__builtin_offsetof(UnkSteamJetBoxOwner_l89f390, xform.flags) == 0x90, "layout");

inline f32 InverseOrOne(f32 v) {
    return v == 0.0f ? 1.0f : 1.0f / v;
}

// The transform's matrix without its translation and with its scale divided out.
inline base::math::Matrix44 UnscaledRotation(Transform& xform) {
    const base::math::Matrix44& world = xform.GetMatrix();
    base::math::Matrix44 rotation;
    rotation.m[0] = world.m[0];
    rotation.m[1] = world.m[1];
    rotation.m[2] = world.m[2];
    rotation.m[3] = 0.0f;
    rotation.m[4] = world.m[4];
    rotation.m[5] = world.m[5];
    rotation.m[6] = world.m[6];
    rotation.m[7] = 0.0f;
    rotation.m[8] = world.m[8];
    rotation.m[9] = world.m[9];
    rotation.m[10] = world.m[10];
    rotation.m[11] = 0.0f;
    rotation.m[12] = world.m[12];
    rotation.m[13] = world.m[13];
    rotation.m[14] = world.m[14];
    rotation.m[15] = world.m[15];
    return fn_71000127c8(
        fn_7100079138(InverseOrOne(xform.scale.x), InverseOrOne(xform.scale.y), InverseOrOne(xform.scale.z)),
        rotation);
}

void fn_710089f390(UnkSteamJet_ovb0008* jet) {
    UnkSteamJetBox_l89f390* self = reinterpret_cast<UnkSteamJetBox_l89f390*>(jet);
    UnkSteamJetBoxOwner_l89f390* owner = self->owner;
    if (!owner)
        return;

    base::math::CVector2D extent;
    {
        base::math::Vector3 half;
        base::math::Matrix44 unscaled = UnscaledRotation(owner->xform);
        base::math::Vector3 dir =
            TransformPointByMatrixWithPerspectiveDivide(reinterpret_cast<const UnkMat4f*>(&unscaled), &g_unk_710164af38);

        f32 s = self->strength;
        f32 x = s * dir.x;
        f32 y = s * dir.y;
        f32 z = s * dir.z;
        half.x = x * 0.5f;
        half.y = y * 0.5f;
        half.z = z * 0.5f;
        fn_710007b430(&extent, reinterpret_cast<const base::math::CVector3D*>(&half));
    }

    f32 angle = self->owner->xform.GetAngle().z;
    fn_7100a48fe0(self, angle, self->field_0xbe8, self->strength, &extent);
}
