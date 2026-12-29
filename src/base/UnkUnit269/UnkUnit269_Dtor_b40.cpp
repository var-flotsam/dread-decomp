// Unit 269 of tools/tu_map.py (0x71001ea42c-0x71001ea85c, no reflected class): the destructor of an
// object with an array of 256 entries of 0xa0 bytes at 0x810, each with a member at +0x48 destroyed by
// fn_7100216934 (in reverse order), and its deleting form.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCloneHelpers.h"
#include "game/UnkBoxPool_l1ea5f4.h"
#include "types.h"

struct UnkObject269;

void fn_71001ea4d4(UnkObject269* self) {
    reinterpret_cast<UnkBoxPool_l1ea5f4*>(self)->~UnkBoxPool_l1ea5f4();
}

void fn_71001ea518(UnkObject269* self) {
    reinterpret_cast<UnkBoxPool_l1ea5f4*>(self)->~UnkBoxPool_l1ea5f4();
    fn_7100083c00(self);
}
