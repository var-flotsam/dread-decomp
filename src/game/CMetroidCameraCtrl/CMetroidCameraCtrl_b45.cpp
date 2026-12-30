// CMetroidCameraCtrl's unit (tools/tu_map.py unit 1424): the desired interpolation of the
// CCharClassTweakCameraDesiredInterpolationTrack the player's animation (+0x220) plays, else -1.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkClassGetters.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "reflected/CCharClassTweakCameraDesiredInterpolationTrack.h"
#include "types.h"

struct UnkPlayer;

f32 fn_71009359dc() {
    auto* player = reinterpret_cast<UnkActor*>(fn_7100dec788(g_unk_7101d47310));
    if (player) {
        UnkTrackQuery query = {fn_7100c56e7c(), nullptr, -1.0f};
        if (fn_710117b08c(static_cast<UnkAnimationComponent*>(player->field_0x220), &query))
            return static_cast<CCharClassTweakCameraDesiredInterpolationTrack*>(query.result)->fDesiredInterpolation;
    }
    return -1.0f;
}
