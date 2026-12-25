// Unit 248 of tools/tu_map.py (0x71001bc2dc-0x71001bcb3c): the constructor of its object, a 0xe8-byte
// record holding a sphere (+0x20, fn_710021685c) and a 0x5c-byte init record (+0x84), with an
// owner link to itself at +0x10. Names and layouts are placeholders; fields are written by offset
// in the order the original stores them.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkInitRecord_0x5c.h"
#include "game/UnkTU308.h"
#include "types.h"

struct UnkSphere_71001bc2dc {
    u8 pad_0x0[0x50];
};

struct UnkInitRecord_71001bc2dc {
    u8 pad_0x0[0x5c];
};

struct UnkObject_71001bc2dc {
    u64 field_0x0;                       // 0x0
    u32 field_0x8;                       // 0x8
    u8 pad_0xc[4];
    UnkObject_71001bc2dc* field_0x10;    // 0x10
    u32 field_0x18;                      // 0x18
    u8 pad_0x1c[4];
    UnkSphere_71001bc2dc field_0x20;     // 0x20
    u8 field_0x70;                       // 0x70
    u8 pad_0x71[7];
    u64 field_0x78;                      // 0x78
    u16 field_0x80;                      // 0x80
    u8 field_0x82;                       // 0x82
    u8 pad_0x83[1];
    UnkInitRecord_71001bc2dc field_0x84; // 0x84
    u8 field_0xe0;                       // 0xe0
    u8 pad_0xe1[7];
};

void fn_71001bc2dc(char* self) {
    UnkObject_71001bc2dc* object = reinterpret_cast<UnkObject_71001bc2dc*>(self);
    object->field_0x0 = 0;
    object->field_0x8 = 0xffffffff;
    object->field_0x18 = 0;
    object->field_0x10 = nullptr;
    fn_710021685c(&object->field_0x20);
    object->field_0x80 = 0x100;
    object->field_0x70 = 0;
    object->field_0x78 = 0;
    object->field_0x82 = 1;
    fn_7100025624(&object->field_0x84);
    object->field_0xe0 = 0;
    object->field_0x10 = object;
    object->field_0x0 = 0x80000000020;
}
