// Unit 1038: drops the weak handle at +0x2d0 if it points at the given target.
// Names and layouts are placeholders.
#include "game_s2/WeakHandle.h"

struct UnkSelf_6a2444 {
    u8 pad_0x0[0x2d0];
    WeakHandle* field_0x2d0;

    void ClearIf(UnkWeakTarget* target) {
        if (target) {
            if (WeakHandle* handle = field_0x2d0) {
                if (handle->target == target) {
                    if (WeakHandle* held = field_0x2d0) {
                        if (--held->ref_count == 0)
                            held->vf_0x10();
                        field_0x2d0 = nullptr;
                    }
                }
            }
        }
    }
};

void fn_71006a2444(UnkSelf_6a2444* self, UnkWeakTarget* target) {
    self->ClearIf(target);
}
