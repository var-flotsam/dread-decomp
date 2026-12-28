#pragma once

// UnkTU2747: functions and globals of this translation unit that other files use (tools/tu_map.py unit 2747,
// 0x71011c198c-0x71011d6a04). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkGuiDisplayObject.h"
#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "types.h"

struct UnkGuiParams_gdo;
struct UnkGridSize_ovb0043;
struct UnkSpriteGrid_ovb0043;
struct UnkWeakTarget;
struct PropertyBag;  // game/PropertyBag.h

namespace unk_gui {
struct UnkColor;
}
// Sets the display object's colour.
void fn_71011ce488(UnkGuiDisplayObject* self, const unk_gui::UnkColor* color);

struct UnkGuiEntryIter;
// Applies the entry the iterator is at; true when that changed the object.
bool fn_71011cd5dc(UnkGuiDisplayObject* self, const UnkGuiEntryIter* __attribute__((noescape)) it);
struct UnkDisplayContainer_l1d9e90;
struct UnkChangeMenuStateButton_b48a3;
struct UnkGallery_A5_b75;
struct UnkGuiButtonFocus_ovb0000;
struct UnkGuiEvent_b48a3;
void fn_71011cf364(void* composition, s32 value);
void fn_71011cd4b4(void* self);  // The display object's set-up (derived classes call it from their constructors).
void fn_71011ccfb4(char*);  // The display object's destructor.
void fn_71011cef74(void* composition, void* owner);
void fn_71011cf39c(UnkChangeMenuStateButton_b48a3* self, UnkGuiEvent_b48a3* event);
void fn_71011cf630(UnkGuiButtonFocus_ovb0000* self);
void fn_71011cf70c(UnkGallery_A5_b75* self);
// The display object's own hit test (vtable slot 0x210): the object when it is Enabled, drawn on the
// stage and has the point in it (vf_0x208), else null; without `d` only when Focusable or DragDropEnabled.
void* fn_71011cff5c(UnkDisplayContainer_l1d9e90* self, s32 stage_key, void* point, bool d, bool all, bool f);
extern char g_unk_7101cb5b90[];  // GUI::CDisplayObject's vtable.
bool fn_71011ceac0(UnkGuiDisplayObject* self);
bool fn_71011ceb34(UnkGuiDisplayObject* self);
void fn_71011cf8d0(UnkGuiDisplayObject* self, const base::math::CVector2D* size);  // Sets the object's size.
void fn_71011cee40(UnkGuiDisplayObject* object);
// Applies each of the bag's values to the object.
void fn_71011cd424(UnkGuiDisplayObject* self, const PropertyBag* properties);
void fn_71011cc940(UnkGuiDisplayObject* self, f32 value);
void fn_71011cca3c(UnkGuiDisplayObject* self, f32 value);
void fn_71011ccd20(UnkGuiDisplayObject* self, f32 value);
void fn_71011cdfa8(UnkGuiDisplayObject* self, f32 dt);
void fn_71011ce208(UnkGuiDisplayObject* self, f32 value);
void fn_71011cec68(UnkGuiDisplayObject* self, f32 value);
void fn_71011cee10(UnkGuiDisplayObject* self);
void fn_71011cd5a0(UnkGuiDisplayObject* object);
UnkVec2Result fn_71011cf12c(UnkGuiDisplayObject* self, const UnkVec2Result& point);
using UnkGuiObj = UnkGuiDisplayObject;
void fn_71011cfba8(UnkGuiObj* object, f32 alpha);  // Sets the display object's alpha.
UnkVec2Result fn_71011cf0a8(UnkGuiDisplayObject* self, const UnkVec2Result& point);
UnkWeakTarget* fn_71011cef5c(UnkGuiDisplayObject* self);
UnkGridSize_ovb0043 fn_71011cf214(UnkSpriteGrid_ovb0043* self, const UnkGridSize_ovb0043* size);
UnkGuiParams_gdo* fn_71011ce0d8(UnkGuiDisplayObject* self);
