#pragma once

// CAnimationComponent as the hand-written sources see it: the actor slot at +0x220 of game/UnkActor.h, which
// fn_7100d78a30 fills after checking for that class (0x7101174bd4). Its +0x40 is the animation tree
// (game/animtree/AnimTreeInstance.h), whose animated nodes each have a track: a keyed lookup (the layout of
// base::UnkKeyedValueLookup, keys are name hashes) of every such node at +0xc8 and one of those whose global
// weight is above zero at +0xf0. An entry's track object is at its +0x70, and the action the track plays
// (fn_7100426c7c tests one against CAIAimAction) is at the track's +0x28. Only the members the callers share
// are spelled out; the names and the layout are placeholders.
//
// Names, layouts and comments in this file: (checked #1412)

#include "base/global/CStrId.h"
#include "base/reflection/CClass.h"
#include "reflected/base/global/timeline/CTrack.h"
#include "types.h"

namespace base::reflection {
class CClass;
}

// What a track plays: a CActionInstance (by reflection) or a class based on it, which vtable slot 3 returns.
// The float at +0x60 is the frame it is at (fn_710006bacc compares it with the start and end of a timeline's
// tracks); fn_7101177ea0 and fn_710070d89c read it.
struct UnkTrackAction {
    void** vtable;
    u8 pad_0x8[0x58];
    f32 field_0x60;

    const base::reflection::CClass* vf_0x18() {
        return reinterpret_cast<const base::reflection::CClass* (*)(UnkTrackAction*)>(vtable[3])(this);
    }
};
static_assert(__builtin_offsetof(UnkTrackAction, field_0x60) == 0x60, "UnkTrackAction placeholder layout");

// A track: the object at +0x70 of a lookup entry.
struct UnkTrack {
    u8 pad_0x0[0x28];
    UnkTrackAction* field_0x28;  // the action it plays; fn_710070d500 returns it
};
static_assert(__builtin_offsetof(UnkTrack, field_0x28) == 0x28, "UnkTrack placeholder layout");

// A value of the two lookups.
struct UnkTrackEntry {
    u8 pad_0x0[0x70];
    UnkTrack* field_0x70;
};
static_assert(__builtin_offsetof(UnkTrackEntry, field_0x70) == 0x70, "UnkTrackEntry placeholder layout");

// Entries by name hash: the layout of base::UnkKeyedValueLookup (base/UnkCloneHelpers.h) with
// plain hashes as keys. Find returns End when the key is missing.
struct UnkTrackLookup {
    UnkTrackEntry** values;
    u64* keys;
    u32 count;

    UnkTrackEntry** End() { return &values[count]; }
    UnkTrackEntry** Find(u64 key) {
        for (u32 i = 0; i < count; ++i)
            if (keys[i] == key)
                return &values[i];
        return End();
    }
};

// The tracks of an actor: the animation tree at +0x40 of the component.
struct UnkTrackSet {
    u8 pad_0x0[0xc8];
    UnkTrackLookup field_0xc8;  // every track
    u8 pad_0xe0[0x10];
    UnkTrackLookup field_0xf0;  // those of nodes with a global weight above zero
};
static_assert(__builtin_offsetof(UnkTrackSet, field_0xc8) == 0xc8, "UnkTrackSet placeholder layout");
static_assert(__builtin_offsetof(UnkTrackSet, field_0xf0) == 0xf0, "UnkTrackSet placeholder layout");

// What the track query fn_710117b08c is given: the class to look for, the timeline track it found (null when
// none; else of exactly that class, so the caller casts it down) and the frame of the action it last looked
// at. When no track plays an action, the query is left as it was.
struct UnkTrackQuery {
    const base::reflection::CClass* cls;
    base::global::timeline::CTrack* result;
    f32 value;
};

// A track with an action's name at +0x18, as far as the callers read it: the sAction of
// CCharClassTweakActionBaseTrack and of CCharClassToStateTrack (both in include/reflected/), the first member
// each adds to CTrack. The callers query CCharClassFireActionTrack, CCharClassShakernautInitAttackTrack and
// CCharClassTweakStealth(End)ActionTrack, based on those two.
struct UnkTrackRecord : base::global::timeline::CTrack {
    base::global::CStrId sAction;
};

struct UnkAnimationComponent {
    u8 pad_0x0[0x40];
    UnkTrackSet* field_0x40;
    u8 pad_0x48[0x38];
    u8 field_0x80[8];  // a PropertyBag: fn_710033187c sets a float in it by name
};
static_assert(__builtin_offsetof(UnkAnimationComponent, field_0x40) == 0x40, "UnkAnimationComponent placeholder layout");
static_assert(__builtin_offsetof(UnkAnimationComponent, field_0x80) == 0x80, "UnkAnimationComponent placeholder layout");

// The action a track plays (its +0x28). The definition is generated (src/lifted/).
UnkTrackAction* fn_710070d500(UnkTrack* track);

// True when the action of one of the tracks at +0xf0 has a timeline track of exactly the class `cls` at its
// frame now (fn_7100c97930; the CCharClass*Track classes, e.g. CCharClassCrazyTrack). False without a track
// set. The definition is generated (src/lifted/).
bool fn_710117b348(UnkAnimationComponent* self, const base::reflection::CClass* cls);

// The frame the action of the track whose name hash is `key` is at (its +0x60), or 0 when there is no such
// entry, track or action. Defined in src/game_hi/CAnimationComponent.cpp.
f32 fn_7101177ea0(UnkAnimationComponent* self, u64 key);
f32 fn_7101177f58(UnkAnimationComponent* self, u64 key);  // an identical copy

// True when one of the tracks at +0xf0 plays the action whose name hash is `id` (fn_710070d7f8 gives the
// name, the CStrId at +0x38 of the action). With `flag` set, tracks whose action has played to its end
// (fn_710070d830) are skipped. False without tracks. The definition is generated (src/lifted/).
bool fn_710117ae38(UnkAnimationComponent* self, u64 id, bool flag);

// The length in seconds of the action of the track whose name hash is `key`, 0 without one (defined in
// src/game_hi/CAnimationComponent.cpp).
f32 fn_7101177e24(UnkAnimationComponent* self, u64 key);
// Sets the time of the action of the first track at +0xc8 (fn_710070d874, fn_7100c95f74): the time, in
// seconds, is in s0, which this declaration leaves out.
void fn_710117ab48(UnkAnimationComponent* self, bool flag);

// Looks, among the actions the tracks at +0xf0 play, for a timeline track of exactly the query's class at the
// action's frame now (fn_7100c979a8). For every action it tries it stores the frame (fn_710070d89c) at +0x10
// and what it found, or null, at +0x8 of the query; it returns true on the first hit. The definition is
// generated (src/lifted/).
bool fn_710117b08c(UnkAnimationComponent* self, UnkTrackQuery* query);
