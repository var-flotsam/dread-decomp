// Dropped-item manager (unit 2562, hint CLogicDroppedItemManager::CTunableDroppableBillboard): registers
// a twenty-key billboard record with the billboard manager (fn_7100e1cfec): zero offsets, a scale that
// grows from 1 to 2 and an alpha that falls from 1 to 0.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/CDizzeanSwarmControllerComponent.h"
#include "game/UnkBillboardRecord.h"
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

void fn_7100e237f4() {
    // The record fn_7100e1cfec copies in, one value per key in each array.
    UnkBillboardArraysRecord record;
    record.flags.Reserve(20);
    record.offsets.Reserve(20);
    record.scales.Reserve(20);
    record.alphas.Reserve(20);
    record.id = g_unk_71727c1080;
    record.field_0x8 = true;
    for (u32 i = 0; i < 20; ++i) {
        f32 t = i / 20.0f;
        *reinterpret_cast<base::math::Vector3*>(fn_71000cc374(&record.offsets, i)) = base::math::Vector3(0.0f, 0.0f, 0.0f);
        record.flags.GrowAt(i) = 0;
        record.scales.GrowAt(i) = t + 1.0f;
        record.alphas.GrowAt(i) = 1.0f - t;
    }
    fn_7100e1cfec(Singleton(), &g_unk_71727c1088[4], reinterpret_cast<UnkRecord_b218*>(&record));
}
