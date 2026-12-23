// CPoisonFlyDiveAttack unit: whether the point ahead of the actor (in the direction it faces) lies outside
// the current sub-area of the sub-area manager. Names and layouts are placeholders.
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "game/CCharacterMovement.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2577.h"
#include "types.h"

struct UnkRecB_b189;
struct UnkObjB_b189;
struct UnkObjMgrB_b189;

bool fn_7100ee2bd8(UnkObjMgrB_b189* self, base::global::CRntVector<UnkRecB_b189*>* out, const base::math::CVector2D* pos,
                   u32 mask, UnkObjB_b189* skip);

// A sub-area record: its id comes first.
struct UnkSubAreaRec_l6328c0 {
    u64 id;
};

// The view of the sub-area manager this function reads: the current sub-area at 0x3f0.
struct UnkSubAreaMgr_l6328c0 {
    u8 pad_0x0[0x3f0];
    UnkSubAreaRec_l6328c0* current;
};

struct UnkOwner_l6328c0 {
    u8 pad_0x0[0x44];
    f32 pos_x;
    u8 pad_0x48[0xc];
    f32 pos_y;
    u8 pad_0x58[0xc];
    f32 pos_z;
    u8 pad_0x68[0x190];
    void* movement;
};
static_assert(__builtin_offsetof(UnkOwner_l6328c0, movement) == 0x1f8, "UnkOwner_l6328c0 layout");

struct UnkDiveAttack_l6328c0 {
    u8 pad_0x0[8];
    UnkOwner_l6328c0* owner;
    u8 pad_0x10[0x38];
    f32 direction;
};

static inline UnkSubAreaMgr_l6328c0* SubAreaManager() {
    UnkManager* manager = g_unk_7101d47360;
    if (!manager) {
        manager = static_cast<UnkManager*>(AllocateObject(0xae8, 0x3f));
        fn_7100ee1f34(manager);
        g_unk_7101d47360 = manager;
    }
    return reinterpret_cast<UnkSubAreaMgr_l6328c0*>(manager);
}

// Whether none of the sub-areas is the current one.
static inline bool NoneIsCurrent(const base::global::CRntVector<UnkRecB_b189*>& areas) {
    bool none = true;
    bool same = false;
    for (UnkRecB_b189 **it = areas.data, **end = it + areas.count; it != end && !same; ++it) {
        same = reinterpret_cast<UnkSubAreaRec_l6328c0*>(*it)->id == SubAreaManager()->current->id;
        if (same)
            none = false;
    }
    return none;
}

bool fn_71006328c0(UnkDiveAttack_l6328c0* self) {
    f32 distance = fn_7100977b20(self->owner->movement);
    bool right = self->direction > 0.0f;
    UnkOwner_l6328c0* owner = self->owner;
    base::math::CVector3D pos = {owner->pos_x, owner->pos_y, owner->pos_z};
    distance += 100.0f;
    // The x axis or its negative, `distance` long.
    base::math::CVector3D ahead = {distance * (right ? 1.0f : -1.0f), distance * (right ? 0.0f : -0.0f),
                                   distance * (right ? 0.0f : -0.0f)};
    base::math::CVector3D point = {pos.x + ahead.x, pos.y + ahead.y, pos.z + ahead.z};
    if (!SubAreaManager()->current)
        return true;

    // Outside when none of the sub-areas around the point is the current one.
    base::global::CRntVector<UnkRecB_b189*> found(0xf);
    UnkSubAreaMgr_l6328c0* manager = SubAreaManager();
    base::math::CVector2D point2d;
    fn_710007b430(&point2d, &point);
    u32 outside = 1;
    if (fn_7100ee2bd8(reinterpret_cast<UnkObjMgrB_b189*>(manager), &found, &point2d, 4, nullptr))
        outside = NoneIsCurrent(found);
    found.Free();
    return outside != 0;
}
