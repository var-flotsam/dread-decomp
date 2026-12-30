#pragma once

// CAnimatedCameraCtrl: functions and globals of this translation unit that other files use (tools/tu_map.py unit 2692,
// 0x71010e7f8c-0x71010ecae0). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct PropertyBag;
struct UnkCameraCtrl;
struct UnkShot_l06a9cc;
struct UnkAnimatedCamera_l0ea7cc;
namespace base::global {
class CFilePathStrId;
}

// Two words passed by address (a UnkBagPair's, src/game_s7/PropertyBagS7.h).
struct UnkCameraCallback {
    u64 object = 0;
    u64 function = 0;

    UnkCameraCallback() {}
    UnkCameraCallback(const UnkCameraCallback& other) {
        object = other.object;
        function = other.function;
    }
};

// Starts the controller from a property bag, for a shot or a file.
void fn_71010ea7cc(UnkAnimatedCamera_l0ea7cc* self, PropertyBag* params, void* source,
                   const base::global::CFilePathStrId* path, UnkShot_l06a9cc* shot, UnkCameraCallback on_start,
                   UnkCameraCallback on_end);
void fn_71010ea4fc(UnkCameraCtrl* ctrl);
extern void* g_unk_7101cb1550[];
