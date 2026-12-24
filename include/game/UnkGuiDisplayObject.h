#pragma once

// A GUI display object as the hand-written menu and screen sources (game_aca57c, game_s7) and the flag
// setters of its own unit see it (tools/tu_map.py puts fn_71011cdce8 and fn_71011cf2a4 in the unit it names
// after GUI::CDisplayObject): the class getter in vtable slot 0, the derived flags at +0x74 and +0x76, the
// flags the setters keep at +0xb4, +0xb5 and +0x181..+0x185, and a container's sChildToFocus at +0x190. Only
// the members the callers share are spelled out; the names and the layout are placeholders.
//
// Names, layouts and comments in this file: (checked #1412)

#include "base/global/CStrId.h"
#include "game/UnkGuiAnchor.h"
#include "game/UnkGuiFrames.h"
#include "game/UnkGuiItemState.h"
#include "types.h"

namespace base::math {
struct CVector2D;  // base/math/CVector.h
}
namespace base::reflection {
class CClass;
}

struct UnkGuiDisplayObject {
    virtual const base::reflection::CClass* GetClass();  // vf_0x0: the reflected class
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60();
    virtual void vf_0x68();
    virtual void vf_0x70();
    virtual void vf_0x78();
    virtual void vf_0x80();
    virtual void vf_0x88();
    virtual void vf_0x90();
    virtual void vf_0x98();
    virtual void vf_0xa0();  // queues the object for the root's update (fn_71011b5598)

    u8 pad_0x8[0x6c];
    bool field_0x74;  // enabled: its own +0xb4 and every parent's
    u8 pad_0x75;
    bool field_0x76;  // its topmost parent is the GUI root's object (+0x68 there)
    u8 pad_0x77;
    UnkGuiItemState field_0x78;  // the anchor state (fn_71011f6240 takes it)
    u8 pad_0x9c[0x4];
    f32 field_0xa0[4];  // the colour: red, green, blue, alpha (ColorR to ColorA)
    u8 pad_0xb0[0x4];
    bool field_0xb4;  // the flag fn_71011cdce8 sets
    u8 pad_0xb5[0x6b];
    UnkGuiDisplayObject* field_0x120;  // the parent (the full name joins each ancestor's id, src/game/GUI/CDisplayObject)
    u8 pad_0x128[0x8];
    base::global::CStrId field_0x130;  // the object's id (the container's add functions skip a child whose id is listed)
    u8 pad_0x138[0xc];
    u32 field_0x144;  // change bits (fn_71011cdce8 sets 0x40)
    u8 pad_0x148[0x39];
    bool field_0x181;  // the flag fn_71011cf2a4 sets
    u8 pad_0x182;
    bool field_0x183;  // the derived state (+0x38) is stale: fn_71011cee40 composes it again
    bool field_0x184;  // changed since vf_0x60 last ran; set together with a call of vf_0xa0
    bool field_0x185;  // the flag fn_71011d0088 sets
    u8 pad_0x186[0xa];
    const char* field_0x190;  // only in a container: its sChildToFocus (fn_71011d9ab4)
};
static_assert(__builtin_offsetof(UnkGuiDisplayObject, field_0x74) == 0x74, "UnkGuiDisplayObject placeholder layout");
static_assert(__builtin_offsetof(UnkGuiDisplayObject, field_0xb4) == 0xb4, "UnkGuiDisplayObject placeholder layout");
static_assert(__builtin_offsetof(UnkGuiDisplayObject, field_0x120) == 0x120, "UnkGuiDisplayObject placeholder layout");
static_assert(__builtin_offsetof(UnkGuiDisplayObject, field_0x144) == 0x144, "UnkGuiDisplayObject placeholder layout");
static_assert(__builtin_offsetof(UnkGuiDisplayObject, field_0x181) == 0x181, "UnkGuiDisplayObject placeholder layout");
static_assert(__builtin_offsetof(UnkGuiDisplayObject, field_0x190) == 0x190, "UnkGuiDisplayObject placeholder layout");

// An object with children (GUI::CDisplayObjectContainer), such as a composition. Its own members, from
// +0x189, are not spelled out here.
struct UnkGuiDisplayObjectContainer : UnkGuiDisplayObject {};

// The object's derived state, 0x38 bytes into it, as fn_71011cde14 returns it; the offsets are from
// there, so +0x3c and +0x3e are the object's +0x74 and +0x76 above (game/GUI/DisplayState.h has it whole).
struct UnkGuiObjectState {
    UnkGuiAnchor field_0x0;     // where the object sits (fn_71011f6344 turns it into a position)
    u8 unk_0x10[0x4];
    UnkLabelVec2 field_0x14;    // the size; a label's lines fit its height (src/game/GUI/CLabel)
    UnkLabelVec2 field_0x1c;    // the scale; a list's scroll step is the height times its y (fn_71011ff97c)
    u8 unk_0x24[0x14];
    s32 stage_key;    // the key of the root's stage it is drawn on, its StageID (0x7fffffff when none)
    bool field_0x3c;  // enabled, with every parent
    u8 unk_0x3d;
    bool field_0x3e;  // under the root's object (needed to take the focus)
};
static_assert(__builtin_offsetof(UnkGuiObjectState, field_0x14) == 0x14, "UnkGuiObjectState placeholder layout");
static_assert(__builtin_offsetof(UnkGuiObjectState, field_0x1c) == 0x1c, "UnkGuiObjectState placeholder layout");
static_assert(__builtin_offsetof(UnkGuiObjectState, stage_key) == 0x38,
              "UnkGuiObjectState placeholder layout");
