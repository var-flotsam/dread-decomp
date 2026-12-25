#pragma once

// What a component gives a playing sound to hear that it is over and to answer for its owner (the names are inferred:
// no RTTI, reflected type or string names them): an interface without data, at +0x40 of CPositionalSoundComponent and at
// +0xad0 of CAreaSoundComponent, whose own functions fill its virtual table (the second table of each class).
// fn_7100106024 keeps it in the sound, at +0x80.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"

struct UnkSound;

class SoundListener {
public:
    // When the sound ends (fn_71001051f4) or is stopped (fn_7100105034, fn_7100105a80), before it lets go of the
    // listener; both components forget the sound's handle.
    virtual void OnSoundEnded(UnkSound* sound);
    // The name of the actor the component belongs to (CActor's sName), empty without one.
    virtual const base::global::CStrId& GetOwnerName() const;
    // Whether that actor is enabled (CActor's bEnabled and what else fn_710024fbc8 asks of it); the sound's update
    // (fn_71001051f4) ends the sound when it is not.
    virtual bool IsOwnerEnabled() const;
};
static_assert(sizeof(SoundListener) == 0x8, "SoundListener layout");
