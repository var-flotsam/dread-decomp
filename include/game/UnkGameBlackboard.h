#pragma once

// A blackboard property definition's qualified id, as the hand-written sources see it. The
// definitions are the polymorphic property objects the per-unit static initialisers build
// (UnkPropertyEx<> in game/UnkTUProperty.h: "ITEM_CENTRAL_UNIT_ENERGY",
// "QUARENTINE_OPENED", ...); each holds at +0x10 an id that is joined on first use from a
// prefix, the definition's group id (vtable slot 0x20) and its own id (slot 0x28), with the
// definition itself after it. tools/tu_map.py puts the builder fn_7100ae9a10 in the
// CGameBlackboard unit (1647). CGameBBPropID's name is reflection's and its layout is its reflected
// functions' (below); UnkIdSource and UnkQualifiedName are placeholders, with only what the callers
// share spelled out.

#include "base/global/CStrId.h"

// The object a qualified id names: its group id (vf_0x20) and its own id (vf_0x28). A placeholder: the
// game code has no RTTI, no reflected type is shown to be this one (gameeditor::TPropertyId is reflected
// as a type, but nothing ties it to these objects: its getters are used only by reflection's own
// descriptors), and no string names it. Its implementations are the registered property objects
// (UnkPropertyEx<> in game/UnkTUProperty.h) and the definitions that derive from this in the sources.
struct UnkIdSource {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual const base::global::CStrId& vf_0x20();
    virtual const base::global::CStrId& vf_0x28();
};

// A blackboard property's id: an id of the form "prefix:group:own" (empty parts and their ':' left
// out) and the object it names. Callers compare `id` with the empty id (base::global::CStrId::Empty())
// to see whether it is built. The name is the reflected type's: the string "CGameBBPropID" at
// 0x71015dcedb names the type that refl_InitClass (fn_7100ae96e8) describes, whose reflected copy
// (fn_7100aecef8) copies a CStrId, taking a reference, and the pointer after it, and whose destroy
// (fn_7100aecf68) releases the CStrId: these 16 bytes. CCharClassPersistenceComponent's
// sBoolProperty, sIntProperty and sFloatProperty are of this type.
class CGameBBPropID {
public:
    base::global::CStrId id;
    UnkIdSource* source;
};

// Builds `self` for `source`: joins `prefix`, the source's group id and its own id with ':'
// (skipping empty parts) into a string, interns it as `self->id` and stores the source
// (src/game/CGameBlackboard/fn_7100ae9a10.cpp).
void fn_7100ae9a10(CGameBBPropID* self, UnkIdSource* source, const base::global::CStrId& prefix);

// A qualified id kept as a string with inline storage (0xc8 bytes: the string, whose data pointer
// is first, and the buffer after it) and the object it names. Built by fn_7100ae9d7c; callers
// test whether `str` is empty to see whether it is.
struct UnkQualifiedName {
    const char* str;
    u8 unk_0x8[0xc0];
    UnkIdSource* source;
};

// Sets `self->source` and appends "prefix:group:own" to the string (empty prefix and group left
// out, with their ':'), as fn_7100ae9a10 does for an id (src/game/CGameBlackboard.cpp).
void fn_7100ae9d7c(UnkQualifiedName* self, UnkIdSource* source, const base::global::CStrId& prefix);
