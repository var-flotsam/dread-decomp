// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
#include "base/core/CBaseObject.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/CAbilityOpticCamouflage.h"
#include "base/reflection/CClass.h"
#include "game/UnkCameraCtrl.h"
#include "game/UnkTUProperty.h"

struct UnkOpticTunable_7100324470 {
    u8 pad_0x0[0x64];
    f32 field_0x64;  // 0x64
    f32 field_0x68;  // 0x68
    f32 field_0x6c;  // 0x6c
    f32 field_0x70;  // 0x70
    f32 field_0x74;  // 0x74
    f32 field_0x78;  // 0x78
    f32 field_0x7c;  // 0x7c
};

// The tunable value for the gun's class; 0 for a gun of none of the seven classes.
f32 fn_7100324470(void* self, UnkCameraCtrl* gun) {
    UnkOpticTunable_7100324470* tunable = reinterpret_cast<UnkOpticTunable_7100324470*>(&g_tunable_ability_optic_camouflage);
    f32 value;
    if (fn_7100023d00(gun, fn_71008424e8())) {
        value = tunable->field_0x6c;
    } else if (fn_7100023d00(gun, fn_7100832034())) {
        value = tunable->field_0x68;
    } else if (fn_7100023d00(gun, fn_710082f814())) {
        value = tunable->field_0x64;
    } else if (fn_7100023d00(gun, fn_710084de80())) {
        value = tunable->field_0x70;
    } else if (fn_7100023d00(gun, fn_71008556fc())) {
        value = tunable->field_0x7c;
    } else if (fn_7100023d00(gun, fn_710084a264())) {
        value = tunable->field_0x78;
    } else {
        bool isBomb = fn_7100023d00(gun, fn_710082ff24());
        f32 bomb = tunable->field_0x74;
        if (!isBomb)
            bomb = 0.0f;
        return bomb;
    }
    return value;
}
