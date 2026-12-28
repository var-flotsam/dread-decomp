// CSamusStandMovementState unit (tools/tu_map.py, unit 1470): fn_71009b5460 picks the id (a hash)
// of the animation to play from the movement (+0x38): with a positive speed (+0x7c) the moving one,
// unless the settings' +0x79 allows the alternative and fn_71009ea3e4 holds while fn_71009ea664
// doesn't; standing, one of two by the flag at +0x7e4. Always true.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkSamusSettings.h"
#include "game/UnkTU1501.h"
#include "types.h"

struct UnkSamusMove_b50a5 {
    u8 unk_0x0[0x7c];
    f32 speed;  // 0x7c
    u8 unk_0x80[0x764];
    bool field_0x7e4;
};

bool IsCapsuleSweepAheadInFacingDirectionClear(UnkSamusMove_b50a5* self);

struct UnkSamusStandState_b50a5 {
    u8 unk_0x0[0x38];
    UnkSamusMove_b50a5* movement;
};

typedef u64 UnkHashWord_b50a5;

bool fn_71009b5460(UnkSamusStandState_b50a5* self, UnkHashWord_b50a5* id) {
    f32 speed = self->movement->speed;
    if (speed > 0.0f) {
        *id = 0xbca4fe615b9507aeull;
        // fn_71009ea3e4 takes the movement in its unit's view.
        if (!reinterpret_cast<const bool*>(&g_tunable_samus_movement)[0x79] ||
            !fn_71009ea3e4(reinterpret_cast<UnkSamusMovement*>(self->movement)) ||
            IsCapsuleSweepAheadInFacingDirectionClear(self->movement))
            return true;
    } else if (self->movement->field_0x7e4) {
        *id = 0x861f06fd9f7439ffull;
        return true;
    }
    *id = 0x2cd1f90b8f722a39ull;
    return true;
}
