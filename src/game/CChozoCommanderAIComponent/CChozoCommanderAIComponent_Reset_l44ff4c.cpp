// CChozoCommanderAIComponent unit (tools/tu_map.py): the component's reset. After the base reset, puts the
// component's own state back to its defaults (flags, the zero aim direction, no speed limit), then resets
// three of its attacks.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Vector3.h"
#include "game/CBossAIComponent.h"
#include "types.h"

using base::math::Vector3;

struct UnkKiStrikeAttack_l4365a8;
struct UnkHypersparkAttack_ovb0023;
struct UnkChargeAttack2_ovb0113;

void fn_71004365a8(UnkKiStrikeAttack_l4365a8* self);
void fn_710042dbfc(UnkHypersparkAttack_ovb0023* self);
void CChozoCommanderAirChargeAttack_ComputeTimelineMotionOffset(UnkChargeAttack2_ovb0113* self);

struct UnkChozoCommanderAI_l44ff4c {
    u8 pad_0x0[0x14a28];
    u8 ki_strike[0x2c0];   // 0x14a28
    u8 air_charge[0x1d8];  // 0x14ce8
    u8 hyperspark[0xe38];  // 0x14ec0
    u32 field_0x15cf8;
    u8 pad_0x15cfc[0x8];
    bool field_0x15d04;
    bool field_0x15d05;
    bool flags_0x15d06[0x13];
    u8 pad_0x15d19[0x19f];
    bool field_0x15eb8;
    bool field_0x15eb9;
    Vector3 field_0x15ebc;
    u8 pad_0x15ec8[0x8];
    bool field_0x15ed0;
    bool field_0x15ed1;
    Vector3 aim_dir;  // 0x15ed4
    f32 max_speed;    // 0x15ee0
    u8 pad_0x15ee4[0x1c];
    bool send_pending;  // 0x15f00
};
static_assert(__builtin_offsetof(UnkChozoCommanderAI_l44ff4c, field_0x15cf8) == 0x15cf8, "layout");
static_assert(__builtin_offsetof(UnkChozoCommanderAI_l44ff4c, field_0x15eb8) == 0x15eb8, "layout");
static_assert(__builtin_offsetof(UnkChozoCommanderAI_l44ff4c, aim_dir) == 0x15ed4, "layout");
static_assert(__builtin_offsetof(UnkChozoCommanderAI_l44ff4c, send_pending) == 0x15f00, "layout");

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_710044ff4c(UnkChozoCommanderAI_l44ff4c* self) {
    fn_71003ad278(reinterpret_cast<UnkObject_71003ad278*>(self));

    self->field_0x15cf8 = 0;
    self->field_0x15d04 = false;
    self->field_0x15d05 = true;
    self->field_0x15eb8 = false;
    self->field_0x15eb9 = false;
    self->field_0x15ebc = Vector3(0.0f, 0.0f, 0.0f);
    self->field_0x15ed0 = false;
    self->field_0x15ed1 = true;
    for (bool& flag : self->flags_0x15d06)
        flag = false;
    self->aim_dir = Vector3(0.0f, 0.0f, 0.0f);
    self->max_speed = __FLT_MAX__;
    self->send_pending = false;

    fn_71004365a8(reinterpret_cast<UnkKiStrikeAttack_l4365a8*>(self->ki_strike));
    fn_710042dbfc(reinterpret_cast<UnkHypersparkAttack_ovb0023*>(self->hyperspark));
    CChozoCommanderAirChargeAttack_ComputeTimelineMotionOffset(
        reinterpret_cast<UnkChargeAttack2_ovb0113*>(self->air_charge));
}
