// Unit 1703 (title screen of src/game/UnkUnit1703/UnkUnit1703_TitleLabels_b49.cpp): when the screen starts, a
// fade-in effect and the video's brightness are set (when the video manager is enabled), the delay is set
// to 0.4 and the three labels are told 0x8c.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "game/UnkGameManager.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2578.h"
#include "game/UnkTU2656.h"
#include "game/UnkTitleScreenA.h"
#include "game/UnkVec_710048a194.h"
#include "types.h"

using base::global::CStrId;

struct UnkVideoManager;

static inline UnkVideoManager* VideoManager() {
    UnkVideoManager* m = g_unk_7101d47320;
    if (!m) {
        m = static_cast<UnkVideoManager*>(AllocateObject(0x150, 0x3f));
        fn_7100ef3494(m);
        g_unk_7101d47320 = m;
    }
    return m;
}

struct UnkVideoManager_lb52c54 {
    u8 pad_0x0[0x11c];
    f32 brightness;  // 0x11c
};

static inline void SetLabel(UnkGuiDisplayObject* label, s32 value) {
    reinterpret_cast<void (*)(UnkGuiDisplayObject*, s32, bool)>((*reinterpret_cast<void***>(label))[0x78 / 8])(
        label, value, false);
}

void fn_7100b52c54(UnkTitleScreenA* self) {
    UnkGuiDisplayObject* version = fn_71011d94d4(static_cast<UnkGuiDisplayObjectContainer*>(self->root),
                                                 CStrId("VersionLabel", true));
    UnkGuiDisplayObject* press = fn_71011d94d4(static_cast<UnkGuiDisplayObjectContainer*>(self->root),
                                               CStrId("PressALabel", true));
    UnkGuiDisplayObject* nintendo = fn_71011d94d4(static_cast<UnkGuiDisplayObjectContainer*>(self->root),
                                                  CStrId("NintendoLabel", true));
    if (fn_7100f00778(VideoManager())) {
        void* fx = g_unk_7101d47310->field_0x1040;
        {
            UnkVec_710048a194 position;
            position.xy = 0;
            position.z = 0;
            fn_7101053850(fx, &position, 1, 0.3f, 1.0f);
        }
        {
            base::math::CVector3D color;
            color.x = 0.0f;
            color.y = 0.0f;
            color.z = 0.0f;
            fn_7101053c14(fx, 0.5f, 0.3f, &color, 1.0f);
        }
        reinterpret_cast<UnkVideoManager_lb52c54*>(VideoManager())->brightness = 1.0f;
    }
    self->delay = 0.4f;
    if (version)
        SetLabel(version, 0x8c);
    if (nintendo)
        SetLabel(nintendo, 0x8c);
    if (press)
        SetLabel(press, 0x8c);
}
