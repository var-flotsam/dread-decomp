// CPowerBombMovement unit (tools/tu_map.py, unit 1612): whether the point at `pos` plus `dir` (turned by the
// owner's angles) is open: nothing is hit on the way, or the hit is a breakable tile group the movement
// accepts.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CBreakableTileGroup.h"
#include "game/UnkGameManager.h"
#include "game/UnkSegmentHit_ld5b268.h"
#include "game/UnkTU54.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::math::CVector3D;
using base::reflection::ReflectedObject;

struct UnkBTObserverComponent;
UnkQueryObj* fn_7100ca7494(UnkBTObserverComponent* self, void* query);

struct UnkHitEntity_laaf0b0 {
    u8 pad_0x0[0x10];
    ReflectedObject* component;  // 0x10
};

struct UnkHitObject_laaf0b0 {
    u8 pad_0x0[0x10];
    UnkHitEntity_laaf0b0* entity;  // 0x10
};

struct UnkPowerBombOwner_laaf0b0 {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
};

struct UnkPowerBombCaster_laaef20 {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkPowerBombOwner_laaf0b0* owner;  // 0x30

    bool vf_0x300(u32 state) {
        return reinterpret_cast<bool (*)(UnkPowerBombCaster_laaef20*, u32)>(vtable[0x300 / 8])(this, state);
    }
};

bool fn_7100aaf0b0(UnkPowerBombCaster_laaef20* caster, const base::math::Vector3* pos,
                   const base::math::Vector3* dir) {
    UnkPowerBombOwner_laaf0b0* owner = caster->owner;
    if (!owner)
        return false;
    base::math::Vector3 turned = RotateVec3ByAngles(*dir, owner->xform.GetAngle());

    UnkGameManager* gm = g_unk_7101d47310;
    UnkTree* tree = gm->field_0x608 ? static_cast<UnkTree*>(gm->field_0x608->field_0x820) : nullptr;
    if (tree) {
        UnkHit_ld5b268 hit;
        bool swept;
        {
            base::math::Vector3 end(pos->x + turned.x, pos->y + turned.y, pos->z + turned.z);
            swept = fn_7100d5b268(tree, 9, reinterpret_cast<const CVector3D*>(pos), reinterpret_cast<const CVector3D*>(&end),
                                  &hit, true, true);
        }
        if (!swept && !fn_7100ca7494(reinterpret_cast<UnkBTObserverComponent*>(g_unk_7101d47310->field_0x1af8),
                                     const_cast<base::math::Vector3*>(pos)))
            return true;

        UnkHitObject_laaf0b0* object = reinterpret_cast<UnkHitObject_laaf0b0*>(hit.object.ptr);
        if (object && object->entity) {
            ReflectedObject* component = object->entity->component;
            if (component && fn_710009d50c(component->refl_GetDynamicClass(), fn_7100ca0484())) {
                base::math::Vector3 target(pos->x + turned.x, pos->y + turned.y, pos->z + turned.z);
                if (UnkQueryObj* tile = fn_7100ca2048(component, &target, 1)) {
                    if (caster->vf_0x300(fn_7100c9e960(tile)))
                        return true;
                }
            }
        }
    }
    return false;
}
