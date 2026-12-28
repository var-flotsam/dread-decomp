// CShotManager::CTunableShotManager unit: move constructor of an iterator value (64-bit index)
// whose 0x40-byte element is moved out of line.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

void fn_7100edb95c(void* self, void* other);

struct UnkMovedElem_edc93c {
    u64 words[8];
};

struct UnkIterRef_edc93c {
    u64* index;
    UnkMovedElem_edc93c* element;
};

struct UnkIterValue_edc93c {
    union {
        struct {
            u64 index;
            UnkMovedElem_edc93c element;
        } value;
        UnkIterRef_edc93c ref;
    };
    s32 state;  // 0 empty, 1 owns `value`, 2 refers through `ref`
};

void fn_7100edc93c(UnkIterValue_edc93c* dst, UnkIterValue_edc93c* src) {
    dst->state = 0;
    if (src->state == 1) {
        dst->state = 1;
        dst->value.index = src->value.index;
        fn_7100edb95c(&dst->value.element, &src->value.element);
    } else if (src->state == 2) {
        dst->state = 1;
        UnkIterRef_edc93c r = src->ref;
        dst->value.index = *r.index;
        fn_7100edb95c(&dst->value.element, r.element);
    }
}
