#pragma once

// The GUI root, the global g_unk_717271e8f8: the registry the menus look compositions up in
// (game/UnkGuiHandle.h), the container at +0x68 the GUI's objects hang under, the owner of the focus (a
// reference to the focused object at +0x230), and a list of keys at +0xca8 the menus register with.
// tools/tu_map.py puts its functions in the unit of gui/scripts/guimanager.lua. The name and the layout are
// placeholders.
//
// Names, layouts and comments in this file: (checked #1412)

#include "base/global/CStrId.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiEvent.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

// A list of keys (the root's at +0xca8; other classes have their own), as far as the two functions below use
// it: a linked list of 0x18-byte nodes (key, f32 time, next) with the count at +8, the head at +0x10 and
// tail at +0x18, the allocator at +0x20 (nodes come from its vf_0x40) and the allocation tag at +0x28. A
// callback set follows at +0x30 (notified when the list becomes empty or non-empty). The keys are string ids
// (compared by their pooled string, reference-counted by the list); the menus use globals
// (g_unk_7172762fd8, ...).
struct UnkGuiKeyList {
    u8 unk_0x0[8];
    s32 count;
    u8 unk_0xc[4];
    void* head;
    void* tail;
    void* allocator;
    u32 field_0x28;  // the allocation tag passed to the allocator
    u8 unk_0x2c[4];
};

struct UnkGuiRoot {
    u8 unk_0x0[0x68];
    UnkGuiDisplayObject* root_object;  // the root of the tree, a container; everything shown hangs under it
    u8 unk_0x70[0x148];
    u8 field_0x1b8[0x78];  // the focusable objects' handles, by FocusIdx (fn_71011b7514 adds)
    WeakHandle* field_0x230;  // the focus: the weak handle of the focused object (its target is at +0x10)
    WeakHandle* field_0x238;  // the handle of the object fn_71011b6bbc checks the new focus against
    u8 unk_0x240[0x18];
    bool field_0x258;
    u8 unk_0x259[0xa4f];
    UnkGuiKeyList field_0xca8;
};
static_assert(sizeof(UnkGuiKeyList) == 0x30, "UnkGuiKeyList layout");
static_assert(__builtin_offsetof(UnkGuiRoot, root_object) == 0x68, "UnkGuiRoot placeholder layout");
static_assert(__builtin_offsetof(UnkGuiRoot, field_0x230) == 0x230, "UnkGuiRoot placeholder layout");
static_assert(__builtin_offsetof(UnkGuiRoot, field_0x238) == 0x238, "UnkGuiRoot placeholder layout");
static_assert(__builtin_offsetof(UnkGuiRoot, field_0x258) == 0x258, "UnkGuiRoot placeholder layout");
static_assert(__builtin_offsetof(UnkGuiRoot, field_0xca8) == 0xca8, "UnkGuiRoot placeholder layout");

extern UnkGuiRoot* g_unk_717271e8f8;

// Makes `object` the root's focused object (the reference at +0x230), or none when it is not under the
// root's object, not Focusable, or neither the object of +0x238 (when there is one) nor below it. The
// previous one gets the event Unselected (kind 3), the new one Selected (kind 2), which carries `value` as a
// property (the menus pass false). Nothing happens when `object` has the focus already. Defined in
// src/game/GUI/CGUIManager.cpp.
void fn_71011b6bbc(UnkGuiRoot* root, UnkGuiDisplayObject* object, bool value);

// Sends an event (built by fn_710120235c) to its object: vf_0xb8 of the object's parents from the topmost
// down, then the object's own, then, while the event's +0x19 is set (as it is built), the parents' back up,
// until one stops it (+0x1a).
void fn_71011b6e0c(UnkGuiRoot* root, UnkGuiEvent* message);

// Adds `object` to the focusable objects at +0x1b8 (fn_71011b7514), or takes it out and drops the focus
// and +0x238 when they are it (fn_71011b5d94).
void fn_71011b7514(UnkGuiRoot* root, UnkGuiDisplayObject* object);
void fn_71011b5d94(UnkGuiRoot* root, UnkGuiDisplayObject* object);

// Destroys a display object: takes it out of its parent and the root's lists and runs its deleting
// destructor (vf_0x10). While the root updates its objects (+0x70), one in the update (+0x187) waits for the
// update's end.
void fn_71011b57c4(UnkGuiRoot* root, void* object);

// Sets the root's flag at +0xf0, which has it number the objects' drawing order again (fn_71011b3840);
// `child` is not read. The container's add functions call it.
void fn_71011ba2bc(UnkGuiRoot* root, void* child);

// Adds `key` to the list with the time -1.0f (it never runs out, fn_710002fb80), or gives the entry it
// already has that time; notifies the list's callback set when the list was empty.
void fn_710002fd10(UnkGuiKeyList* list, base::global::CStrId* key);
// Removes `key` from the list (unlinks and frees its node; notifies the callback set when the list
// becomes empty).
void fn_710002ffb4(UnkGuiKeyList* list, base::global::CStrId* key);
