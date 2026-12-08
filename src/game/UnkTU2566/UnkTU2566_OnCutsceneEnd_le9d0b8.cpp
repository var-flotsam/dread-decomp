// Unit 2566 (CMinimapManager): when an event finishes (flag set, progress at 1.0) and the game intro's
// flashback-end cutscene has been played, passes the event's id on to the map data.
// Names and layouts are placeholders.
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2566.h"
#include "game/UnkTU2730.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CStrId;

struct UnkMapEvent_le9d0b8 {
    CStrId id;          // 0x0
    f32 progress;       // 0x8
    bool finished;      // 0xc
};

bool fn_7100e9d0b8(UnkMapData* map, UnkMapEvent_le9d0b8* event) {
    if (event->finished && event->progress == 1.0f) {
        static CFilePathStrId s_intro("cutscenes/0001gameintro_flashbackend/0001gameintro_flashbackend.bmscu", true);
        u32 played;
        {
            void* manager = g_unk_7101d47330;
            CFilePathStrId path(s_intro);
            played = fn_710119882c(manager, &path);
        }
        if (played)
            fn_7100e9c43c(map, &event->id);
    }
    return false;
}
