// Unit 46 of tools/tu_map.py: the deleting destructor of the object holding the flat map of
// src/base/input/UnkInputMap_Dtor_A1_b76.cpp (vtable unk_7101a1a2b0): frees every value, the two arrays, then itself.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/UnkMap_7101a1a2b0.h"
#include "game/UnkTU46.h"
#include "types.h"

struct UnkInputMapB0232;

void fn_710006dcfc(UnkInputMapB0232* map) {
    auto* self = reinterpret_cast<UnkMap_7101a1a2b0*>(map);
    self->vtable = reinterpret_cast<char*>(g_unk_7101a1a2b0) + 0x10;
    if (self->values && self->count)
        for (u64 i = 0; i < self->count; ++i)
            self->values[i].Free();
    self->count = 0;
    if (self->keys)
        self->allocator->Free(self->keys);
    if (self->values)
        self->allocator->Free(self->values);
    __builtin_operator_delete(self);
}
