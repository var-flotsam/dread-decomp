// Unit 2666 Lua binding: spawns an effect ("isffffff": kind, path, position, rotation) through the model
// manager. The kind picks the loader and the enable call.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/math/CVector.h"
#include "game/CAutclastChargeAttack.h"
#include "game/CHyperBeamGun.h"
#include "game/UnkFxObjectVtable_ovb0041.h"
#include "game/UnkFxObject_ovb0041.h"
#include "game/UnkModelManager.h"
#include "game/UnkSwitchObject.h"
#include "game/UnkTU132.h"
#include "game/UnkTU134.h"
#include "game/UnkTU2666.h"
#include "game/UnkTU2677.h"
#include "game/UnkTU2739.h"
#include "types.h"

static inline UnkModelManager* ModelManager() {
    if (!g_unk_71726b0cd8) {
        UnkModelManager* m = static_cast<UnkModelManager*>(AllocateObject(0x1e8, 0x3f));
        fn_71011a870c(m);
        g_unk_71726b0cd8 = m;
    }
    return g_unk_71726b0cd8;
}

static inline void Place(UnkFxObject_ovb0041* fx, base::math::Vector3 position, base::math::Vector3 rotation,
                         base::math::Vector3 scale) {
    fx->vtable->set_position(fx, &position);
    fx->vtable->set_rotation(fx, &rotation);
    fx->vtable->set_scale(fx, &scale);
}

s32 fn_710108ff30(lua_State* L) {
    s32 kind = 0;
    const char* name;
    base::math::Vector3 pos;
    base::math::Vector3 rot;
    if (fn_71010c0270(L, "isffffff", &kind, &name, &pos.x, &pos.y, &pos.z, &rot.x, &rot.y, &rot.z)) {
        base::global::CFilePathStrId path(name, true);
        UnkFxObject_ovb0041* fx = nullptr;
        UnkModelManager* manager;
        switch (kind) {
        case 0:
            manager = ModelManager();
            fx = static_cast<UnkFxObject_ovb0041*>(fn_71003b7db0(manager, &path, false, true));
            if (fx) {
                Place(fx, pos, rot, base::math::Vector3(1.0f, 1.0f, 1.0f));
                fn_7100146dac(reinterpret_cast<UnkSwitchObject*>(fx), true);
            }
            break;
        case 3:
            manager = ModelManager();
            fx = static_cast<UnkFxObject_ovb0041*>(fn_7100846678(manager, &path, 0, 1));
            if (fx) {
                Place(fx, pos, rot, base::math::Vector3(1.0f, 1.0f, 1.0f));
                fn_7100145e94(reinterpret_cast<UnkSwitchObject*>(fx), true);
            }
            break;
        case 4:
            manager = ModelManager();
            fx = static_cast<UnkFxObject_ovb0041*>(fn_71010973c0(manager, &path, 0, 1));
            if (fx) {
                Place(fx, pos, rot, base::math::Vector3(1.0f, 1.0f, 1.0f));
                fn_7100145818(reinterpret_cast<UnkOverlayModel*>(fx), true);
            }
            break;
        default:
            return 0;
        }
        if (fx) {
            fx->vtable->set_loop(fx, true);
            fx->vtable->set_speed(fx, -1.0f);
            fn_71011a9bb4(manager, fx);
        }
    }
    return 0;
}
