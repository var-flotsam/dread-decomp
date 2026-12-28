// CObsydomithonAIComponent's unit: when its effect path is set, gathers up to eight points from the
// component and spawns the effect, looping and reversed, at each of them.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/UnkZeroVector3.h"
#include "base/math/Vector3.h"
#include "game/CAutclastChargeAttack.h"
#include "game/UnkFxObjectVtable_ovb0041.h"
#include "game/UnkFxObject_ovb0041.h"
#include "game/UnkModelManager.h"
#include "game/UnkSwitchObject.h"
#include "game/UnkTU134.h"
#include "game/UnkTU2739.h"
#include "types.h"

struct UnkObsydomithonAI_l62eb20;

struct UnkFxPoint_l62eb20 {
    base::math::Vector3 position;
    u8 pad_0xc[0xc];
};

struct UnkFxPoints_l62eb20 {
    u32 count;
    UnkFxPoint_l62eb20 points[8];

    UnkFxPoints_l62eb20() : count(0) {}
    // The end is reckoned in bytes from the first point.
    u64 byte_size() const { return count * sizeof(UnkFxPoint_l62eb20); }
    const UnkFxPoint_l62eb20* begin() const { return points; }
    const UnkFxPoint_l62eb20* end() const {
        return reinterpret_cast<const UnkFxPoint_l62eb20*>(reinterpret_cast<u64>(points) + byte_size());
    }
};

bool fn_710062ece4(UnkObsydomithonAI_l62eb20* self, UnkFxPoints_l62eb20* out);

__attribute__((visibility("hidden"))) extern base::UnkStrIdMemberOf<g_file_path_pool> g_unk_71726f9448;

static inline UnkModelManager* ModelManager() {
    if (!g_unk_71726b0cd8) {
        UnkModelManager* m = static_cast<UnkModelManager*>(AllocateObject(0x1e8, 0x3f));
        fn_71011a870c(m);
        g_unk_71726b0cd8 = m;
    }
    return g_unk_71726b0cd8;
}

void fn_710062eb20(UnkObsydomithonAI_l62eb20* self) {
    if (g_unk_71726f9448.data == &g_file_path_pool->empty)
        return;
    UnkFxPoints_l62eb20 list;
    if (!fn_710062ece4(self, &list))
        return;
    for (const UnkFxPoint_l62eb20* it = list.begin(); it != list.end(); ++it) {
        base::math::Vector3 at = it->position;
        UnkModelManager* manager = ModelManager();
        base::math::Vector3 position = at;
        base::math::CVector3D rotation = g_unk_710164779c;
        base::math::Vector3 scale(1.0f, 1.0f, 1.0f);
        UnkFxObject_ovb0041* fx = fn_71003b7db0(manager, &g_unk_71726f9448, false, true);
        if (fx) {
            fx->vtable->set_position(fx, &position);
            fx->vtable->set_rotation(fx, reinterpret_cast<const base::math::Vector3*>(&rotation));
            fx->vtable->set_scale(fx, &scale);
            fn_7100146dac(reinterpret_cast<UnkSwitchObject*>(fx), true);
            fx->vtable->set_loop(fx, true);
            fx->vtable->set_speed(fx, -1.0f);
            fn_71011a9bb4(manager, fx);
        }
    }
}
