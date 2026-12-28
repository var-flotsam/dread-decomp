// CDisplayObjectContainer's unit (unit 2748): the hit test of an Enabled container. Asks the children for the
// object at the point (when the flag at +0x189 is set or the container's vf_0x208 finds the point in it),
// first to last, until one answers (or all of them, the last answer counting, with `all` set); if none does,
// the container's own test (fn_71011cff5c) decides.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/GUI/CDisplayObjectContainer.h"
#include "game/UnkTU2747.h"
#include "types.h"

struct UnkDisplayChild_l1d9e90 {
    void** vtable;

    void* vf_0x210(s32 stage_key, void* point, bool d, bool all, bool f) {
        return reinterpret_cast<void* (*)(UnkDisplayChild_l1d9e90*, s32, void*, bool, bool, bool)>(
            vtable[0x210 / 8])(this, stage_key, point, d, all, f);
    }
};

struct UnkDisplayChildNode_l1d9e90 {
    UnkDisplayChild_l1d9e90* child;    // 0x0
    UnkDisplayChildNode_l1d9e90* next;  // 0x8
};

struct UnkDisplayContainer_l1d9e90 {
    void** vtable;
    u8 pad_0x8[0xac];
    bool enabled;  // 0xb4
    u8 pad_0xb5[0xd4];
    bool field_0x189;  // asks the children whether or not the point is in the container
    u8 pad_0x18a[0x46];
    UnkDisplayChildNode_l1d9e90* children;  // 0x1d0

    bool vf_0x208(void* point) {
        return reinterpret_cast<bool (*)(UnkDisplayContainer_l1d9e90*, void*)>(vtable[0x208 / 8])(
            this, point);
    }
};
static_assert(__builtin_offsetof(UnkDisplayContainer_l1d9e90, children) == 0x1d0, "layout");

void* fn_71011d9e90(UnkDisplayContainer_l1d9e90* self, s32 stage_key, void* point, bool d, bool all, bool f) {
    if (!self->enabled)
        return nullptr;
    if (!self->field_0x189 && !self->vf_0x208(point))
        return nullptr;
    if (UnkDisplayChildNode_l1d9e90* node = self->children) {
        void* found = nullptr;
        do {
            void* hit = node->child->vf_0x210(stage_key, point, d, all, f);
            if (hit)
                found = hit;
            node = node->next;
        } while (node && (!found || all));
        if (found)
            return found;
    }
    return fn_71011cff5c(self, stage_key, point, d, all, f);
}
