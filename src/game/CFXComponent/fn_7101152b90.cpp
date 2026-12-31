// In CFXComponent's unit (unit 2712 of tools/tu_map.py): the effect an owner keeps under a name's hash,
// from its parallel arrays at +0x50 (0x20-byte entries whose first word is the effect) and +0x58 (the
// names, whose hash is at +0x30 of the string), or null; and switching that effect on or off
// (fn_710114fe8c).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CFXComponent.h"
#include "game/UnkFXObject_71011a9c2c.h"
#include "game/UnkTU132.h"
#include "types.h"

struct UnkComponent;

struct UnkFXName {
    u8 pad_0x0[0x30];
    u64 hash;
};

struct UnkFXEntry_01152b90 {
    UnkComponent* effect;
    u8 pad_0x8[0x18];
};

struct UnkFXOwnerScene {
    u8 pad_0x0[0x50];
    void* scene;
};
struct UnkFXOwner {
    u8 pad_0x0[0x228];
    UnkFXOwnerScene* field_0x228;
};

struct UnkObject {
    u8 pad_0x0[0x30];
    UnkFXOwner* owner;  // 0x30
    u8 pad_0x38[0x18];
    UnkFXEntry_01152b90* values;  // 0x50
    UnkFXName** names;
    u32 count;

    UnkFXEntry_01152b90* End() { return &values[count]; }
    UnkFXEntry_01152b90* Find(u64 hash) {
        for (u64 i = 0; i < count; ++i)
            if (names[i]->hash == hash)
                return &values[i];
        return End();
    }
    UnkFXEntry_01152b90* Get(u64 hash) {
        UnkFXEntry_01152b90* p = Find(hash);
        return p == End() ? nullptr : p;
    }
};

UnkComponent* fn_7101152b90(UnkObject* self, u64 hash) {
    UnkFXEntry_01152b90* entry = self->Get(hash);
    return entry ? entry->effect : nullptr;
}

// ---- fn_710114fe8c: switching an effect on or off ----

// Switches `effect` on or off (attaching a scene-bound effect to the owner's scene when turning it on,
// detaching it when turning it off), and restarts it when `restart` is set. It reads the effect's kind
// (+0xb; 4 is attached to the scene) and whether it is on (+0x119), and calls its virtual setter (vf_0x40)
// and its restart (vf_0x118).
static inline void Switch(UnkObject* self, UnkFXObject_71011a9c2c* effect, bool on, bool restart) {
    if (effect->TopByte() == 4 && effect && (effect->field_0x119 != 0) != on) {
        void* scene = self->owner->field_0x228->scene;
        if (scene && on)
            fn_71001457fc(effect, scene, 1);
        else if (scene)
            fn_710014580c(effect, scene);
    }
    effect->vtable->vf_0x40(effect, on);
    if (restart)
        effect->vtable->vf_0x118(effect);
}

void fn_7101152c0c(UnkObject* self, void* effect, bool on, bool restart) {
    Switch(self, static_cast<UnkFXObject_71011a9c2c*>(effect), on, restart);
}

// Switches the effect `hash` names on or off (attaching a scene-bound effect to the owner's scene
// when turning it on, detaching it when turning it off), and restarts it when `restart` is set.
void fn_710114fe8c(UnkObject* self, u64 hash, bool on, bool restart) {
    if (UnkFXEntry_01152b90* entry = self->Get(hash))
        Switch(self, reinterpret_cast<UnkFXObject_71011a9c2c*>(entry->effect), on, restart);
}
