// Unit 257 of tools/tu_map.py (no class hint): the constructor of its object, the header words of unit
// 245's (src/base/UnkUnit245/UnkUnit245_Ctor_b40.cpp) with a sphere (+0x20, fn_710021685c), zeroed
// words and scales of 1, a text (+0xb0, fn_7100066a14) and 1-scales after it. Names and layouts are
// placeholders.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTU308.h"
#include "game/UnkTextNode257.h"
#include "types.h"

void fn_7100066a14(void*);

// NON_MATCHING(minor): the same instructions in another order or with other registers.
void fn_71001c3cdc(char* self) {
    UnkTextNode257* node = reinterpret_cast<UnkTextNode257*>(self);
    node->field_0x0 = 0;
    node->field_0x8 = 0xffffffff;
    node->field_0x18 = 0;
    node->field_0x10 = nullptr;
    fn_710021685c(&node->field_0x20);
    node->field_0x70 = 0;
    node->layer = nullptr;
    node->font = nullptr;
    node->position = base::math::Vector3(0.0f, 0.0f, 0.0f);
    node->scale = base::math::CVector2D();
    node->field_0x9c[0] = 1.0f;
    node->field_0x9c[1] = 1.0f;
    node->field_0x9c[2] = 1.0f;
    node->field_0x9c[3] = 1.0f;
    fn_7100066a14(&node->text);
    node->field_0x10 = node;
    node->field_0xd0 = 1.0f;
    node->field_0xd4 = 1.0f;
    node->mode = 0;
    node->visible_count = 0;
    asm volatile("" ::: "memory");
    node->field_0xe0 = true;
    node->font_changed = false;
    node->text_changed = false;
    node->field_0xe3 = false;
    node->field_0xe4 = 0x30;
    node->field_0x0 = 0x100000200;
}