static_assert(__builtin_offsetof(UnkGuiObjectState, field_0x3e) == 0x3e, "UnkGuiObjectState placeholder layout");

// The object's derived state (its +0x38), first brought up to date (fn_71011cee40) when +0x183 says
// it is stale. Defined in the unit's generated code.
UnkGuiObjectState* fn_71011cde14(UnkGuiDisplayObject* self);

// Sets the flag at +0xb5, the object's own Visible (reflected, fn_71011d3954). On a change it sets +0x184
// and runs vf_0xa0 if that was clear, the derived state goes stale (+0x183) and change bit 0x80 is set
// (+0x144). Defined in the unit's generated code.
void fn_71011cdc30(UnkGuiDisplayObject* self, bool value);

// Sets the flag at +0x185, as fn_71011cdc30 (change bit 4; src/game/GUI/CDisplayObject.cpp).
void fn_71011d0088(UnkGuiDisplayObject* self, bool value);

// Places the object: its position (+0x80) and the two modes (+0x78 and +0x7c) that say which point of the
// object that is (game/GUI/DisplayState.h). On a change as fn_71011cdc30 (change bit 1, and 0x10 unless both
// scales are about 1; src/game/GUI/CDisplayObject.cpp).
void fn_71011cde64(UnkGuiDisplayObject* self, const base::math::CVector2D* position, u32 h_mode, u32 v_mode);

// Sets the flag at +0x181 (the menus' focus handling, fn_7100b021fc, gives it to the newly focused
// object and clears it on the old one). When it changes while the object is enabled and under the root's
// object (+0x74 and +0x76, brought up to date first), the GUI root g_unk_717271e8f8 is told that the
// object gained (fn_71011b7514) or lost (fn_71011b5d94) it. Defined in
// src/game_hi/fn_71011cdce8.cpp, the unit's file.
void fn_71011cf2a4(UnkGuiDisplayObject* self, bool value);

// Sets the flag at +0xb4, the object's own Enabled (reflected): marks the object stale and, if +0x74 and
// +0x76 together changed, sends the event Enabled or Disabled through the GUI root. Defined in
// src/game_hi/fn_71011cdce8.cpp.
void fn_71011cdce8(UnkGuiDisplayObject* self, bool value);

// Sets the key of the GUI root's frame the object is drawn in (+0xb0; 2 is the one named "Up",
// fn_71011b2f58) and, on a change, runs vf_0x88. Defined in the unit's generated code.
void fn_71011cde44(UnkGuiDisplayObject* self, s32 value);

// The destructor of the display-object container (the unit named after GUI::CDisplayObjectContainer), on the
// container as its definition lays it out.
struct UnkGuiContainer_l1d8e90;
void fn_71011d8e90(UnkGuiContainer_l1d8e90* self);

// Adds `child` last to the container's list at +0x1c0, unless it has a child with the same id; +0x184 is
// set as for the flags above. Returns whether it was added.
bool fn_71011d968c(UnkGuiDisplayObject* container, UnkGuiDisplayObject* child);

// The child of the container whose name hash is `id`, from the list at +0x1d0 (searching the child
// containers too), or null (src/game/GUI/CDisplayObjectContainer/fn_71011d9508.cpp).
UnkGuiDisplayObject* fn_71011d98ec(UnkGuiDisplayObjectContainer* container, u64 id);

// GUI::CDisplayObject's constructor: the base's, the vtable, two empty ids, the display state and its
// derived copy (unit sizes and scale, white, enabled and visible), the event handlers at +0xb8, an empty
// id at +0x130 and an empty string at +0x150 (src/game/GUI/CDisplayObject.cpp). The other display objects'
// constructors start with it.
void fn_71011cce1c(UnkGuiDisplayObject* self);

// GUI::CDisplayObjectContainer's constructor (the unit named after it): GUI::CDisplayObject's, then the
// container's own members. The compositions' and buttons' constructors start with it.
void fn_71011d8d24(void* self);

// The display object's vf_0x18: applies its class's default values (fn_7100023854) and sets it up with an
// empty id (fn_71011cd158).
void fn_71011cd128(char* self);

namespace base::global {
class CStrId;
}
// The container's direct child named `name`, from the list at +0x1d0, or null
// (src/game/GUI/CDisplayObjectContainer/fn_71011d9508.cpp).
UnkGuiDisplayObject* fn_71011d94d4(UnkGuiDisplayObjectContainer* container, const base::global::CStrId& name);
