// Dropped-item manager (unit 2562, hint CLogicDroppedItemManager::CTunableDroppableBillboard): registers the
// drops' relax movement with the billboard manager (fn_7100e1cfec): one upward offset per animation frame,
// following a full sine wave scaled by the tunable's size.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/global/CRntVector.h"
#include "game/CDizzeanSwarmControllerComponent.h"
#include "game/CLogicDroppedItemManager/CTunableDroppableBillboard.h"
#include "game/UnkBillboardRecord.h"
#include "game/UnkDroppableTunable.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2560.h"
#include "game/UnkTU2561.h"
#include "game/UnkTU83.h"
#include "game/UnkXformNode.h"
#include "types.h"

struct UnkRecord_b218;

static inline void* Singleton() {
    void* p = g_unk_71726da048;
    if (!p) {
        p = AllocateObject(0xe0, 0x3f);
        fn_7100e1bca4(p);
        g_unk_71726da048 = p;
    }
    return p;
}

static inline base::math::Vector3 Scaled(const base::math::Vector3& v, f32 k) {
    return base::math::Vector3(v.x * k, v.y * k, v.z * k);
}

void fn_7100e22744() {
    // The record fn_7100e1cfec copies in, one value per key in each array.
    UnkBillboardArraysRecord record;
    u32 frames = g_tunable_droppable_billboard.iDropsRelaxMovementAnimationFrames;
    record.offsets.Reserve(frames);
    record.id = g_unk_71727c1080;
    record.field_0x8 = true;
    for (u32 i = 0; i < frames; ++i) {
        f32 wave = sinf((f32)i / (f32)frames * 6.2831855f);
        *reinterpret_cast<base::math::Vector3*>(fn_71000cc374(&record.offsets, i)) =
            Scaled(Scaled(base::math::Vector3(0.0f, 1.0f, 0.0f), wave), g_tunable_droppable_billboard.fDropsRelaxMovementSize);
    }
    fn_7100e1cfec(Singleton(), &g_unk_71727c1088[1], reinterpret_cast<UnkRecord_b218*>(&record));
}
