// Unit 399 (tools/tu_map.py): creates the node a definition describes (an object of the class the
// definition's vf_0x18 gives, when that is an animtree::CAnimTreeControl and has a constructor at
// +0x28), lets the node read the definition (vf_0x38) and appends it to the tree's controls.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkMotionRule.h"
#include "game/UnkNodeTrack_l2d2cac.h"
#include "game/UnkTU1134.h"
#include "game/UnkTU1141.h"
#include "types.h"
#include "game/UnkAnimationComponent.h"
#include "game/animtree/AnimTreeInstance.h"

struct UnkNode_b0249 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38(base::reflection::ReflectedObjectDestructorFirst* def, void* owner);
};

struct UnkClassView_b0249 {
    u8 pad_0x0[0x18];
    u64 size;  // 0x18
    u8 pad_0x20[8];
    void (*construct)(void* node);  // 0x28
};

UnkNode_b0249* fn_71002d5070(animtree::AnimTreeInstance* self, base::reflection::ReflectedObjectDestructorFirst* def) {
    UnkClassView_b0249* cls = reinterpret_cast<UnkClassView_b0249*>(const_cast<base::reflection::CClass*>(def->refl_GetDynamicClass()));
    UnkNode_b0249* node = nullptr;
    if (fn_710009d50c(reinterpret_cast<const base::reflection::CType*>(cls), fn_71002d5cf0()) &&
        cls->construct) {
        node = static_cast<UnkNode_b0249*>(GetDefaultAllocator()->Allocate(cls->size, 8, 0x40));
        if (node)
            cls->construct(node);
    }
    node->vf_0x38(def, self);
    // The node is an animtree::CAnimTreeControl (the class check above); UnkNode_b0249 spells the slot it calls.
    if (node)
        self->controls.PushBack(reinterpret_cast<animtree::CAnimTreeControl*>(node));
    return node;
}

// Unit 399 (tools/tu_map.py): for each component of the list at +0xc8 (count +0xd8) whose track (+0x70) is playing an
// action, hands the track the all-bits flag value (fn_7100714eb4, on its +0x38) and stores its progress (fn_710070d890)
// at +0xa8. Names and layouts are placeholders.

struct UnkTrackHolder_b0249 {
    u8 pad_0x0[0x70];
    UnkTrack* track;  // 0x70
};

struct UnkTrackList_b0249 {
    u8 pad_0x0[0xc8];
    UnkTrackHolder_b0249** items;  // 0xc8
    u8 pad_0xd0[8];
    u32 count;  // 0xd8
};

void fn_71002d596c(UnkTrackList_b0249* self) {
    UnkTrackHolder_b0249** end = self->items + self->count;
    for (UnkTrackHolder_b0249** p = self->items; p != end; ++p) {
        UnkTrack* track = (*p)->track;
        if (!track || !fn_710070d500(track))
            continue;
        auto* node_track = reinterpret_cast<UnkNodeTrack_l2d2cac*>(track);
        void* part = node_track->weights;
        UnkFlags_71007142e8 flags = UnkFlagsAll_71007142e8();
        fn_7100714eb4(part, &flags.bits);
        node_track->time = fn_710070d890(track);
    }
}
