// CHydrogigaAIComponent's unit (tools/tu_map.py): looks up the zipline rail entity "zipline_rail_hydrogiga_000"
// in the game manager (fn_7100debbc8, flags g_unk_71727bebb8), sets its dead flag (fn_710091d5c0) and the
// flag of both parts' objects (+0x149a8, +0x149b0; fn_7100898434); turning the flag off also forces both
// objects' second flag on (fn_7100898498) and sets +0x149c0.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/CCharClassShootActivatorHidrogigaComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkHydrogigaAI_b0166.h"
#include "types.h"
#include "game/UnkTU2553.h"

using base::global::CStrId;

struct UnkWeakTarget;
struct UnkZiplineRail_A5_b65;
struct UnkHidrogigaActivator_ovb0036;
struct UnkShootActivatorHidrogiga_b47;
UnkZiplineRail_A5_b65* fn_71005c32d4(UnkWeakTarget* entity);
void CHydrogigaZiplineRailComponent_SetHydrogigaDead(UnkZiplineRail_A5_b65* self, bool dead);

struct UnkStrIdHashed_b0166 {
    u8 pad_0x0[0x30];
    u64 hash;
};

static inline void* ObjectOf(UnkHydrogigaPart_b0166* part) { return part ? part->object : nullptr; }

void fn_71005c3160(UnkHydrogigaAI_b0166* self, bool flag) {
    static CStrId s_rail("zipline_rail_hydrogiga_000", true);
    UnkGameManager* manager = g_unk_7101d47310;
    u32 flags_value = g_unk_71727bebb8;  // read before the key, stored after it
    u64 key = reinterpret_cast<UnkStrIdHashed_b0166*>(s_rail.data)->hash;
    alignas(8) u32 flags = flags_value;
    UnkWeakTarget* entity = fn_7100debbc8(manager, &key, &flags);
    CHydrogigaZiplineRailComponent_SetHydrogigaDead(fn_71005c32d4(entity), flag);
    fn_7100898434(static_cast<UnkHidrogigaActivator_ovb0036*>(ObjectOf(self->parts[0])), flag);
    fn_7100898434(static_cast<UnkHidrogigaActivator_ovb0036*>(ObjectOf(self->parts[1])), flag);
    if (!flag) {
        fn_7100898498(static_cast<UnkShootActivatorHidrogiga_b47*>(ObjectOf(self->parts[0])), true);
        fn_7100898498(static_cast<UnkShootActivatorHidrogiga_b47*>(ObjectOf(self->parts[1])), true);
        self->field_0x149c0 = true;
    }
}
