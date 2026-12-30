// CGoliathXBurstProjectionBombMovement's unit: creates the movement's two sets of 128 effect objects
// (+0x520 and +0x920) from the unit's two effect paths, puts each on render layer 0, scales it to half and
// switches it off.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "game/CAbilitySonar.h"
#include "game/UnkRenderManager.h"
#include "game/UnkSwitchObject.h"
#include "game/UnkTU134.h"
#include "game/UnkTU285.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::global::CFilePathStrId;

// The two effect paths the objects are created from.
__attribute__((visibility("hidden"))) extern CFilePathStrId g_unk_71726e5ce8[2];

// An effect object, held by address and copied whole.
struct UnkBombFxRef_l58a4c0 {
    UnkSwitchObject* object;
};

struct UnkGoliathXBombFx_l58a4c0 {
    u8 pad_0x0[0x520];
    UnkBombFxRef_l58a4c0 models_a[128];  // 0x520
    UnkBombFxRef_l58a4c0 models_b[128];  // 0x920
};

// Creates an object from `path` by the render manager's pool, puts it on layer 0 and keeps it in `slot`.
static inline void CreateOnLayer0(UnkBombFxRef_l58a4c0& slot, const CFilePathStrId* path) {
    UnkRenderManager* render = g_unk_7101d47300;
    UnkBombFxRef_l58a4c0 fx = {nullptr};
    fn_7100339d48(render->field_0x218, path, &fx.object, &g_empty_str_id);
    fn_7100219ae0(render, fx.object ? &fx.object->field_0x8 : nullptr, 0);
    slot = fx;
}

static inline void CreateHalfSizeOff(UnkBombFxRef_l58a4c0& slot, const CFilePathStrId* path) {
    UnkSwitchObject*& object = slot.object;
    CreateOnLayer0(slot, path);
    base::math::Vector3 scale(0.5f, 0.5f, 0.5f);
    fn_7100208fa4(reinterpret_cast<UnkXformNode*>(object->field_0x28), &scale);
    fn_7100146dac(object, false);
}

void fn_710058a4c0(UnkGoliathXBombFx_l58a4c0* self) {
    for (u32 i = 0; i < 128; ++i) {
        CreateHalfSizeOff(self->models_a[i], &g_unk_71726e5ce8[0]);
        CreateHalfSizeOff(self->models_b[i], &g_unk_71726e5ce8[1]);
    }
}
