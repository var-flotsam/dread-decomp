// Unit 269 of tools/tu_map.py (0x71001ea42c-0x71001ea85c, no reflected class): the constructor of the object
// src/base/UnkUnit269/UnkUnit269_Dtor_b40.cpp destroys: the vtable and a flag, then 256 entries of 0xa0
// bytes (an identity matrix at 0x818 and a sphere at 0x858 each, built by fn_710021685c, and a -1 index after it), and the
// words after them. Names and layouts are placeholders.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "game/UnkBoxPool_l1ea5f4.h"
#include "game/UnkTU269.h"
#include "game/UnkTU308.h"
#include "types.h"

void fn_71001ea42c(char* object) {
    UnkBoxPool_l1ea5f4* self = reinterpret_cast<UnkBoxPool_l1ea5f4*>(object);
    self->vtable = g_unk_7101a1ee90 + 0x10;
    self->enabled = true;
    for (UnkBoxEntry269& entry : self->entries) {
        base::math::Matrix44& m = entry.matrix;
        m = base::math::Matrix44();
        m.m[15] = 1.0f;
        m.m[10] = 1.0f;
        m.m[5] = 1.0f;
        m.m[0] = 1.0f;
        fn_710021685c(&entry.sphere);
        entry.model = nullptr;
        entry.field_0x98 = -1;
    }
    self->models.count = 0;
    self->field_0xb810 = 0;
    self->seen_count = 0;
    self->box_count = 0;
    self->locked = false;
}
