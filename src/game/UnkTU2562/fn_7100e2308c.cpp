// Dropped-item manager (unit 2562, hint CLogicDroppedItemManager::CTunableDroppableBillboard): registers
// a ten-key billboard record with the billboard manager (fn_7100e1cfec): zero offsets and a scale that
// swells over half a sine wave.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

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

void fn_7100e2308c() {
    // The record fn_7100e1cfec copies in, one value per key in each array.
    UnkBillboardArraysRecord record;
    record.flags.Reserve(10);
    record.offsets.Reserve(10);
    record.scales.Reserve(10);
    record.id = g_unk_71727c1080;
    record.field_0x8 = true;
    for (u32 i = 0; i < 10; ++i) {
        f32 t = i / 10.0f;
        *reinterpret_cast<base::math::Vector3*>(fn_71000cc374(&record.offsets, i)) = base::math::Vector3(0.0f, 0.0f, 0.0f);
        record.flags.GrowAt(i) = 0;
        record.scales.GrowAt(i) = sinf(t * 3.14159265f) * 0.1f + 1.0f;
        record.alphas.GrowAt(i) = 1.0f;
    }
    fn_7100e1cfec(Singleton(), &g_unk_71727c1088[3], reinterpret_cast<UnkRecord_b218*>(&record));
}
