// CSwarmControllerComponent's unit: looks up a slot by key in the component's flat map, takes the entry it
// names, rolls a random chance against the entry's probability and, if the slot is free, returns it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CSwarmControllerComponent.h"
#include "types.h"

extern "C" int rand();

struct UnkSwarmSlot_l74e028 {
    u32 group;  // 0x0
    u32 index;  // 0x4
};

struct UnkSwarmKey_l74e028 {
    u32 lo;  // 0x0
    u32 hi;  // 0x4
};

struct UnkSwarmEntry_l74e028 {
    u8 pad_0x0[0x18];
    f32 chance;  // 0x18
};

struct UnkSwarmGroup_l74e028;

struct UnkSwarmGroupVt_l74e028 {
    void* pad_0x0[5];
    u32 (*GetCount)(UnkSwarmGroup_l74e028* self);                               // 0x28
    UnkSwarmEntry_l74e028* (*GetEntry)(UnkSwarmGroup_l74e028* self, u32 index);  // 0x30
};

struct UnkSwarmGroup_l74e028 {
    UnkSwarmGroupVt_l74e028* vt;
};

struct UnkSwarmController_l74e028;

struct UnkSwarmControllerVt_l74e028 {
    void* pad_0x0[0x35];
    UnkSwarmGroup_l74e028* (*GetGroup)(UnkSwarmController_l74e028* self, u32 id);  // 0x1a8
};

struct UnkSwarmController_l74e028 {
    UnkSwarmControllerVt_l74e028* vt;  // 0x0
    u8 pad_0x8[0xe8];
    UnkSwarmSlot_l74e028* values;  // 0xf0
    UnkSwarmKey_l74e028* keys;     // 0xf8
    u32 count;                     // 0x100
};

static inline UnkSwarmSlot_l74e028* Find(UnkSwarmController_l74e028* self, const UnkSwarmKey_l74e028& key) {
    const UnkSwarmKey_l74e028* keys = self->keys;
    for (u64 i = 0; i != self->count; ++i) {
        if (keys[i].hi == key.hi && keys[i].lo == key.lo) {
            return &self->values[i];
        }
    }
    return self->values + self->count;
}

static inline f32 RandomRange(f32 lo, f32 hi) {
    f32 r = (f32)((rand() & 0x7fff) * (1.0 / 32767.0));
    return r * (hi - lo) + lo;
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
bool fn_710074e028(UnkSwarmController_l74e028* self, const UnkSwarmKey_l74e028& key, UnkSwarmSlot_l74e028* out) {
    UnkSwarmSlot_l74e028* slot = Find(self, key);
    if (slot == self->values + self->count) {
        return false;
    }
    UnkSwarmEntry_l74e028* entry = nullptr;
    UnkSwarmGroup_l74e028* group = self->vt->GetGroup(self, slot->group);
    if (group != nullptr) {
        if (slot->index < group->vt->GetCount(group)) {
            entry = group->vt->GetEntry(group, slot->index);
        }
    }
    if (!(RandomRange(0.0f, 1.0f) < entry->chance)) {
        return false;
    }
    if (!fn_7100749ebc(self, slot)) {
        return false;
    }
    *out = *slot;
    return true;
}
