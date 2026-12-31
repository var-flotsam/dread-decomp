// build-flags: debug-info
// CDropterDiveAttack's unit (tools/tu_map.py unit 778): whether the point beside the owner, 120 past the movement's
// reach along the world's x axis on the side it faces, is outside the current sub-area (also true when there is no
// current one).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "game/CCharacterMovement.h"
#include "game/UnkActor.h"
#include "game/UnkDropterDive_ovb0132.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2577.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Matrix44;

struct UnkObjMgrB_b189;
struct UnkRecB_b189;
struct UnkObjB_b189;

struct UnkSubAreaRecord_l4ea914 {
    void* owner;

    bool operator==(const UnkSubAreaRecord_l4ea914& other) const { return owner == other.owner; }
};

struct UnkSubAreaManager_l4ea914 {
    u8 pad_0x0[0x3f0];
    UnkSubAreaRecord_l4ea914* current;  // 0x3f0
};

// The sub-areas a query finds, freed at the end of their scope.
struct UnkFoundAreas_l4ea914 : base::global::CRntVector<UnkSubAreaRecord_l4ea914*> {
    UnkFoundAreas_l4ea914() : base::global::CRntVector<UnkSubAreaRecord_l4ea914*>(0xf) {}
    ~UnkFoundAreas_l4ea914() { Free(); }
};

// What the walk over the found sub-areas says.
struct UnkAreaSearch_l4ea914 {
    bool outside : 1;
};

static inline UnkSubAreaManager_l4ea914* SubAreaManager() {
    if (!g_unk_7101d47360) {
        UnkManager* manager = static_cast<UnkManager*>(AllocateObject(0xae8, 0x3f));
        fn_7100ee1f34(manager);
        g_unk_7101d47360 = manager;
    }
    return reinterpret_cast<UnkSubAreaManager_l4ea914*>(g_unk_7101d47360);
}

static inline const Matrix44& Transform(UnkActor* actor) {
    return fn_710002614c(reinterpret_cast<const Matrix44*>(actor->field_0x38));
}

static inline CVector3D Position(const UnkActor* actor) {
    return CVector3D{actor->field_0x44, actor->field_0x54, actor->field_0x64};
}

bool fn_71004ea914(UnkDropterDive_ovb0132* self) {
    f32 reach = fn_7100977b20(self->owner->field_0x1f8);
    const CVector3D right = {1.0f, 0.0f, 0.0f};
    CVector3D target;
    f32 facing = Transform(self->owner).m[2];
    CVector3D position = Position(self->owner);
    reach += 120.0f;
    CVector3D side = facing > 0.0f ? right : -right;
    const CVector3D step = {reach * side.x, reach * side.y, reach * side.z};
    target.x = position.x + step.x;
    target.y = position.y + step.y;
    target.z = position.z + step.z;

    if (!SubAreaManager()->current)
        return true;
    {
        UnkFoundAreas_l4ea914 areas;
        UnkSubAreaManager_l4ea914* manager = SubAreaManager();
        CVector2D point;
        fn_710007b430(&point, &target);
        if (!fn_7100ee2bd8(reinterpret_cast<UnkObjMgrB_b189*>(manager),
                           reinterpret_cast<base::global::CRntVector<UnkRecB_b189*>*>(&areas), &point, 4, nullptr))
            return true;
        UnkAreaSearch_l4ea914 search = {true};
        for (UnkSubAreaRecord_l4ea914* area : areas) {
            if (*area == *SubAreaManager()->current) {
                search.outside = false;
                break;
            }
        }
        if (search.outside)
            return true;
    }
    return false;
}
