// A list of candidate targets kept as weak handles (translation unit 1038 of data/tu_map.csv, next
// to CScourgeLifeComponent's unit; no reflected class of its own). fn_71006a1ef0 picks, from the
// candidates whose CScourgeAIComponent ranks highest, the one the object follows (unless its
// current one is still held), then empties the list.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAttackComponent.h"
#include "game/UnkScourgeTargetList.h"
#include "game/UnkTU2523.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

// The candidate's CScourgeAIComponent: its rank at 0x1124.
struct UnkScourgeAIComponent : base::reflection::ReflectedObject {
    u8 unk_0x8[0x111c];
    f32 rank;
};

// What a weak handle refers to, as far as this unit reads it.
struct UnkScourgeTarget {
    u8 unk_0x0[0x240];
    UnkScourgeAIComponent* ai;
    u8 unk_0x248[0x30];
    void* field_0x278;  // fn_7101136308 says whether it holds the target
};

static inline UnkScourgeTarget* TargetOf(WeakHandle* handle) {
    return reinterpret_cast<UnkScourgeTarget*>(handle->target);
}

// The caller passes the frame time (s0), as to the updates beside this one; nothing here uses it, and
// the original leaves it untouched up to its virtual calls (tools/forwarded_args.py).
void fn_71006a1ef0(UnkScourgeTargetList* self, f32 /*dt*/) {
    WeakHandle* current = self->current;
    if (!(current && current->target && TargetOf(current)->field_0x278 &&
          fn_7101136308(TargetOf(current)->field_0x278))) {
        f32 best = -3.4028235e+38f;
        for (UnkRefNode_l59cecc* node = self->field_0x2d8.head; node; node = node->next) {
            WeakHandle* handle = static_cast<WeakHandle*>(node->ref.ptr);
            if (!handle)
                continue;
            ++handle->ref_count;
            if (handle->target) {
                UnkScourgeAIComponent* ai = TargetOf(handle)->ai;
                if (ai && fn_710009d50c(ai->refl_GetDynamicClass(), fn_710069ef44()) && ai->rank > best) {
                    f32 rank = ai->rank;
                    AssignRef(&self->current, fn_7100d78378(handle->target));
                    best = rank;
                }
            }
            if (--handle->ref_count == 0)
                handle->vf_0x10();
        }
    }
    for (UnkRefNode_l59cecc* node = self->field_0x2d8.head; node;) {
        UnkRefNode_l59cecc* next = node->next;
        if (WeakHandle* handle = static_cast<WeakHandle*>(node->ref.ptr)) {
            if (--handle->ref_count == 0)
                handle->vf_0x10();
        }
        self->field_0x2d8.allocator->Free(node);
        node = next;
    }
    self->field_0x2d8.count = 0;
    self->field_0x2d8.head = nullptr;
    self->field_0x2d8.tail = nullptr;
}
