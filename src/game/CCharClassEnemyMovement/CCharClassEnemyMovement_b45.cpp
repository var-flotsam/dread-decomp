// CCharClassEnemyMovement's unit (tools/tu_map.py): the new angular speed of the
// CCharClassOverrideAngularSpeedTrack the actor's animation (+0x220) plays, else the movement's own
// value at +0x6c.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkClassGetters.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "reflected/CCharClassOverrideAngularSpeedTrack.h"
#include "types.h"

struct UnkEnemyMovement_b45a2 {
    u8 pad_0x0[0x6c];
    f32 fAngularSpeed;
};

f32 CCharClassEnemyMovement_GetAngularSpeed(UnkEnemyMovement_b45a2* self, UnkActor* actor) {
    if (actor->field_0x220) {
        UnkTrackQuery query = {fn_7100c43508(), nullptr, -1.0f};
        fn_710117b08c(static_cast<UnkAnimationComponent*>(actor->field_0x220), &query);
        if (query.result)
            return static_cast<CCharClassOverrideAngularSpeedTrack*>(query.result)->fNewAngSpeed;
    }
    return self->fAngularSpeed;
}
