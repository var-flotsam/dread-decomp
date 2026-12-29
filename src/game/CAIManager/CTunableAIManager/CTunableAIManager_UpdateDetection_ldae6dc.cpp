// build-flags: debug-info
// CTunableAIManager unit: switches the "emmydetection" effect of the owner's effect component on or off:
// off for levels below 2 or the maximum, or when a listed object blocks it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCountedArray.h"
#include "base/global/CStrId.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CFXComponent.h"
#include "game/CGrabComponent.h"
#include "game/UnkTU39.h"
#include "types.h"

struct UnkListed_ldae6dc : base::reflection::ReflectedObject {
    u8 pad_0x8[0x27720 - 0x8];
    u8 field_0x27720;
    u8 pad_0x27721[0x29418 - 0x27721];
    u8 timer[0x29f26 - 0x29418];  // 0x29418
    u8 field_0x29f26;
};

struct UnkListedHolder_ldae6dc {
    u8 pad_0x0[0x10];
    base::reflection::ReflectedObject* object;  // 0x10
};

struct UnkDetectList_ldae6dc {
    u8 pad_0x0[0x8];
    base::UnkCountedArray<UnkListedHolder_ldae6dc*, 1> holders;  // 0x8
};

struct UnkDetectOwner_ldae6dc {
    u8 pad_0x0[0x260];
    void* field_0x260;
    u8 pad_0x268[0x18];
    UnkRinkaControl_ruc* effects;  // 0x280
};

static inline bool NoneBlocks(UnkDetectList_ldae6dc* list) {
    for (UnkListedHolder_ldae6dc* const& holder : list->holders) {
        if (holder && holder->object &&
            fn_710009d50c(holder->object->refl_GetDynamicClass(), fn_71004fa488()))
            return false;
        auto* object = holder ? static_cast<UnkListed_ldae6dc*>(holder->object) : nullptr;
        if ((fn_710002fb70(object->timer) || object->field_0x29f26) &&
            static_cast<UnkListed_ldae6dc*>(holder->object)->field_0x27720)
            return false;
    }
    return true;
}

void fn_7100dae6dc(UnkDetectList_ldae6dc* list, s32 level, UnkDetectOwner_ldae6dc* owner) {
    UnkRinkaControl_ruc* effects = owner->effects;
    if (!effects)
        return;
    bool on = false;
    if (level != 0x7fffffff && level >= 2 && owner->field_0x260 && !fn_710113d83c(owner->field_0x260))
        on = NoneBlocks(list);
    fn_710114ffb8(effects, StringCrc64("emmydetection", 13), on, false);
}
