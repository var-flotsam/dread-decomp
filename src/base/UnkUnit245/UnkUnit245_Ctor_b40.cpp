// Unit 245 of tools/tu_map.py (0x71001bb60c-0x71001bb7cc, no reflected class): the constructor of its
// object, the header words of unit 248's (src/base/UnkUnit248/UnkUnit248.cpp) with a sphere (+0x20,
// fn_710021685c), two scales of 1 and zeroed pointers after it. Names and layouts are placeholders;
// fields are written by offset in the order the original stores them.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTU308.h"
#include "types.h"

struct UnkSphere_71001bb60c {
    u8 pad_0x0[0x50];
};

struct UnkObj_71001bb60c {
    u64 field_0x0;                      // 0x0
    u32 field_0x8;                      // 0x8
    u8 pad_0xc[4];
    void* field_0x10;                   // 0x10
    u32 field_0x18;                     // 0x18
    u8 pad_0x1c[4];
    UnkSphere_71001bb60c field_0x20;    // 0x20
    u8 field_0x70;                      // 0x70
    u8 pad_0x71[3];
    f32 field_0x74;                     // 0x74
    u32 field_0x78;                     // 0x78
    f32 field_0x7c;                     // 0x7c
    u64 field_0x80;                     // 0x80
    u64 field_0x88;                     // 0x88
    u32 field_0x90;                     // 0x90
    u8 pad_0x94[4];
    u64 field_0x98;                     // 0x98
    u64 field_0xa0;                     // 0xa0
    u64 field_0xa8;                     // 0xa8
};

void fn_71001bb60c(char* self) {
    UnkObj_71001bb60c* obj = reinterpret_cast<UnkObj_71001bb60c*>(self);
    obj->field_0x0 = 0;
    obj->field_0x8 = 0xffffffff;
    obj->field_0x18 = 0;
    obj->field_0x10 = nullptr;
    fn_710021685c(&obj->field_0x20);
    obj->field_0x70 = 0;
    obj->field_0x74 = 1.0f;
    obj->field_0x78 = 0;
    obj->field_0x7c = 1.0f;
    obj->field_0x80 = 0;
    obj->field_0x88 = 0;
    obj->field_0x90 = 2;
    obj->field_0x98 = 0;
    obj->field_0xa0 = 0;
    obj->field_0xa8 = 0;
    obj->field_0x10 = obj;
    obj->field_0x0 = 0x100004000;
}
