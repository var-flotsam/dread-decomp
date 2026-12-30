// Unit 2621 (the save system): runs the command that creates a save slot. Makes the slot's directory and, once that
// is written, gives the main menu's slot of that name a property bag (its id, its description and that it holds no
// valid data) and an empty entry.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCompared_0x30.h"
#include "base/UnkHashStream.h"
#include "base/UnkNoArg.h"
#include "base/file/nx/CDeviceNX.h"
#include "base/global/CRntFile.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "game/CGameManager/CTunableGameManager.h"
#include "game/PropertyBag.h"
#include "game/UnkBlock_7100fc41e4.h"
#include "game/UnkGameManager.h"
#include "game/UnkMainMenuSlots.h"
#include "game/UnkSaveCommand_b0235.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2621.h"
#include "game/UnkTU57.h"
#include "game/UnkTU83.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;

// The slot a command is about, as this command reads it.
struct UnkSaveProfile_lfc3cc0 {
    CRntString id;    // 0x0
    CRntString path;  // 0x30
    u8 pad_0x60[0x60];
    CRntString description;  // 0xc0
};

struct UnkStruct_0x28;

extern const char g_unk_710164784b;  // the path separator
u32 fn_710002f2b8();
void fn_7100e0552c(void* self, const void* other);
s32 fn_7100fc3cc0(UnkNoArg, UnkSaveCommand_b0235* command);

// `root` with `name` appended after a separator, unless it is empty.
static inline CRntString JoinPath(const CRntString& root, const CRntString& name) {
    CRntString path(root);
    if (name.data && name.data[0]) {
        CRntString_AppendChar(&path, g_unk_710164784b);
        CRntString_Append(&path, &name);
    }
    return path;
}

// Makes the directory at `path`; nonzero when it could not.
static inline u32 MakeDirectory(CRntString* path) {
    return fn_710002e224(g_unk_71729f0020, path, true, false);
}

static inline const char* Text(const CRntString& str) { return str.data ? str.data : g_empty_text; }

static inline bool Equal(const CRntString& a, const CRntString& b) {
    return fn_710007f120(reinterpret_cast<const UnkCompared_0x30*>(&a), reinterpret_cast<const UnkCompared_0x30*>(&b));
}

// The property bag's copy-assignment.
static inline void AssignBag(PropertyBag* self, const PropertyBag* other) {
    fn_7100e05764(reinterpret_cast<UnkCopiedVector<UnkWordsValue>*>(&self->records),
                  reinterpret_cast<const UnkCopiedVector<UnkWordsValue>*>(&other->records));
    if (self != other) {
        fn_710007c144(&self->stream);
        CRntFile_Allocate(&self->stream, other->stream.size);
        __builtin_memcpy(self->stream.data, other->stream.data, other->stream.size);
        self->stream.size = other->stream.size;
        CRntFile_Seek(&self->stream, 0, 0);
    }
    fn_71000ce19c(reinterpret_cast<UnkStruct_0x28*>(&self->names),
                  reinterpret_cast<const UnkStruct_0x28*>(&other->names));
}

static inline void AssignSlot(UnkMenuSaveSlot* slot, const PropertyBag* bag, const UnkBlock_7100fc41e4* data) {
    AssignBag(reinterpret_cast<PropertyBag*>(slot->bag), bag);
    fn_7100e0552c(&slot->entry, data);
}

// Copies a slot's bag and data into the main menu's slot `index`.
static inline void SetMenuSlot(UnkMainMenuMode* menu, u32 index, const PropertyBag* bag,
                               const UnkBlock_7100fc41e4* data) {
    switch (index) {
    case 0:
        AssignSlot(&menu->slot0, bag, data);
        break;
    case 1:
        AssignSlot(&menu->slot1, bag, data);
        break;
    case 2:
        AssignSlot(&menu->slot2, bag, data);
        break;
    }
}

s32 fn_7100fc3cc0(UnkNoArg, UnkSaveCommand_b0235* command) {
    auto** profile = reinterpret_cast<UnkSaveProfile_lfc3cc0**>(&command->target);
    CRntString path = JoinPath((*profile)->path, CRntString(g_empty_text));
    if (fn_710002e168(g_unk_71729f0020, &path))
        return 0;
    if (MakeDirectory(&path) || fn_710002f2b8())
        return 5;

    PropertyBag bag;
    fn_710050e4dc(&bag, CStrId("ProfileID", true), Text((*profile)->id));
    fn_710050e4dc(&bag, CStrId("Description", true), Text((*profile)->description));
    fn_710050f4ac(&bag, CStrId("ValidData", true), false);
    auto* menu = static_cast<UnkMainMenuMode*>(fn_7100deab70(g_unk_7101d47310, CRntString("MAINMENU")));
    if (menu) {
        CRntString id((*profile)->id);
        u32 slot;
        if (Equal(id, fn_7100df703c(0)))
            slot = 0;
        else if (Equal(id, fn_7100df703c(1)))
            slot = 1;
        else if (Equal(id, fn_7100df703c(2)))
            slot = 2;
        else
            slot = 0;
        UnkBlock_7100fc41e4 data;
        SetMenuSlot(menu, slot, &bag, &data);
    }
    return 0;
}
