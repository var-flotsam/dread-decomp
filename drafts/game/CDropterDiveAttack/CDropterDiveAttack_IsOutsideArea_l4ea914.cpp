// CDropterDiveAttack (unit 778): checks whether the point ahead of the owner, past its movement
// distance plus 120, lies outside the owner's current sub-area.
// Inferred names, layouts and comments are unchecked unless marked.
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "game/CCharacterMovement.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2577.h"
#include "types.h"

struct UnkObjMgrB_b189;
struct UnkRecB_b189;
struct UnkObjB_b189;

bool fn_7100ee2bd8(UnkObjMgrB_b189* self, base::global::CRntVector<UnkRecB_b189*>* out, const base::math::CVector2D* pos,
                   u32 mask, UnkObjB_b189* skip);

struct UnkSubAreaRec_l4ea914 {
    void* field_0x0;
};

struct UnkSubAreaMgr_l4ea914 {
    u8 pad_0x0[0x3f0];
    UnkSubAreaRec_l4ea914* field_0x3f0;
};

struct UnkOwner_l4ea914 {
    u8 pad_0x0[0x38];
    base::math::Matrix44 transform;
    u8 pad_0x78[0x1f8 - 0x78];
    void* movement;
};

struct UnkDiveAttack_l4ea914 {
    u8 pad_0x0[8];
    UnkOwner_l4ea914* owner;
};

static inline UnkSubAreaMgr_l4ea914* GetSubAreaManager() {
    UnkManager* manager = g_unk_7101d47360;
    if (!manager) {
        manager = static_cast<UnkManager*>(AllocateObject(0xae8, 0x3f));
        fn_7100ee1f34(manager);
        g_unk_7101d47360 = manager;
    }
    return reinterpret_cast<UnkSubAreaMgr_l4ea914*>(manager);
}

bool fn_71004ea914(UnkDiveAttack_l4ea914* self) {
    f32 dist = fn_7100977b20(self->owner->movement);
    const base::math::Matrix44& m = fn_710002614c(&self->owner->transform);
    bool facing_right = m.m[2] > 0.0f;
    f32 side = facing_right ? 1.0f : -1.0f;
    f32 none = facing_right ? 0.0f : -0.0f;
    dist += 120.0f;
    const base::math::Matrix44& t = self->owner->transform;
    f32 x = t.m[3];
    f32 y = t.m[7];
    f32 z = t.m[11];
    base::math::CVector3D target = {x + dist * side, y + dist * none, dist * none + z};

    if (!GetSubAreaManager()->field_0x3f0)
        return true;

    base::global::CRntVector<UnkSubAreaRec_l4ea914*> areas(0xf);
    base::math::CVector2D point;
    UnkSubAreaMgr_l4ea914* manager = GetSubAreaManager();
    fn_710007b430(&point, &target);
    bool outside = true;
    if (fn_7100ee2bd8(reinterpret_cast<UnkObjMgrB_b189*>(manager),
                      reinterpret_cast<base::global::CRntVector<UnkRecB_b189*>*>(&areas), &point, 4, nullptr)) {
        for (UnkSubAreaRec_l4ea914* area : areas) {
            if (area->field_0x0 == GetSubAreaManager()->field_0x3f0->field_0x0) {
                outside = false;
                break;
            }
        }
    }
    areas.Free();
    return outside;
}
