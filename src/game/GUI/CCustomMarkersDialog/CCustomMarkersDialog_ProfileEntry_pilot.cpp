// Looks up the entry for the current profile's id (+0x4a8 of the object at +0x10 of the slot at
// +0xd63f40 of the game manager's +0x2228): first by id (fn_7100ea6120), then, for a non-empty id, by
// id and the profile's index (fn_7100ea6164), and finally falls back to fn_7100ea61c4.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/UnkGameManager.h"
#include "types.h"

using base::global::CStrId;

struct UnkGuiDisplayObject;

struct UnkProfile {
    u8 pad_0x0[0x4a8];
    CStrId field_0x4a8;
    u32 field_0x4b0;
};

struct UnkProfileSlot {
    u8 pad_0x0[0x10];
    UnkProfile* field_0x10;
};

struct UnkProfileStore {
    u8 pad_0x0[0xd63f40];
    UnkProfileSlot* field_0xd63f40;
};

void* fn_7100ea6120(UnkProfileStore* self, const CStrId* id);
void* fn_7100ea6164(UnkProfileStore* self, const CStrId* id, u32 index);
void* CMinimapManager_FindEntryNearRectCentre(UnkProfileStore* self);

static inline UnkProfileStore* GetProfileStore(UnkGameManager* manager) {
    return static_cast<UnkProfileStore*>(manager->field_0x2228);
}

// Callers pass a display object, which is not read.
void* fn_7100afd628(UnkGuiDisplayObject*) {
    UnkProfileStore* store = GetProfileStore(g_unk_7101d47310);
    UnkProfileSlot* slot = store->field_0xd63f40;
    UnkProfile* profile = slot ? slot->field_0x10 : nullptr;
    CStrId id(profile->field_0x4a8);
    void* entry = fn_7100ea6120(store, &id);
    if (!entry && id.data != &g_string_pool->empty) {
        entry = fn_7100ea6164(store, &id, profile->field_0x4b0);
        if (!entry)
            entry = CMinimapManager_FindEntryNearRectCentre(store);
    }
    return entry;
}
