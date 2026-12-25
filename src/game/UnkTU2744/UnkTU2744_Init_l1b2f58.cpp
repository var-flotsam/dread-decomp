// Unit 2744 (gui/scripts/guimanager.lua): the GUI manager's set-up. It builds its root display object,
// adds the four named render layers and a fifth one, clears its focus state, copies two values from
// the sound group, registers itself with the item list and runs the Lua script.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntDictionary.h"
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/CInputComponent.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkSoundHolder.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2669.h"
#include "game/UnkTU2732.h"
#include "game/UnkTU2754.h"
#include "game/nn/time.h"
#include "game_s2/UnkRefObject.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;

struct UnkGuiLayerSlot;
using UnkGuiLayerSlotArrays = base::global::CRntSmallDictionary<CStrId, UnkGuiLayerSlot>;
UnkGuiLayerSlot* fn_71011ba0c8(UnkGuiLayerSlotArrays* self, const CStrId* key);

struct UnkScreenLayer_b0232;
void fn_71011f5b9c(UnkScreenLayer_b0232* self, const CStrId& name, u32 layer);
struct UnkUnit2754Item;

struct UnkGuiRootQueue_b0210;
struct UnkQueuedObject_b0210;
void fn_71011bbf08(UnkGuiRootQueue_b0210* root, UnkQueuedObject_b0210* item, const CStrId* id,
                   PropertyBag* properties);
void fn_71011d0030(UnkGuiDisplayObject* self, bool flag);
struct UnkGuiScreen_b0209;
void fn_71011b33cc(UnkGuiScreen_b0209* self);
void fn_71011b350c(UnkGuiScreen_b0209* self);

struct UnkSoundGroup {
    u8 pad_0x0[0xc];
    u32 field_0xc;
    u32 field_0x10;
};

struct UnkGuiManager_l1b2f58 {
    u8 pad_0x0[0x40];
    UnkGuiLayerSlotArrays layers;  // 0x40
    UnkGuiDisplayObject* root;  // 0x68
    u8 pad_0x70[0x230 - 0x70];
    UnkRefObject* field_0x230;
    u8 pad_0x238[0x250 - 0x238];
    u64 field_0x250;
    bool field_0x258;
    u8 pad_0x259[0x270 - 0x259];
    bool field_0x270;
    u8 pad_0x271[0x2d8 - 0x271];
    u8 item_0x2d8[0xd5c - 0x2d8];
    u32 field_0xd5c;
    u32 field_0xd60;
};
static_assert(__builtin_offsetof(UnkGuiManager_l1b2f58, root) == 0x68, "layout");
static_assert(__builtin_offsetof(UnkGuiManager_l1b2f58, field_0xd5c) == 0xd5c, "layout");

struct UnkScriptManager_ovb0085;
struct UnkUnit2669Str;

static inline UnkScriptManager_ovb0085* ScriptManager() {
    UnkScriptManager_ovb0085* manager = g_unk_71727bed90;
    if (!manager) {
        manager = static_cast<UnkScriptManager_ovb0085*>(AllocateObject(0x88, 0x3f));
        fn_710109d810(manager);
        g_unk_71727bed90 = manager;
    }
    return manager;
}

void fn_71011b2f58(UnkGuiRoot* root_object) {
    UnkGuiManager_l1b2f58* self = reinterpret_cast<UnkGuiManager_l1b2f58*>(root_object);
    const CStrId& root_name = GameManagerIdTable().field_0x1e08;
    UnkGuiDisplayObject* root = static_cast<UnkGuiDisplayObject*>(AllocateObject(0x230, 0xc));
    fn_71011d8d24(root);
    if (root)
        root->vf_0x18();
    fn_71011bbf08(reinterpret_cast<UnkGuiRootQueue_b0210*>(self), reinterpret_cast<UnkQueuedObject_b0210*>(root),
                  &root_name, nullptr);
    self->root = root;
    fn_71011d0030(root, true);

    UnkGuiLayerSlot* slot;
    {
        CStrId id("Up", true);
        slot = fn_71011ba0c8(&self->layers, &id);
        fn_71011f5b9c(reinterpret_cast<UnkScreenLayer_b0232*>(slot), id, 2);
    }
    fn_71011f5f54(reinterpret_cast<UnkUnit2754Item*>(slot), true);
    {
        CStrId id("Down", true);
        slot = fn_71011ba0c8(&self->layers, &id);
        fn_71011f5b9c(reinterpret_cast<UnkScreenLayer_b0232*>(slot), id, 1);
    }
    fn_71011f5f54(reinterpret_cast<UnkUnit2754Item*>(slot), true);
    {
        CStrId id("LoadingUp", true);
        slot = fn_71011ba0c8(&self->layers, &id);
        fn_71011f5b9c(reinterpret_cast<UnkScreenLayer_b0232*>(slot), id, 3);
    }
    fn_71011f5f54(reinterpret_cast<UnkUnit2754Item*>(slot), true);
    {
        CStrId id("LoadingDn", true);
        slot = fn_71011ba0c8(&self->layers, &id);
        fn_71011f5b9c(reinterpret_cast<UnkScreenLayer_b0232*>(slot), id, 4);
    }
    fn_71011f5f54(reinterpret_cast<UnkUnit2754Item*>(slot), true);
    {
        const CStrId& name = GameManagerIdTable().field_0x22b0;
        slot = fn_71011ba0c8(&self->layers, &name);
        fn_71011f5b9c(reinterpret_cast<UnkScreenLayer_b0232*>(slot), name, 1);
    }
    fn_71011f5f54(reinterpret_cast<UnkUnit2754Item*>(slot), true);

    if (UnkRefObject* focus = self->field_0x230) {
        if (--focus->ref_count == 0)
            focus->vf_0x10();
        self->field_0x230 = nullptr;
    }
    self->field_0x270 = false;
    self->field_0x250 = 0;
    self->field_0x258 = false;

    if (!g_unk_7101d47340) {
        UnkSoundHolder* p = static_cast<UnkSoundHolder*>(AllocateObject(0x48, 0x3f));
        fn_710006cd9c(p);
        g_unk_7101d47340 = p;
    }
    UnkSoundGroup* group = reinterpret_cast<UnkSoundGroup*>(g_unk_7101d47340->group);
    self->field_0xd5c = group->field_0xc;
    self->field_0xd60 = group->field_0x10;

    if (!g_unk_7172729910) {
        void* p = AllocateObject(0x2208, 0x3f);
        fn_710119aee8(p);
        g_unk_7172729910 = p;
    }
    fn_710119ba7c(static_cast<UnkItemList*>(g_unk_7172729910),
                  reinterpret_cast<UnkListedItem_710119ba7c*>(self->item_0x2d8));
    fn_71011b33cc(reinterpret_cast<UnkGuiScreen_b0209*>(self));
    fn_71011b350c(reinterpret_cast<UnkGuiScreen_b0209*>(self));

    UnkScriptManager_ovb0085* manager = ScriptManager();
    CRntString path("gui/scripts/guimanager.lua");
    CRntString name("GUIManager");
    fn_710109dd6c(manager, &path, reinterpret_cast<UnkUnit2669Str*>(&name), false, true);
}
