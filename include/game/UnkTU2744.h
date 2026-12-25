#pragma once

// UnkTU2744: functions and globals of this translation unit that other files use (tools/tu_map.py unit 2744,
// 0x71011b020c-0x71011be0d0). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkGuiDisplayObject.h"
#include "base/global/CStrId.h"
#include "base/global/CRntString.h"
#include "base/reflection/CClass.h"
#include "base/global/CFilePathStrId.h"
#include "types.h"

struct UnkLabelViewport;
struct UnkGuiPathCache;
struct UnkUnit2754Item;
struct UnkWeakTarget;
struct UnkButtonTemplate_ovb0108;
struct UnkGuiRoot;
struct UnkLabelTextObject;
void fn_71011b6b5c(UnkGuiRoot* root, u32 value);
void fn_71011bab80(UnkGuiRoot* root, void* object, s32 frame);
void fn_71011b3768(UnkGuiRoot* root);
void fn_71011bab10(UnkGuiRoot* root, UnkLabelTextObject** out, s32 frame);
void fn_71011baba0(UnkGuiRoot* root, void* object, s32 frame);
void fn_71011b5598(UnkGuiRoot* root, UnkGuiDisplayObject* object);
void* CGUIManager_GetOrLoadCachedByPath(UnkGuiRoot*, const base::global::CStrId*);
UnkWeakTarget* fn_71011b5f5c(u32 script, const char* const* name, const base::global::CRntString* source, void* bag);
UnkGuiDisplayObject* fn_71011b63c4(UnkGuiRoot* root, UnkButtonTemplate_ovb0108* def);
const base::global::CStrId& fn_71011b8920(UnkGuiRoot* root);
const base::reflection::CType* fn_71011bcf1c();  // The type of std::unique_ptr<GUI::CDisplayObjectContainer>.
const base::reflection::CType* fn_71011b1924();
const base::reflection::CType* fn_71011b1b28();
const base::reflection::CType* fn_71011b1d2c();
UnkGuiDisplayObject* CGUIManager_FindDisplayObjectByPath(UnkGuiRoot* root, const char* const* path);
extern void* g_unk_7101cb58e8[];  // the base vtable
UnkUnit2754Item* fn_71011ba1d4(UnkGuiRoot* root, const base::global::CStrId& name);
void* fn_71011b8470(UnkGuiPathCache* self, const base::global::CFilePathStrId* key);
bool fn_71011b3838(UnkGuiRoot* root);
void fn_71011baa38(UnkGuiRoot* root, char* source, UnkLabelViewport** out, s32 frame);
struct UnkRefPtr;
struct UnkRefList_l1b77e8;
// Removes the entry for the object `key` points at from a list of counted weak references.
void fn_71011b77e8(UnkRefList_l1b77e8* self, const UnkRefPtr& key);
