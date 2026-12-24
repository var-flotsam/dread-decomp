#pragma once

// A blackboard property definition's qualified id, as the hand-written sources see it. The definitions are
// the polymorphic property objects the per-unit static initialisers build (UnkProperty and UnkPropertyEx<> in
// game/UnkTUProperty.h: "ITEM_CENTRAL_UNIT_ENERGY", "QUARENTINE_OPENED", ...). An UnkPropertyEx<> holds at
// +0x10 an id (its 0x160-byte form a string, UnkQualifiedName below) that is joined on first use from a
// prefix, the definition's section id (GetSection, slot 0x20) and its name (GetName, slot 0x28), with the
// definition itself after it. tools/tu_map.py puts the builder fn_7100ae9a10 in the CGameBlackboard unit
// (1647). CGameBBPropID's name is reflection's and its layout is its reflected functions' (below);
// GameBBPropDef's name is inferred; UnkQualifiedName is a placeholder, with only what the callers share
// spelled out.
//
// Names, layouts and comments in this file: (checked #1411)

#include "base/global/CStrId.h"

namespace base::reflection {
class CType;
}

// A game blackboard property's definition: the object a CGameBBPropID names. The name is inferred (no
// RTTI, reflected type or string names the class; gameeditor::TPropertyId is reflected, but nothing ties
// it to these objects). It rests on what the objects are: the named property statics the units' static
// initialisers build (UnkPropertyEx<> in game/UnkTUProperty.h, whose first two words, the vtable and the
// link into the global list g_unk_71726db788, are UnkPropertyHead in game/UnkTUSymbols.h), each with a
// property name ("ITEM_MAX_LIFE", "TotalPlayTime", ...), the reflected type of its value and a word,
// grouped under a section id set just before them ("MISSION_LOG", "CHOZO_ARCHIVES", "GALLERY", ...: the
// sections of the blackboard). The slots, read in the property classes' vtables (0x7101a45fa0,
// 0x7101a8d840 and the item unit's 0x7101a97640 to 0x7101a977f8): slots 0 and 1 are the destructors
// (the generated refl_DtorInlineBase and refl_DeletingDtorInlineBase instances, and slot 0 is the
// function the static initialisers pass to __cxa_atexit); GetSection returns the section id (a
// refl_GetStaticStrIdCopy instance: the empty id for properties with none), GetName the name (+0x28),
// GetValueType the value's type (+0x30), vf_0x38 the word (+0x38) and GetHash a hash of the four (a
// refl_HashKeyFields instance); in 0x7101a8d840, whose base member is the 0x160-byte one, the same
// getters read +0x170, +0x178 and +0x180. vf_0x10 and vf_0x18 answer the static initialisers' two
// checks (InitPropertyEx): both false in 0x7101a45fa0 and the item unit's tables, vf_0x18 true in
// 0x7101a8d840. The method names are inferred from those bodies,
// not given by any source; the word's role and the two checks' meaning are not established, so those
// slots keep vf_<slot> names. fn_7100ae9a10 and fn_7100ae9d7c join a prefix, the section and the name
// into the property's qualified id. The derived definitions in the sources are the same objects seen
// with their qualified id (+0x10).
struct GameBBPropDef {
    virtual ~GameBBPropDef();
    virtual bool vf_0x10();
    virtual bool vf_0x18();
    virtual const base::global::CStrId& GetSection();
    virtual const base::global::CStrId& GetName();
    virtual const base::reflection::CType* GetValueType();
    virtual u32 vf_0x38();
    virtual u32 GetHash();  // a hash of the section, the name, the type and the word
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
    GameBBPropDef* source;
};

// Builds `self` for `source`: joins `prefix`, the source's group id and its own id with ':'
// (skipping empty parts) into a string, interns it as `self->id` and stores the source
// (src/game/CGameBlackboard/fn_7100ae9a10.cpp).
void fn_7100ae9a10(CGameBBPropID* self, GameBBPropDef* source, const base::global::CStrId& prefix);

// A qualified id kept as a string with inline storage (0xc8 bytes: the string, whose data pointer
// is first, and the buffer after it) and the object it names. Built by fn_7100ae9d7c; callers
// test whether `str` is empty to see whether it is.
struct UnkQualifiedName {
    const char* str;
    u8 unk_0x8[0xc0];
    GameBBPropDef* source;
};

// Sets `self->source` and appends "prefix:group:own" to the string (empty prefix and group left
// out, with their ':'), as fn_7100ae9a10 does for an id (src/game/CGameBlackboard.cpp).
void fn_7100ae9d7c(UnkQualifiedName* self, GameBBPropDef* source, const base::global::CStrId& prefix);
