#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTypedRefEntry_f29a0.h"
#include "types.h"

static_assert(sizeof(UnkTypedRefEntry_f29a0) == 0xd8, "UnkTypedRefEntry_f29a0 layout");

// The context stack of unit 94 (base::serialization::CTypedRefWriter's unit): a count and raw storage for the
// entries (the capacity is unknown).
struct UnkTypedRefWriter {
    u32 field_0x0;
    u32 count;
    alignas(8) u8 storage[sizeof(UnkTypedRefEntry_f29a0)];

    UnkTypedRefEntry_f29a0* entries() { return reinterpret_cast<UnkTypedRefEntry_f29a0*>(storage); }
};

// The same object under the name base/reflection/UnkReadTypedValue.h declares fn_71000f29a0 with.
struct UnkTypedRefWriter_ovb0243 : UnkTypedRefWriter {};
