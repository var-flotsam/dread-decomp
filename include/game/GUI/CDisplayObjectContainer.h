#pragma once

// CDisplayObjectContainer: functions and globals of this translation unit that other files use (tools/tu_map.py unit 2748,
// 0x71011d6a04-0x71011dcc4c). One declaration per function: include this instead of declaring one.
// Names and layouts are placeholders.
//
// Names, layouts and comments in this file: (checked #1412)
#include "game/UnkGuiDisplayObject.h"
#include "types.h"

struct UnkDisplayObject_l1d93e4;
struct UnkLegendEntryRenderer_ovb0135;
struct UnkDisplayContainer_l1d9e90;
struct UnkGuiEvent_b49;
struct UnkDisplayObjectContainer_ovb0032;
struct UnkDisplayObject_ovb0032;
struct UnkGuiButtonFocus_ovb0000;
struct UnkNewGameScreen;
struct UnkPanel_71011dfeb0;
struct UnkSmArg_A6_b62;
struct UnkSmBase_A6_b62;
void fn_71011d9b3c(UnkPanel_71011dfeb0* self);  // Applies its skin by name (sSkinName, vf_0x1c8).
void fn_71011d9a44(UnkSmBase_A6_b62*, UnkSmArg_A6_b62*);
void fn_71011d8fe4(UnkNewGameScreen* self, f32 dt);
UnkDisplayObject_ovb0032* CDisplayObjectContainer_RemoveChild(UnkDisplayObjectContainer_ovb0032* self, UnkDisplayObject_ovb0032* child);
void fn_71011d9ab4(UnkGuiButtonFocus_ovb0000* self);
// The container's hit test (vtable slot 0x210): the object at a point of a stage of the GUI root: a child's
// answer (the first, or with `all` the last), else its own; without `d` only a Focusable or DragDropEnabled
// object counts, and never one that is not Enabled.
void* fn_71011d9e90(UnkDisplayContainer_l1d9e90* self, s32 stage_key, void* point, bool d, bool all, bool f);
extern char g_unk_7172a0f120[] __attribute__((visibility("hidden")));
void fn_71011d99e4(UnkGuiDisplayObject* self, UnkGuiEvent_b49* event);
// The display object at a dotted path below `self` (each part a child's name, every step but the last a
// container), or null.
UnkGuiDisplayObject* fn_71011d9508(UnkGuiDisplayObject* self, const char* const* path);
void fn_71011d9050(void*);
void fn_71011d9328(UnkLegendEntryRenderer_ovb0135* self);
bool fn_71011d93e4(UnkDisplayObject_l1d93e4* self, UnkDisplayObject_l1d93e4* child);
