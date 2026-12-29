// CAIManager::CTunableAIManager's unit: resets the record fn_7100dac280 builds. It takes weak references
// to the camera holder's autofocus-aim and Metroid camera controllers (ids at +0x868 and +0x17e0 of
// the id table), and drops its other references.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CCameraComponent.h"
#include "game/UnkEmmyRegistry_b55.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::reflection::CClass;

struct UnkAIRecord_dac5cc;

// The holder's controller for the id table's `key` when it is of the class `get_class` returns.
static inline UnkWeakTarget* CameraCtrl(CCameraComponent* holder, base::global::CStrId UnkGameManagerIdTable::*key,
                                        const CClass* (*get_class)()) {
    UnkCameraCtrl* ctrl = fn_71010e389c(holder, &(GameManagerIdTable().*key));
    auto* object = reinterpret_cast<base::reflection::ReflectedObject*>(ctrl);
    return object->refl_GetDynamicClass() == get_class() ? reinterpret_cast<UnkWeakTarget*>(ctrl) : nullptr;
}

void fn_7100dac5cc(UnkAIRecord_dac5cc* record) {
    auto* self = reinterpret_cast<UnkEmmyRegistry_b55*>(record);
    CCameraComponent* holder = fn_7100defcec(g_unk_7101d47310);
    AssignRef(&self->field_0x48, GetWeakHandle(CameraCtrl(holder, &UnkGameManagerIdTable::field_0x868, fn_7100720464)));
    AssignRef(&self->field_0x50,
              GetWeakHandle(CameraCtrl(holder, &UnkGameManagerIdTable::field_0x17e0, fn_7100932fa4)));
    ResetRef(&self->field_0x118);
    self->field_0x120 = 0.0f;
    self->field_0x124 = false;
    ResetRef(&self->field_0x128);
    ResetRef(&self->field_0x130);
    self->field_0x138 = 0.0f;
}
