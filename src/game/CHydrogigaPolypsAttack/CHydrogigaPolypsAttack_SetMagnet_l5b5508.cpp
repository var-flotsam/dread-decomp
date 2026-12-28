// CHydrogigaPolypsAttack unit: finds the main camera-kind entity by the "magnetsurface_hydrogiga" id and
// switches its magnet surface on or off.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/CHydrogigaPolypsAttack.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "types.h"

struct UnkMagnetSurface_ovb0137;
void fn_7100924684(UnkMagnetSurface_ovb0137* self, bool on);

void fn_71005b5508(void*, bool on) {
    static base::global::CStrId s_name("magnetsurface_hydrogiga", true);
    UnkGameManager* manager = g_unk_7101d47310;
    u32 flags_value = g_unk_71727bebb8;
    u64 key = s_name.data->Key();
    alignas(8) u32 flags = flags_value;
    if (UnkWeakTarget* entity = fn_7100debbc8(manager, &key, &flags))
        fn_7100924684(reinterpret_cast<UnkMagnetSurface_ovb0137*>(fn_71005b6320(entity)), on);
}
