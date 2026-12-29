// CShakernautAIComponent's unit: runs the base's routine fn_71003695fc, then drops the refcounted pointer
// of every 0x20-byte record in the two arrays at +0x14818 and +0x14840.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "game/CBehaviorTreeAIComponent.h"
#include "game/UnkShakernautAI_l6a6eac.h"
#include "types.h"

struct UnkNode_71006ef540;

static inline void ClearRefs(UnkShakArray_A4_b71* a) {
    for (UnkShakRecord_A4_b71 *it = a->data, *end = a->data + a->count; it != end; ++it) {
        if (base::RefCounted* p = it->ref) {
            if (--p->ref_count == 0)
                p->Delete();
            it->ref = nullptr;
        }
    }
}

void CShakernautAIComponent_ReleaseRecordArrayRefs(char* self) {
    fn_71003695fc(reinterpret_cast<UnkNode_71006ef540*>(self));
    auto* ai = reinterpret_cast<UnkShakernautAI_l6a6eac*>(self);
    ClearRefs(&ai->field_0x14818);
    ClearRefs(&ai->field_0x14840);
}
