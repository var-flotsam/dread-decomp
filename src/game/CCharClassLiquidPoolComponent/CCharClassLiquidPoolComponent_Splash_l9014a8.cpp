// CCharClassLiquidPoolComponent's unit (tools/tu_map.py unit 1394): fn_71009014a8 spawns the splash effect at a
// position, one of two effects picked by the pool's kind (vf_0x258: 1 or 2), through the model manager.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "game/CAutclastChargeAttack.h"
#include "game/CCharClassLiquidPoolComponent.h"
#include "game/UnkFxObjectVtable_ovb0041.h"
#include "game/UnkFxObject_ovb0041.h"
#include "game/UnkGameManager.h"
#include "game/UnkModelManager.h"
#include "game/UnkSwitchObject.h"
#include "game/UnkTU134.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2739.h"
#include "types.h"

extern const u8 g_unk_71727341c0[] __attribute__((visibility("hidden")));  // the kind-1 effect's path id
extern const u8 g_unk_71727341e8[] __attribute__((visibility("hidden")));  // the kind-2 effect's path id

struct UnkLiquidPoolFx_ovb0075 {
    u8 pad_0x0[0x10];
    void* field_0x10;
};

struct UnkLiquidPoolEnter_ovb0075 {
    void** vtable;
    u8 pad_0x8[0x9b0];
    s32 field_0x9b8;
    u8 pad_0x9bc[0x24c];
    u32 field_0xc08;
    u8 pad_0xc0c[0x7c];
    UnkLiquidPoolFx_ovb0075* fx;  // 0xc88

    base::math::Vector3 vf_0x178() { return reinterpret_cast<base::math::Vector3 (*)(UnkLiquidPoolEnter_ovb0075*)>(vtable[0x178 / 8])(this); }
    base::math::Vector3 vf_0x180() { return reinterpret_cast<base::math::Vector3 (*)(UnkLiquidPoolEnter_ovb0075*)>(vtable[0x180 / 8])(this); }
    s32 vf_0x258() { return reinterpret_cast<s32 (*)(UnkLiquidPoolEnter_ovb0075*)>(vtable[0x258 / 8])(this); }

    f32 SurfaceY() { return vf_0x180().y + vf_0x178().y * 0.5f; }
    inline void SetRatio(const f32* height, u32 a, bool b);
};

static inline UnkModelManager* ModelManager() {
    if (!g_unk_71726b0cd8) {
        UnkModelManager* m = static_cast<UnkModelManager*>(AllocateObject(0x1e8, 0x3f));
        fn_71011a870c(m);
        g_unk_71726b0cd8 = m;
    }
    return g_unk_71726b0cd8;
}

// The loader's last flag arrives as a 2 here, so it is called with its flags unmasked.
static inline UnkFxObject_ovb0041* LoadFx(UnkModelManager* manager, const void* path, u32 a, u32 b) {
    return reinterpret_cast<UnkFxObject_ovb0041* (*)(UnkModelManager*, const void*, u32, u32)>(fn_71003b7db0)(
        manager, path, a, b);
}

// Plays an effect once at the given placement.
static inline void PlayFx(UnkModelManager* manager, const void* path, base::math::Vector3 position,
                          base::math::Vector3 rotation, base::math::Vector3 scale) {
    if (UnkFxObject_ovb0041* fx = LoadFx(manager, path, 0, 2)) {
        fx->vtable->set_position(fx, &position);
        fx->vtable->set_rotation(fx, &rotation);
        fx->vtable->set_scale(fx, &scale);
        fn_7100146dac(reinterpret_cast<UnkSwitchObject*>(fx), true);
        fx->vtable->set_loop(fx, false);
        fx->vtable->set_speed(fx, 1.0f);
        fn_71011a9bb4(manager, fx);
    }
}

void fn_71009014a8(UnkLiquidPoolEnter_ovb0075* self, base::math::Vector3 pos) {
    fn_7100dec788(g_unk_7101d47310);
    switch (self->vf_0x258()) {
    case 1:
        PlayFx(ModelManager(), g_unk_71727341c0, pos, base::math::Vector3(0.0f, 0.0f, 0.0f),
               base::math::Vector3(1.0f, 1.0f, 1.0f));
        break;
    case 2:
        PlayFx(ModelManager(), g_unk_71727341e8, pos, base::math::Vector3(0.0f, 0.0f, 0.0f),
               base::math::Vector3(1.0f, 1.0f, 1.0f));
        break;
    }
}
