// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
#include "base/core/CBaseObject.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/CAbilityOpticCamouflage.h"
#include "base/reflection/CClass.h"
#include "game/UnkCameraCtrl.h"
#include "game/UnkTUProperty.h"

struct UnkOpticTunables_71003245a4 {
    u8 pad_0x0[0x40];
    f32 field_0x40;  // 0x40
    f32 field_0x44;  // 0x44
    f32 field_0x48;  // 0x48
    f32 field_0x4c;  // 0x4c
    f32 field_0x50;  // 0x50
    f32 field_0x54;  // 0x54
    f32 field_0x58;  // 0x58
};

// The tunable value for the class of the gun: one f32 per gun class, 0 for any other.
f32 fn_71003245a4(void* self, const UnkCameraCtrl* gun) {
    const UnkOpticTunables_71003245a4* tunables = reinterpret_cast<const UnkOpticTunables_71003245a4*>(&g_tunable_ability_optic_camouflage);
    const f32* value;
    if (fn_7100023d00(gun, fn_71008424e8())) {
        value = &tunables->field_0x48;
    } else if (fn_7100023d00(gun, fn_7100832034())) {
        value = &tunables->field_0x44;
    } else if (fn_7100023d00(gun, fn_710082f814())) {
        value = &tunables->field_0x40;
    } else if (fn_7100023d00(gun, fn_710084de80())) {
        value = &tunables->field_0x4c;
    } else if (fn_7100023d00(gun, fn_71008556fc())) {
        value = &tunables->field_0x58;
    } else if (fn_7100023d00(gun, fn_710084a264())) {
        value = &tunables->field_0x54;
    } else {
        bool isBombGun = fn_7100023d00(gun, fn_710082ff24());
        f32 bombValue = tunables->field_0x50;
        return isBombGun ? bombValue : 0.0f;
    }
    return *value;
}
