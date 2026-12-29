// CFXComponent's unit: releases every effect of the named group the message names, then erases the
// group from the component.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/CFXComponent.h"
#include "game/UnkFXPairArrays_7101155de0.h"
#include "types.h"

using base::global::StringPoolEntry;

struct UnkFXName_l155de0 {
    u8 pad_0x0[0x30];
    u64 hash;
};

struct UnkFXEntry_l155de0 {
    void* effect;
    u8 pad_0x8[0x18];
};

struct UnkFXEffects_l155de0 {
    UnkFXEntry_l155de0* values;
    UnkFXName_l155de0** names;
    u32 count;

    UnkFXEntry_l155de0* End() { return &values[count]; }
    UnkFXEntry_l155de0* Find(u64 hash) {
        for (u64 i = 0; i < count; ++i)
            if (names[i]->hash == hash)
                return &values[i];
        return End();
    }
    UnkFXEntry_l155de0* Get(u64 hash) {
        UnkFXEntry_l155de0* p = Find(hash);
        return p == End() ? nullptr : p;
    }
};

struct UnkFXComponent_l155de0 {
    u8 pad_0x0[0x50];
    UnkFXEffects_l155de0 effects;  // 0x50
    u8 pad_0x68[0x10];
    UnkFXPairArrays_7101155de0 groups;  // 0x78
};

struct UnkFXMessage_l155de0 {
    u8 pad_0x0[0x10];
    StringPoolEntry* id;  // 0x10
};

void fn_7101155de0(UnkFXComponent_l155de0* self, UnkFXMessage_l155de0* msg) {
    UnkFXPairArray_7101155de0* group = self->groups.Get(msg->id);
    if (!group)
        return;
    // Each pair: a value and the name of the effect it refers to.
    UnkFXPair_7101155de0* end = group->pairs + group->count;
    for (UnkFXPair_7101155de0* pair = group->pairs; pair != end; ++pair) {
        UnkFXEntry_l155de0* entry = self->effects.Get(pair->id->Key());
        if (entry && entry->effect)
            fn_710115596c(reinterpret_cast<UnkRinkaControl_ruc*>(self), entry->effect);
    }
    fn_7101156c6c(reinterpret_cast<char*>(&self->groups), self->groups.Find(msg->id));
}
