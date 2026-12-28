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

// A vector handed to the spawn helpers by value.
struct UnkPlacementVector : base::math::CVector3D {
    UnkPlacementVector(const base::math::CVector3D& v) : base::math::CVector3D(v) {}
    ~UnkPlacementVector() {}
};

static inline UnkModelManager* ModelManager() {
    if (!g_unk_71726b0cd8) {
        UnkModelManager* m = static_cast<UnkModelManager*>(AllocateObject(0x1e8, 0x3f));
        fn_71011a870c(m);
        g_unk_71726b0cd8 = m;
    }
    return g_unk_71726b0cd8;
}

static inline void Place(UnkFxObject_ovb0041* fx, const base::math::CVector3D& position,
                         const base::math::CVector3D& rotation, const base::math::CVector3D& scale) {
    fx->vtable->set_position(fx, reinterpret_cast<const base::math::Vector3*>(&position));
    fx->vtable->set_rotation(fx, reinterpret_cast<const base::math::Vector3*>(&rotation));
    fx->vtable->set_scale(fx, reinterpret_cast<const base::math::Vector3*>(&scale));
}

static inline void Start(UnkModelManager* manager, UnkFxObject_ovb0041* fx) {
    fx->vtable->set_loop(fx, true);
    fx->vtable->set_speed(fx, -1.0f);
    fn_71011a9bb4(manager, fx);
}

static inline void PlayModel(UnkModelManager* manager, const base::global::CFilePathStrId& path,
                             UnkPlacementVector position, UnkPlacementVector rotation,
                             UnkPlacementVector scale) {
    if (UnkFxObject_ovb0041* fx = static_cast<UnkFxObject_ovb0041*>(fn_71003b7db0(manager, &path, false, true))) {
        Place(fx, position, rotation, scale);
        fn_7100146dac(reinterpret_cast<UnkSwitchObject*>(fx), true);
        Start(manager, fx);
    }
}

static inline void PlayOverlay(UnkModelManager* manager, const base::global::CFilePathStrId& path,
                               UnkPlacementVector position, UnkPlacementVector rotation,
                               UnkPlacementVector scale) {
    if (UnkFxObject_ovb0041* fx = static_cast<UnkFxObject_ovb0041*>(fn_71010973c0(manager, &path, 0, 1))) {
        Place(fx, position, rotation, scale);
        fn_7100145818(reinterpret_cast<UnkOverlayModel*>(fx), true);
        Start(manager, fx);
    }
}

static inline void PlaySwitch(UnkModelManager* manager, const base::global::CFilePathStrId& path,
                              UnkPlacementVector position, UnkPlacementVector rotation,
                              UnkPlacementVector scale) {
    if (UnkFxObject_ovb0041* fx = static_cast<UnkFxObject_ovb0041*>(fn_7100846678(manager, &path, 0, 1))) {
        Place(fx, position, rotation, scale);
        fn_7100145e94(reinterpret_cast<UnkSwitchObject*>(fx), true);
        Start(manager, fx);
    }
}

s32 fn_710108ff30(lua_State* L) {
    s32 kind = 0;
    const char* name;
    base::math::CVector3D position;
    position.x = 0.0f;
    position.y = 0.0f;
    position.z = 0.0f;
    base::math::CVector3D rotation;
    rotation.x = 0.0f;
    rotation.y = 0.0f;
    rotation.z = 0.0f;
    if (fn_71010c0270(L, "isffffff", &kind, &name, &position.x, &position.y, &position.z, &rotation.x, &rotation.y,
                      &rotation.z)) {
        switch (kind) {
        case 0:
            PlayModel(ModelManager(), base::global::CFilePathStrId(name, true), position, rotation,
                      base::math::CVector3D{1.0f, 1.0f, 1.0f});
            break;
        case 4:
            PlayOverlay(ModelManager(), base::global::CFilePathStrId(name, true), position, rotation,
                        base::math::CVector3D{1.0f, 1.0f, 1.0f});
            break;
        case 3:
            PlaySwitch(ModelManager(), base::global::CFilePathStrId(name, true), position, rotation,
                       base::math::CVector3D{1.0f, 1.0f, 1.0f});
            break;
        }
    }
    return 0;
}
