// CSubAreaManager's unit (tools/tu_map.py unit 2577): fn_7100eece10 reapplies the manager's mask to every
// sub-area, clears the environment manager's pending state, restarts the screen fade and steps on.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/reflection.h"
#include "game/UnkGameManager.h"
#include "game/UnkMask.h"
#include "game/UnkSubAreaMgr_b190.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2611.h"
#include "game/UnkTU2656.h"
#include "types.h"

struct UnkObj_7100e01680;
bool fn_7100e01d74(UnkObj_7100e01680* self);

struct UnkMaskMgr_leece10;

// A sub-area other than the current one (and the previous one while changing) takes the mask's settings.
static inline void ApplyMaskIfInactive(UnkSubAreaMgr_b190* self, UnkSubArea* rec) {
    if (rec != self->field_0x3f0 && (self->field_0x110 == 0 || rec != self->field_0x3f8))
        fn_7100fac120(rec, self->field_0x9d8, true, true, self->field_0x3f0, false);
}

void fn_7100eed068(UnkMaskMgr_leece10* self);

struct UnkEnvMgr_leece10 {
    u8 pad_0x0[0x4a4];
    u8 field_0x4a4;
    u8 field_0x4a5;
    u8 field_0x4a6;
    void* field_0x4a8;
    void* field_0x4b0;
    void* field_0x4b8;
};
static_assert(__builtin_offsetof(UnkEnvMgr_leece10, field_0x4a8) == 0x4a8, "layout");

static inline UnkEnvMgr_leece10* EnvManager() {
    if (!g_unk_7101d47368) {
        void* mgr = AllocateObject(0x4c8, 0x3f);
        fn_7100d8ced8(mgr);
        g_unk_7101d47368 = mgr;
    }
    return static_cast<UnkEnvMgr_leece10*>(g_unk_7101d47368);
}

void fn_7100eece10(UnkMaskMgr_leece10* mgr) {
    auto* self = reinterpret_cast<UnkSubAreaMgr_b190*>(mgr);
    if (self->field_0x860.count != 0) {
        for (UnkSubArea* rec = self->field_0x860.data; rec != self->field_0x860.data + self->field_0x860.count; ++rec) {
            ApplyMaskIfInactive(self, rec);
            fn_7100facf04(rec, self->field_0x9d8, true);
        }
    }

    UnkEnvMgr_leece10* env = EnvManager();
    env->field_0x4a4 = 0;
    env->field_0x4a5 = 0;
    env->field_0x4a6 = 0;
    env->field_0x4a8 = nullptr;
    env->field_0x4b0 = nullptr;
    env->field_0x4b8 = nullptr;

    bool flag = fn_7100e01d74(reinterpret_cast<UnkObj_7100e01680*>(g_unk_7101d47310));
    void* effects = g_unk_7101d47310->field_0x1040;
    if (flag) {
        base::math::Vector3 zero(0.0f, 0.0f, 0.0f);
        fn_7101053850(effects, reinterpret_cast<UnkVec_710048a194*>(&zero), 1, 0.0f, 1.0f);
    } else {
        base::math::CVector3D black;
        black.x = 0.0f;
        black.y = 0.0f;
        black.z = 0.0f;
        fn_7101053c14(effects, 0.033f, 1.0f, &black, 1.0f);
    }
    fn_7100eed068(mgr);
}
