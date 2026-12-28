// CFXComponent's unit: switches on or off the effects of the named group whose material matches the
// current one; when the message asks for it, also releases the group's effects and erases the group.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/CCollisionMaterialCacheComponent.h"
#include "game/CFXComponent.h"
#include "game/UnkSwitchObject.h"
#include "game/UnkTU1428.h"
#include "types.h"

using base::global::StringPoolEntry;

struct UnkFXSwitchEffect {
    void** vtable;
    u8 pad_0x8[3];
    u8 kind;  // 0xb
};

struct UnkFXSwitchName {
    u8 pad_0x0[0x30];
    u64 hash;
};

struct UnkFXSwitchEntry {
    UnkFXSwitchEffect* effect;
    u8 pad_0x8[0x18];
};

struct UnkFXSwitchEffects {
    UnkFXSwitchEntry* values;
    UnkFXSwitchName** names;
    u32 count;

    UnkFXSwitchEntry* End() { return &values[count]; }
    UnkFXSwitchEntry* Find(u64 hash) {
        for (u64 i = 0; i < count; ++i)
            if (names[i]->hash == hash)
                return &values[i];
        return End();
    }
    UnkFXSwitchEntry* Get(u64 hash) {
        UnkFXSwitchEntry* p = Find(hash);
        return p == End() ? nullptr : p;
    }
};

// One part of a group: the material it is for and the name of the effect it refers to.
struct UnkFXSwitchItem {
    u32 material;
    UnkFXSwitchName* name;
};

struct UnkFXSwitchGroup {
    UnkFXSwitchItem* items;
    u32 count;
    u8 pad_0xc[0x1c];
};

struct UnkFXSwitchGroups {
    UnkFXSwitchGroup* values;
    StringPoolEntry** keys;
    u32 count;

    UnkFXSwitchGroup* End() { return &values[count]; }
    UnkFXSwitchGroup* Find(StringPoolEntry* const& key) {
        for (u64 i = 0; i < count; ++i)
            if (keys[i] == key)
                return &values[i];
        return End();
    }
    UnkFXSwitchGroup* Get(StringPoolEntry* const& key) {
        UnkFXSwitchGroup* p = Find(key);
        return p == End() ? nullptr : p;
    }
};

struct UnkFXSwitchComponent {
    u8 pad_0x0[0x30];
    UnkEventOwner_m_ovb0137* owner;  // 0x30
    u8 pad_0x38[0x18];
    UnkFXSwitchEffects effects;  // 0x50
    u8 pad_0x68[0x10];
    UnkFXSwitchGroups groups;  // 0x78
};

struct UnkFXSwitchMessage {
    u8 pad_0x0[0x10];
    StringPoolEntry* id;  // 0x10
    bool enable;          // 0x18
    u8 pad_0x19;
    bool release;  // 0x1a
};

void fn_7101155a74(UnkFXSwitchComponent* self, UnkFXSwitchMessage* msg) {
    UnkFXSwitchGroup* group = self->groups.Get(msg->id);
    void* source = fn_710094c9ac(self->owner);
    if (!group || !source)
        return;
    bool release = msg->release;
    u32 material = fn_7100798e88();
    UnkFXSwitchItem* end = group->items + group->count;
    for (UnkFXSwitchItem* item = group->items; item != end; ++item) {
        UnkFXSwitchEntry* entry = self->effects.Get(item->name->hash);
        UnkFXSwitchEffect* effect = entry ? entry->effect : nullptr;
        if (!effect || effect->kind != 6)
            continue;
        if (material == item->material) {
            fn_7100146e60(reinterpret_cast<UnkSwitchObject*>(effect), msg->enable);
            if (!release)
                return;
        }
        if (release)
            fn_710115596c(reinterpret_cast<UnkRinkaControl_ruc*>(self), effect);
    }
    if (release)
        fn_7101156c6c(reinterpret_cast<char*>(&self->groups), self->groups.Find(msg->id));
}
