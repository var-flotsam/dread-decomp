// Unit 1038: drops the weak reference at +0x2d0 when it refers to `target`, as CTunableAIManager's
// fn_7100daaee4 does for its own at +0xbf0.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkTargetRef_6a2444 {
    u8 unk_0x0[0x2d0];
    WeakHandle* field_0x2d0;
};

void fn_71006a2444(UnkTargetRef_6a2444* self, UnkWeakTarget* target) {
    if (!target)
        return;
    WeakHandle* handle = self->field_0x2d0;
    UnkWeakTarget* current = handle ? handle->target : nullptr;
    if (current == target)
        ResetRef(&self->field_0x2d0);
}
