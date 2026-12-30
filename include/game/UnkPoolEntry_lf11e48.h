#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkPoolHead_lf11e48;
struct UnkGotoTargetNew;
struct UnkTU1118Object;
struct UnkObject1117_b0202;
struct UnkTU1119Object;
template <class Tail>
struct UnkHandler;
struct UnkBytes3;
struct UnkObject_l702e38;
struct UnkUnit1120Object_b69a4;
struct UnkUnit1125Object_b0187f;

struct UnkPoolEntry_lf11e48 {
    UnkPoolHead_lf11e48* field_0x0;
    UnkGotoTargetNew* field_0x8;
    UnkTU1118Object* field_0x10;
    UnkObject1117_b0202* field_0x18;
    UnkTU1119Object* field_0x20;
    UnkHandler<UnkBytes3>* field_0x28;
    UnkObject_l702e38* field_0x30;
    UnkUnit1120Object_b69a4* field_0x38;
    UnkUnit1125Object_b0187f* field_0x40;
    u32 field_0x48;
    bool field_0x4c;
};
static_assert(__builtin_offsetof(UnkPoolEntry_lf11e48, field_0x4c) == 0x4c, "layout");
