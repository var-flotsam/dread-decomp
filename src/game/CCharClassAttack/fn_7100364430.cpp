// Destructor of an object holding an array of owned objects and five string ids: deletes the
// owned objects, releases the string ids, then frees the array.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "UnkClone.h"
#include "game/CCharClassAttack.h"
#include "game/UnkVtable_7101a24158.h"
#include "base/UnkCloneHelpers.h"
#include "base/UnkDestructors.h"

struct UnkTag_fn_7100364430;

struct UnkObject_7100364430 {
    char* vtable;
    UnkCloneOwnerVec<UnkTag_fn_7100364430> items;  // freed last
    base::UnkStrIdMember field_0x30;
    base::UnkStrIdMember field_0x38;
    u64 field_0x40[8];
    base::UnkStrIdMember field_0x80;
    base::UnkStrIdMember field_0x88;
    u64 field_0x90[7];
    base::UnkStrIdMember field_0xc8;

    __attribute__((always_inline)) ~UnkObject_7100364430() {
        vtable = g_unk_7101a24158 + 0x10;
        items.v.Clear();
    }
};

void fn_7100364430(UnkObject_7100364430* self) {
    self->~UnkObject_7100364430();
}
