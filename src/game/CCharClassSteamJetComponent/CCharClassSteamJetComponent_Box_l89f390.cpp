// CCharClassSteamJetComponent unit (tools/tu_map.py, unit 1350): sizes the jet's trigger box from its strength,
// along the owner's rotation with the owner's scale divided out, and turns it by the owner's z angle.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "game/CCharClassBaseTriggerComponent.h"
#include "game/UnkTU54.h"
#include "game/UnkXformNode.h"
#include "types.h"

struct UnkMat4f;
struct UnkSteamJet_ovb0008;

__attribute__((visibility("hidden"))) extern const base::math::Vector3 g_unk_710164af38;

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

static inline f32 InverseOrOne(f32 v) {
    return v == 0.0f ? 1.0f : 1.0f / v;
}

// The transform's matrix without its translation and with its scale divided out.
static inline base::math::Matrix44 UnscaledRotation(Transform& xform) {
    const base::math::Matrix44& world = xform.GetMatrix();
    base::math::Matrix44 rotation;
    base::math::CopyMatrix(&rotation, world);
    rotation.m[3] = 0.0f;
    rotation.m[7] = 0.0f;
    rotation.m[11] = 0.0f;
    const base::math::Vector3& scale = xform.scale;
    return fn_71000127c8(fn_7100079138(InverseOrOne(scale.x), InverseOrOne(scale.y), InverseOrOne(scale.z)),
                         rotation);
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_710089f390(UnkSteamJet_ovb0008* jet) {
    UnkSteamJetBox_l89f390* self = reinterpret_cast<UnkSteamJetBox_l89f390*>(jet);
    UnkSteamJetBoxOwner_l89f390* owner = self->owner;
    if (!owner)
        return;

    base::math::CVector2D extent;
    {
        base::math::CVector3D half;
        base::math::Matrix44 unscaled = UnscaledRotation(owner->xform);
        base::math::Vector3 dir =
            TransformPointByMatrixWithPerspectiveDivide(reinterpret_cast<const UnkMat4f*>(&unscaled), &g_unk_710164af38);

        f32 s = self->strength;
        half = base::math::CVector3D{s * dir.x, s * dir.y, s * dir.z} * 0.5f;
        fn_710007b430(&extent, &half);
    }

    f32 angle = self->owner->xform.GetAngle().z;
    fn_7100a48fe0(self, angle, self->field_0xbe8, self->strength, &extent);
}
