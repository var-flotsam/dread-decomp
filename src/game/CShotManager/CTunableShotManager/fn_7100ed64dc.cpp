// CShotManager::CTunableShotManager unit: takes the first free effect slot, starts it for a type
// and variant at the given place and queues it on that type's explosion.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CExplosionGfx.h"
#include "game/CShotManager/UnkShotEffect_b0011.h"
#include "game/CShotManager/UnkShotManager.h"
#include "types.h"

struct UnkShotManager_ed64dc;

void fn_7100ddec68(UnkShotEffect_b0011* self, const void* a, const void* b);

void CShotManager_StartExplosionEffect(UnkShotManager_ed64dc* manager, const void* a, const void* b, u32, u32 type, u32, u32 variant) {
    auto* self = reinterpret_cast<UnkShotManager*>(manager);
    for (UnkShotEffect_b0011 *it = reinterpret_cast<UnkShotEffect_b0011*>(self->field_0x30.data),
                             *end = it + self->field_0x30.count; it != end; ++it) {
        if (it->state.live)
            continue;
        auto* explosion = static_cast<CExplosionGfx*>(self->field_0x240[type][variant]);
        fn_7100ddec50(it, 1, 1);
        fn_7100ddec68(it, a, b);
        it->state.variant = variant;
        it->state.type = type;
        it->state.field_0x20 = CExplosionGfx_GetMaxOfLengthAndRandomDelay(explosion);
        it->state.field_0x24 = 0;
        // The effect slot is the explosion's target (its position at +0xc).
        fn_7100de08f0(explosion, reinterpret_cast<UnkExplosionTarget*>(it));
        return;
    }
}
