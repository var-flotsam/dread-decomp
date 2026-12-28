// CPoisonFlyDiveAttack unit: whether the point ahead of the actor (in the direction it faces) lies outside
// the current sub-area of the sub-area manager.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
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
    base::global::CStrId id;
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

static inline bool IsCurrent(const UnkRecB_b189* area) {
    return reinterpret_cast<const UnkSubAreaRec_l6328c0*>(area)->id == SubAreaManager()->current->id;
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
bool fn_71006328c0(UnkDiveAttack_l6328c0* self) {
    f32 distance = fn_7100977b20(self->owner->movement);
    bool right = self->direction > 0.0f;
    UnkOwner_l6328c0* owner = self->owner;
    base::math::CVector3D position = {owner->pos_x, owner->pos_y, owner->pos_z};
    distance += 100.0f;
    // The x axis, or its negative.
    base::math::CVector3D facing = {right ? 1.0f : -1.0f, right ? 0.0f : -0.0f, right ? 0.0f : -0.0f};
    base::math::CVector3D point = {position.x + facing.x * distance, position.y + facing.y * distance,
                                   position.z + facing.z * distance};

    // Outside when none of the sub-areas around the point is the current one.
    bool outside = true;
    if (SubAreaManager()->current) {
        base::global::CRntVector<UnkRecB_b189*> found(0xf);
        UnkSubAreaMgr_l6328c0* manager = SubAreaManager();
        base::math::CVector2D point2d;
        fn_710007b430(&point2d, &point);
        if (fn_7100ee2bd8(reinterpret_cast<UnkObjMgrB_b189*>(manager), &found, &point2d, 4, nullptr)) {
            bool done = false;
            for (UnkRecB_b189 **it = found.data, **end = it + found.count; it != end && !done; ++it) {
                done = IsCurrent(*it);
                if (done)
                    outside = false;
            }
        }
        found.Free();
    }
    return outside;
}
