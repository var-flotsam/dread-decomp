// CFXComponent's unit: releases an effect the component holds: takes its entry out of the effect list at
// +0x50 (fn_7101157dbc), stops it, restores its saved visibility and hands it back to the model manager.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CFXComponent.h"
#include "base/global/CRntVector.h"
#include "game/UnkFXEffectEntry_l153c6c.h"
#include "game/UnkFXEffectList_l153c6c.h"
#include "game/UnkFXEffectVtable_l153c6c.h"
#include "game/UnkFXEffect_l153c6c.h"
#include "game/UnkModelManager.h"
#include "game/UnkTU2739.h"
#include "types.h"

struct UnkFXEffect_l153c6c;

struct UnkFXComponent_l153c6c {
    u8 pad_0x0[0x40];
    u32 field_0x40;
    u8 pad_0x44[0xc];
    UnkFXEffectList_l153c6c effects;  // 0x50
};

static inline UnkModelManager* ModelManager() {
    if (!g_unk_71726b0cd8) {
        UnkModelManager* m = static_cast<UnkModelManager*>(AllocateObject(0x1e8, 0x3f));
        fn_71011a870c(m);
        g_unk_71726b0cd8 = m;
    }
    return g_unk_71726b0cd8;
}

void fn_710115596c(UnkRinkaControl_ruc* control, void* object) {
    UnkFXComponent_l153c6c* self = reinterpret_cast<UnkFXComponent_l153c6c*>(control);
    UnkFXEffect_l153c6c* effect = static_cast<UnkFXEffect_l153c6c*>(object);
    UnkFXEffectList_l153c6c& effects = self->effects;
    if (UnkFXEffectEntry_l153c6c* entry = effects.Find(effect)) {
        void** keys = effects.keys;
        u32 slot = entry - effects.values;
        u64 index = effects.IndexOf(keys[slot]);
        if (index != effects.count)
            fn_7101157dbc(&effects, &effects.values[index]);
        effect->vtable->stop(effect);
        effect->vtable->set_visible(effect, entry->visible);
    }
    fn_71011a9bb4(ModelManager(), static_cast<UnkFxObject_ovb0041*>(object));
}
