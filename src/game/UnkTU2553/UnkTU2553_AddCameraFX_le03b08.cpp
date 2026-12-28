// Unit 2553 (CGameManager::CTunableGameManager): creates a camera effect by its reflected class name, names
// it, reads its properties from a bag and adds it to the game manager's effects by name.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/animation/CBlendSpaceResource.h"
#include "base/global/CRntDictionary.h"
#include "base/global/CStrId.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CGameObject.h"
#include "game/PropertyBag.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU83.h"
#include "reflected/CCameraFX.h"
#include "types.h"

using base::global::CStrId;

struct UnkCameraCtrl;

// A reflected type as the factory reads it: the object's size and its in-place constructor.
struct UnkFxType_le03b08 : base::reflection::ReflectedObject {
    u8 pad_0x8[0x10];
    u64 size;  // 0x18
    u8 pad_0x20[0x8];
    void (*construct)(void* object);  // 0x28
};

using UnkFxMap_le03b08 = base::global::CRntDictionary<CStrId, CCameraFX*>;

// The game manager's members this uses (game/UnkGameManager.h leaves them as padding).
struct UnkGameManagerFx_le03b08 {
    u8 pad_0x0[0x1a60];
    UnkFxMap_le03b08 effects;  // 0x1a60
};

// Looks up a reflected type by its name's 64-bit id.
static inline const UnkFxType_le03b08* FindType_le03b08(const char* name) {
    UnkVersionRegistry* registry = g_unk_7101d4c8d0;
    u64 id = StringCrc64(name, __builtin_strlen(name));
    return reinterpret_cast<const UnkFxType_le03b08*>(fn_71000a5118(registry, &id));
}

void fn_7100e03b08(UnkGameManager* manager, const char* name, const char* type_name, PropertyBag* bag) {
    auto* self = reinterpret_cast<UnkGameManagerFx_le03b08*>(manager);
    if (!name || !*name)
        return;
    const UnkFxType_le03b08* type = FindType_le03b08(type_name);
    if (!type)
        return;
    if (!fn_710009d50c(type->refl_GetDynamicClass(), fn_7100096100()))
        return;

    CCameraFX* fx = nullptr;
    if (fn_710009d50c(reinterpret_cast<const base::reflection::CType*>(type), CCameraFX::refl_GetClass()) &&
        type->construct) {
        void* object = GetDefaultAllocator()->Allocate(type->size, 8, 5);
        if (object)
            type->construct(object);
        fx = static_cast<CCameraFX*>(object);
    }
    {
        CStrId id(name, true);
        fx->sID = id;
    }
    fn_710104418c(reinterpret_cast<UnkCameraCtrl*>(fx), bag);
    self->effects.Insert(fx->sID, fx);
}
