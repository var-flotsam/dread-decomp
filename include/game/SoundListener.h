#pragma once

// What a component gives a playing sound to hear that it is over (the name is inferred: no RTTI, reflected type or
// string names it): an interface without data, at +0x40 of CPositionalSoundComponent and at +0xad0 of
// CAreaSoundComponent, whose own functions fill its virtual table (the second table of each class). fn_7100106024 keeps
// it in the sound, at +0x80; when the sound stops, fn_7100105034 calls its first slot with the sound and clears it.
struct UnkSound;

class SoundListener {
public:
    virtual void OnSoundEnded(UnkSound* sound);  // the name is inferred; both components forget the sound's handle
};
static_assert(sizeof(SoundListener) == 0x8, "SoundListener layout");
