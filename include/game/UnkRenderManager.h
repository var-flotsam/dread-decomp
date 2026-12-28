#pragma once

// The render manager singleton (reached through the GOT; its pointer sits in base::global's .bss sixteen
// bytes below the game manager's, g_unk_7101d47310). The unit that owns it (tools/tu_map.py: unit 315,
// 0x71002182c0-0x710021aca4, no reflected class) names the render passes in its static initialiser
// (GBUFFER_PASS, LIGHTING_PASS, SSAO_DRAW, BLOOM, TONEMAP, POSTPROCESS ...), and its functions take this
// object first: fn_7100219ae0 moves a scene node to a layer, fn_7100219588 projects a position through a
// view, fn_7100219294 sets a pass parameter of a layer by hash, fn_7100219d4c, fn_7100219cb0 and
// fn_7100219da4 switch a layer's flags, fn_71002199d8 hands an object to the pool and fn_7100219bb4 one to
// the pass list. Only the members the hand-written files touch are spelled out; the names and the layout are
// placeholders. The object is 0x270 bytes (fn_71002182c0 allocates it).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include "types.h"

// The pool at +0x218 that creates the scene objects: effects (fn_7100149930), models
// (fn_71006cae2c) and scene nodes (fn_7100e13928); fn_710014239c adds one it knows to a list of the pool.
struct UnkRenderPool;

struct UnkRenderManager {
    u8 pad_0x0[0x218];
    UnkRenderPool* field_0x218;
    // The pass list the accessors forward to: fn_71001fc69c says whether it knows a layer, fn_71001fd7b4
    // gives a view's viewport (four 32-bit values and two floats, 0 and 1 by default), fn_71001fce38 its
    // camera.
    void* field_0x220;
    u8 pad_0x228[0x30];
    // An object passed to fn_71001d08f4, which ignores it and returns 1.0, the scale of the screen area
    // fn_7100219588 tests.
    void* field_0x258;
    u8 pad_0x260[0x8];
    bool field_0x268;  // fn_7100219588 projects only while it is set
};
static_assert(__builtin_offsetof(UnkRenderManager, field_0x258) == 0x258, "UnkRenderManager placeholder layout");
static_assert(__builtin_offsetof(UnkRenderManager, field_0x268) == 0x268, "UnkRenderManager placeholder layout");

extern UnkRenderManager* g_unk_7101d47300;

// When the pass list knows `layer`, takes an item's scene node off its layer and hands it to the pool
// (fn_710014239c); says whether the pool knew it (src/game/UnkRenderManager.cpp). Callers pass their items.
struct UnkItemBase_71011a91c4;
bool fn_71002199d8(UnkRenderManager* self, UnkItemBase_71011a91c4* item, u32 layer);

// A scene object's node as the render manager sees it, at +8 of the object (after its vtable): a
// word of flags whose byte 3 is the node's type and whose bits 12 to 15 are its layer, and the
// payload at +0x10 whose layout depends on the type. fn_7100219ae0 puts a node on a layer, when
// the manager's pass list knows the layer and it is a different one, and for an enabled node
// hands its type-specific part to the pass list; the result says whether it did. Only the
// members the defining file touches are spelled out; the names and the layout are placeholders.
struct UnkSceneNode {
    u32 bits;
    u8 type_at_3() const { return ((const u8*)this)[3]; }
    u32 field_0x4;
    u64 field_0x8;
    void* field_0x10;
};

bool fn_7100219ae0(UnkRenderManager* self, UnkSceneNode* node, u32 layer);

// Sets the parameter `hash` names from `value` on one item of the pass list at +0x220, the one with
// the id `layer`.
void fn_7100219294(UnkRenderManager* self, u64 hash, const f32* value, u32 layer);
// Switch one of a known layer's flags in the pass list (src/game/UnkRenderManager.cpp); nothing for
// a layer the list does not know.
void fn_7100219cb0(UnkRenderManager* self, bool flag, u32 layer);
void fn_7100219d4c(UnkRenderManager* self, bool flag, u32 layer);
// Sets a flag on the pass list's item `id` (fn_71001fd6c0; the first pointer is hashed as a key by
// fn_71001ef660); generated (src/lifted/).
void fn_7100219c98(UnkRenderManager* self, bool flag, void* a, void* b, void* c, s32 id);
