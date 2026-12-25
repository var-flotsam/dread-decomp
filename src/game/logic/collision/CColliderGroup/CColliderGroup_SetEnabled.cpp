// game::logic::collision::CColliderGroup (unit 2504 of tools/tu_map.py, the name from reflection):
// sets the flag at +0x28. When the group is registered with an owner (+0x30) whose tracking flag
// (+0x6a) is set, it is removed from the owner (fn_7100d5ac50) before the change and added back
// (fn_7100d5a304) after it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTU2510.h"
#include "types.h"

struct UnkStruct_7100861148_Collider;
struct UnkTracker_71008618cc;
struct ReflectedObject;
void fn_7100d5a304(UnkTracker_71008618cc* self, ReflectedObject* group);

struct UnkColliderGroupFlags {
    u8 unk_0x0[0x28];
    bool flag;
    u8 pad_0x29[0x7];
    void* owner;
    u8 unk_0x38[0x32];
    bool tracked;
};

void fn_7100d45a84(UnkColliderGroupFlags* self, bool value) {
    if (self->flag == value)
        return;
    void* owner = self->owner;
    if (owner && self->tracked) {
        fn_7100d5ac50(owner, (UnkStruct_7100861148_Collider*)self);
        self->flag = value;
        fn_7100d5a304((UnkTracker_71008618cc*)owner, (ReflectedObject*)self);
        return;
    }
    self->flag = value;
}
