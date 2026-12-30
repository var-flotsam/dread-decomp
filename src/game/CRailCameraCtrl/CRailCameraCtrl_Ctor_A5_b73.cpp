// CRailCameraCtrl unit (tools/tu_map.py, unit 1497): the rail camera controller's constructor. It runs the shared
// camera-controller base constructor (fn_7100763ed4), sets the vtable (g_unk_7101a89a80), clears its own
// fields (-1 at +0x2a8) and sets three base fields.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CCameraBoundaryCtrl.h"
#include "game/CRailCameraCtrl.h"
#include "game/UnkRailCameraCtrl_A5_b73.h"
#include "types.h"

struct UnkStruct_7100763ed4;

void CRailCameraCtrl_Construct(UnkRailCameraCtrl_A5_b73* self) {
    fn_7100763ed4(reinterpret_cast<UnkStruct_7100763ed4*>(self));
    self->vtable = reinterpret_cast<char*>(g_unk_7101a89a80) + 0x10;
    self->field_0x2a0 = 0;
    self->field_0x2a8 = -1;
    self->field_0x2b0 = 0;
    self->field_0x2b8 = 0;
    self->field_0xa4 = 0;
    self->field_0x2c0 = 0;
    self->field_0x2c8 = 0;
    self->field_0x2d0 = 0;
    self->field_0x2d8 = 0;
    self->field_0x2e0 = 0;
    self->field_0x2e8 = 0;
    self->field_0x2f0 = 0;
    self->field_0x28 = 2;
    self->field_0x265 = true;
}
