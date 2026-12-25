#pragma once

// A callback in CSpecialEnergyComponent's `on_energy_changed` (the names are inferred: no RTTI, reflected type or
// string names them). fn_7100a20438 hands each the change by value: the setters of the energy (fn_7100a1fa98) and of
// its maximum (fn_7100a1f998) build it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/DeferredSet.h"
#include "types.h"

struct SpecialEnergyChange {
    f32 energy;
    f32 max_energy;
    bool notify;
};
static_assert(sizeof(SpecialEnergyChange) == 0xc, "SpecialEnergyChange layout");

using SpecialEnergyCallback = base::DeferredCallback<SpecialEnergyChange>;
