// CCharClassWaterPoolComponent (unit 1396): for every 0x48-byte entry whose level is set and not above the
// pool's level, resolves the entry's lazy handle and passes what it names to fn_71007e66bc.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CCharClassLiquidPoolComponent.h"
#include "game/CCharClassSteamJetComponent.h"
#include "game/CFloatingPropActingComponent.h"
#include "game/UnkWaterPool.h"

struct UnkWaterTarget;

struct UnkWaterLevelPool;

static inline bool Near(f32 a, f32 b, f32 epsilon) {
    return a - epsilon <= b && b <= a + epsilon;
}

void fn_71009088dc(UnkWaterLevelPool* pool) {
    UnkWaterPool* self = reinterpret_cast<UnkWaterPool*>(pool);
    for (u32 i = 0; i < self->entries.count; ++i) {
        if (Near(self->entries.data[i].field_0x40, -1.0f, 0.001f))  // the level is unset
            continue;
        f32 current = fn_7100902abc(self);
        if (!(current <= self->entries.GrowAt(i).field_0x40))
            continue;
        if (UnkWaterTarget* target = fn_710089a1b0(self->entries.GrowAt(i).set.Object()))
            fn_71007e66bc(target);
    }
}
