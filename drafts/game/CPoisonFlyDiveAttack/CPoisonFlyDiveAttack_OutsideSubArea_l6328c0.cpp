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

void fn_710007b430(base::math::CVector2D* out, const base::math::CVector3D* v);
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

bool fn_71006328c0(UnkDiveAttack_l6328c0* self) {
    f32 distance = fn_7100977b20(self->owner->movement) + 100.0f;
    UnkOwner_l6328c0* owner = self->owner;
    bool right = self->direction > 0.0f;
    f32 dir_x = right ? 1.0f : -1.0f;
    f32 dir_yz = right ? 0.0f : -0.0f;
    f32 x = owner->pos_x + distance * dir_x;
    f32 y = owner->pos_y + distance * dir_yz;
    f32 z = distance * dir_yz + owner->pos_z;
    base::math::CVector3D point = {x, y, z};

    if (!SubAreaManager()->current)
        return true;

    base::global::CRntVector<UnkRecB_b189*> found(0xf);
    UnkSubAreaMgr_l6328c0* manager = SubAreaManager();
    base::math::CVector2D point2d;
    fn_710007b430(&point2d, &point);
    bool outside = true;
    if (fn_7100ee2bd8(reinterpret_cast<UnkObjMgrB_b189*>(manager), &found, &point2d, 4, nullptr)) {
        for (UnkRecB_b189 **it = found.data, **end = it + found.count; it != end; ++it) {
            UnkSubAreaRec_l6328c0* rec = reinterpret_cast<UnkSubAreaRec_l6328c0*>(*it);
            if (rec->id == SubAreaManager()->current->id) {
                outside = false;
                break;
            }
        }
    }
    found.Free();
    return outside;
}
