// CChozoCommanderAuraScratchAttack's unit (tools/tu_map.py unit 645): whether the scratch may start. The
// base check must pass and no sentence sphere may be tracked; then a commander AI's target must be within
// reach unless its request is unset.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAttack.h"
#include "game/CChozoCommanderGroundAttack.h"
#include "game/CWeaponMovement.h"
#include "game/UnkActor.h"
#include "game/UnkSphereEntry.h"
#include "game/UnkSphereList.h"
#include "types.h"

using base::reflection::ReflectedObject;

struct UnkUnit665Object;
bool fn_7100453d84(const UnkUnit665Object* self);

struct UnkScratchCommanderAI_l427b24 : ReflectedObject {
    u8 pad_0x8[0x8];
    ReflectedObject* tunables;  // 0x10
    u8 pad_0x18[0x15ed0 - 0x18];
    bool flag;  // 0x15ed0
};
static_assert(__builtin_offsetof(UnkScratchCommanderAI_l427b24, flag) == 0x15ed0, "layout");

bool fn_71010fc478(UnkScratchCommanderAI_l427b24* ai, f32* out);

struct UnkScratchRequest_l427b24 {
    u8 pad_0x0[0x8];
    f32 field_0x8;
    f32 field_0xc;
};

template <const base::reflection::CClass* (*Getter)()>
static inline ReflectedObject* Cast(ReflectedObject* p) {
    return fn_710009d50c(p->refl_GetDynamicClass(), Getter()) ? p : nullptr;
}

// Whether no sentence sphere is among the tracked entries.
static inline bool NoSentenceSphere() {
    UnkSphereList* list = fn_7100ac73b0();
    bool none = true;
    if (list->count != 0) {
        UnkSphereEntry** it = list->data;
        UnkSphereEntry** end = it + list->count;
        do {
            UnkSphereEntry* entry = *it;
            ReflectedObject* object = entry ? entry->object : nullptr;
            ReflectedObject* sphere = object ? Cast<fn_710045b404>(object) : nullptr;
            if (sphere)
                none = false;
            ++it;
        } while (it != end);
    }
    return none;
}

bool fn_7100427b24(CAttack* self, UnkScratchRequest_l427b24* request) {
    if (!fn_710042bb38(reinterpret_cast<UnkHypersparkAttack3_ovb0023*>(self)) || !NoSentenceSphere())
        return false;
    ReflectedObject* object = static_cast<ReflectedObject*>(OwnerActor(self)->field_0x240);
    if (!object || !Cast<fn_710044e708>(object))
        return true;
    auto* ai = static_cast<UnkScratchCommanderAI_l427b24*>(object);
    if (!ai->tunables || !Cast<fn_710044d0c0>(ai->tunables))
        return true;
    if (!fn_7100453d84(reinterpret_cast<const UnkUnit665Object*>(ai)))
        return false;
    int in_reach = 1;
    if (fn_7100d7c990(OwnerActor(self))) {
        f32 value;
        fn_71010fc478(ai, &value);
        f32 distance = fabsf(OwnerActor(self)->field_0x44 - value);
        if (ai->flag || request->field_0x8 != -1.0f || request->field_0xc != -1.0f)
            in_reach = distance < 150.0f;
    }
    return in_reach;
}
