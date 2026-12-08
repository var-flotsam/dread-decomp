// CAnimationComponent unit: samples an action's translation at each of its frames, turns each by a
// quarter turn and writes the average into `out`. Names and layouts are placeholders.
#include "base/math/Vector3.h"
#include "game/CAnimationComponent.h"
#include "game/UnkMtx44_b46a2.h"
#include "types.h"

struct UnkAnimActionSetsOwner;
struct UnkStruct_7101176ea8;

base::math::Vector3 fn_710007a320(const base::math::Vector3* v, f32 angle);

struct UnkAnimOwner_l17b598 {
    u8 pad_0x0[0x220];
    UnkAnimActionSetsOwner* anim;
};

struct UnkAnimComponent_l17b598 {
    u8 pad_0x0[0x30];
    UnkAnimOwner_l17b598* owner;
};

struct UnkAnimAction_l17b598 {
    u8 pad_0x0[0x24];
    s32 lastFrame;
};

void fn_710117b598(UnkAnimComponent_l17b598* self, void* id, u64 key, f32* out) {
    UnkAnimActionSetsOwner* anim = self->owner->anim;
    if (!anim)
        return;
    void* entry = fn_7101176d34(reinterpret_cast<UnkStruct_7101176ea8*>(anim), id);
    if (!entry)
        return;
    UnkAnimAction_l17b598* action = static_cast<UnkAnimAction_l17b598*>(entry);

    f32 sumX = 0.0f;
    f32 sumY = 0.0f;
    f32 sumZ = 0.0f;
    s32 samples = 0;
    for (s32 frame = 0; frame <= action->lastFrame; frame++) {
        UnkMtx44_b46a2 mtx = {};
        mtx.m[15] = 1;
        mtx.m[10] = 1;
        mtx.m[5] = 1;
        mtx.m[0] = 1;
        fn_7101179878(anim, entry, 0, key, &mtx, 2, static_cast<f32>(frame));
        samples = frame + 1;
        base::math::Vector3 pos(mtx.m[3], mtx.m[7], mtx.m[11]);
        base::math::Vector3 turned = fn_710007a320(&pos, 1.5707964f);
        sumY += turned.y;
        sumX += turned.x;
        sumZ += turned.z;
    }
    f32 count = static_cast<f32>(samples);
    out[0] = sumX / count;
    out[1] = sumY / count;
    out[2] = sumZ / count;
}
