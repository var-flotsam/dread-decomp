// CFXComponent's unit: switches the effects of a named group that are bound to the owner's current
// material on (attaching scene-bound ones to the owner's scene) or off (also those of the material it
// left), restarting them when asked.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/CCollisionMaterialCacheComponent.h"
#include "game/UnkFXObject_71011a9c2c.h"
#include "game/UnkFXPairArrays_7101155de0.h"
#include "game/UnkTU132.h"
#include "game/UnkTU1428.h"
#include "types.h"

using base::global::StringPoolEntry;

struct UnkEventOwner_m_ovb0137;

struct UnkFXGroupName {
    u8 pad_0x0[0x30];
    u64 hash;  // 0x30
};

struct UnkFXGroupEntry {
    UnkFXObject_71011a9c2c* effect;
    u8 pad_0x8[0x18];
};

struct UnkFXGroupEffects {
    UnkFXGroupEntry* values;
    UnkFXGroupName** names;
    u32 count;

    UnkFXGroupEntry* End() { return &values[count]; }
    UnkFXGroupEntry* Find(u64 hash) {
        for (u64 i = 0; i < count; ++i)
            if (names[i]->hash == hash)
                return &values[i];
        return End();
    }
    UnkFXGroupEntry* Get(u64 hash) {
        UnkFXGroupEntry* p = Find(hash);
        return p == End() ? nullptr : p;
    }
};

struct UnkFXGroupScene {
    u8 pad_0x0[0x50];
    void* scene;  // 0x50
};

struct UnkFXGroupOwner {
    u8 pad_0x0[0x228];
    UnkFXGroupScene* field_0x228;
};

struct UnkFXGroupComponent {
    u8 pad_0x0[0x30];
    UnkFXGroupOwner* owner;  // 0x30
    u8 pad_0x38[0x18];
    UnkFXGroupEffects effects;  // 0x50
    u8 pad_0x68[0x10];
    UnkFXPairArrays_7101155de0 groups;  // 0x78
};

struct UnkFXGroupMessage {
    u8 pad_0x0[0x10];
    StringPoolEntry* group;  // 0x10
    u8 on;  // 0x18
    u8 restart;  // 0x19
};

static inline UnkFXObject_71011a9c2c* EffectNamed(UnkFXGroupComponent* self, StringPoolEntry* name) {
    UnkFXGroupEntry* entry = self->effects.Get(name->Key());
    return entry ? entry->effect : nullptr;
}

struct UnkFXComponent_b0052;

void fn_71011553d0(UnkFXComponent_b0052* component, UnkFXGroupMessage* msg) {
    UnkFXGroupComponent* self = reinterpret_cast<UnkFXGroupComponent*>(component);
    UnkFXPairArray_7101155de0* group = self->groups.Get(msg->group);
    void* source = fn_710094c9ac(reinterpret_cast<UnkEventOwner_m_ovb0137*>(self->owner));
    if (!group || !source)
        return;
    u8 on = msg->on;
    u8 restart = msg->restart;
    u32 entered = fn_7100798e88();
    if (on) {
        // Each pair: an effect name bound to a material id.
        for (UnkFXPair_7101155de0& b : *group) {
            if (b.field_0x0 != entered)
                continue;
            UnkFXObject_71011a9c2c* effect = EffectNamed(self, b.id);
            if (!effect)
                continue;
            if (effect->TopByte() == 4 && !effect->field_0x119) {
                if (void* scene = self->owner->field_0x228->scene)
                    fn_71001457fc(effect, scene, 1);
            }
            effect->vtable->vf_0x40(effect, true);
            if (restart)
                effect->vtable->vf_0x118(effect);
        }
    } else {
        u32 left = fn_7100798e90(source);
        for (UnkFXPair_7101155de0& b : *group) {
            if (b.field_0x0 != entered && b.field_0x0 != left)
                continue;
            UnkFXObject_71011a9c2c* effect = EffectNamed(self, b.id);
            if (!effect)
                continue;
            if (effect->TopByte() == 4 && effect->field_0x119) {
                if (void* scene = self->owner->field_0x228->scene)
                    fn_710014580c(effect, scene);
            }
            effect->vtable->vf_0x40(effect, false);
            if (restart)
                effect->vtable->vf_0x118(effect);
        }
    }
}
