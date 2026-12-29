// CShotManager::CTunableShotManager unit: picks a free shot (else the live one with the largest
// travelled distance) and sets a value on it, marking it live.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CShotManager/UnkShotManager.h"
#include "types.h"

struct UnkShotManager_ed6448;

UnkShot* fn_7100ed6448(UnkShotManager_ed6448* manager, u32 value) {
    auto* self = reinterpret_cast<UnkShotManager*>(manager);
    UnkShot* best = nullptr;
    UnkShot* free = nullptr;
    f32 bestDist = -1.0f;
    for (UnkShot *it = self->field_0x8.data, *end = self->field_0x8.data + self->field_0x8.count; it != end; ++it) {
        if (!it->field_0x14a) {
            free = it;
            break;
        }
        f32 sx = it->field_0xac.x, sy = it->field_0xac.y, sz = it->field_0xac.z;
        f32 dx = it->field_0xd0.x - sx;
        f32 dy = it->field_0xd0.y - sy;
        f32 d = dx * dx + dy * dy;
        f32 dz = it->field_0xd0.z - sz;
        d += dz * dz;
        if (d > bestDist) {
            bestDist = d;
            best = it;
        }
    }
    UnkShot* shot = free ? free : best;
    if (shot) {
        shot->field_0x8 = value;
        shot->field_0x14a = true;
    }
    return shot;
}
