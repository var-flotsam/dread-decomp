// CSluggerSpitAttack's unit: runs the aim query fn_71006c1c04 and, when it succeeds or no aim is held
// yet, keeps its answer (the track, three points and three angles).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CSluggerSpitAttack.h"
#include "game/UnkRefBlock_71006c1c04.h"
#include "game/UnkXformNode.h"
#include "types.h"

struct UnkSluggerSpitAttack_b46a2;

struct UnkSluggerAim_l6c0e38 {
    u8 pad_0x0[0x5c];
    base::math::Vector3 field_0x5c;
    base::math::Vector3 field_0x68;
    base::math::Vector3 field_0x74;
    bool field_0x80;
    u8 pad_0x81[7];
    UnkRefBlock_71006c1c04 field_0x88;
    f32 field_0xd0;
    u8 pad_0xd4[4];
    f32 field_0xd8;
    f32 field_0xdc;
};

void fn_71006c0e38(UnkSluggerSpitAttack_b46a2* attack, bool mode, base::math::Vector3* angles) {
    auto* self = reinterpret_cast<UnkSluggerAim_l6c0e38*>(attack);
    bool ok = false;
    UnkRefBlock_71006c1c04 track;
    base::math::Vector3 p0(0.0f, 0.0f, 0.0f);
    base::math::Vector3 p1(0.0f, 0.0f, 0.0f);
    f32 f0, f1;
    base::math::Vector3 p2(0.0f, 0.0f, 0.0f);
    f32 f2;
    fn_71006c1c04(self, mode, angles, &ok, reinterpret_cast<UnkSluggerAimTrack_l6c0e38*>(&track), &p0, &p1, &f0,
                  &f1, &p2, &f2, true);
    if (ok || !self->field_0x80) {
        self->field_0x80 = ok;
        self->field_0x88 = track;
        self->field_0x5c = p0;
        self->field_0x68 = p1;
        self->field_0xd8 = f0;
        self->field_0xdc = f1;
        self->field_0x74 = p2;
        self->field_0xd0 = f2;
    }
}
