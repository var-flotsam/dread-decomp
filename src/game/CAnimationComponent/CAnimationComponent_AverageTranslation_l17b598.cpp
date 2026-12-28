// CAnimationComponent unit: samples an action's translation at each of its frames, turns each by a
// quarter turn and writes the average into `out`.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Vector3.h"
#include "game/CAnimationComponent.h"
#include "game/UnkMtx44_b46a2.h"
#include "game/UnkVec3fOps.h"
#include "types.h"

struct UnkAnimActionSetsOwner;
struct UnkStruct_7101176ea8;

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

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_710117b598(void* animation, u64 id, u64 key, base::math::Vector3* out, bool) {
    UnkAnimActionSetsOwner* anim = static_cast<UnkAnimComponent_l17b598*>(animation)->owner->anim;
    if (!anim)
        return;
    void* entry = fn_7101176d34(reinterpret_cast<UnkStruct_7101176ea8*>(anim), reinterpret_cast<void*>(id));
    if (!entry)
        return;
    UnkAnimAction_l17b598* action = static_cast<UnkAnimAction_l17b598*>(entry);

    base::math::Vector3 sum(0.0f, 0.0f, 0.0f);
    s32 frame = 0;
    s32 samples = 0;
    while (frame <= action->lastFrame) {
        UnkMtx44_b46a2 mtx = {};
        mtx.m[15] = 1;
        mtx.m[10] = 1;
        mtx.m[5] = 1;
        mtx.m[0] = 1;
        fn_7101179878(anim, entry, 0, key, static_cast<f32>(frame), &mtx, 2);
        const base::math::Vector3 position(mtx.m[3], mtx.m[7], mtx.m[11]);
        ++samples;
        const base::math::Vector3 turned = fn_710007a320(&position, 1.5707964f);
        sum.x += turned.x;
        sum.y += turned.y;
        sum.z += turned.z;
        ++frame;
    }
    const f32 count = static_cast<f32>(samples);
    out->x = sum.x / count;
    out->y = sum.y / count;
    out->z = sum.z / count;
}
