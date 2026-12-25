// Unit 1038 (tools/tu_map.py, no class name): after fn_71006f345c, empties the two lists of refcounted
// pointers at +0x260 and +0x2d8 (count, head, tail, allocator), releasing each pointer and freeing each
// node; returns true.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "game/UnkTU1110.h"
#include "types.h"
#include "base/UnkVtableList.h"

struct UnkU1038Node_A4_b71 {
    base::UnkRefPtrMember ref;
    UnkU1038Node_A4_b71* next;
};

struct UnkU1038List_A4_b71 : base::UnkVtableList<UnkU1038Node_A4_b71> {
    void Clear() {
        for (UnkU1038Node_A4_b71* n = head; n;) {
            UnkU1038Node_A4_b71* cur = n;
            n = n->next;
            cur->ref.~UnkRefPtrMember();
            allocator->Free(cur);
        }
        count = 0;
        head = nullptr;
        tail = nullptr;
    }
};

struct UnkU1038Self_A4_b71 {
    u8 pad_0x0[0x260];
    UnkU1038List_A4_b71 a;  // 0x260
    u8 pad_0x290[0x2d8 - 0x290];
    UnkU1038List_A4_b71 b;  // 0x2d8
};

bool fn_71006a1e04(UnkU1038Self_A4_b71* self) {
    fn_71006f345c(self);
    self->a.Clear();
    self->b.Clear();
    return true;
}
