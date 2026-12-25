// From unit 32 of tools/tu_map.py (0x71000255c4-0x7100027774): the destructor of a node of a
// transform hierarchy (0xd0 bytes, embedded by the classes of src/base/UnkTaggedObjectDtors.cpp): the
// parent at +0x0, the first child at +0x8, the previous and next siblings at +0x10 and +0x18, the
// slot at +0xc4 (-1 when detached; the parent counts the negative ones at +0xc8) and a flag at
// +0xcc. It leaves its parent and detaches every child; fn_71000257e0 only leaves the parent (with
// `reset`, after resetting its transform at +0x28 and updating it). fn_710002589c moves a node under another
// parent, with an optional local matrix at +0x84.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "game/UnkTU32.h"
#include "game/UnkTU54.h"
#include "types.h"

struct UnkTransformNode {
    UnkTransformNode* parent;      // +0x0
    UnkTransformNode* first;       // +0x8
    UnkTransformNode* prev;        // +0x10
    UnkTransformNode* next;        // +0x18
    u8 unk_0x20[0x64];
    u32 local[16];                 // +0x84: the matrix the node sits at under its parent, when `attached`
    s32 slot;                      // +0xc4
    s32 count;                     // +0xc8
    bool attached;                 // +0xcc
    bool field_0xcd;               // when set, a child's arrival updates the node (fn_7100025d10)
};

// Links are written as raw words: the original reloads the node's own links after each one.
static inline void StoreLink(UnkTransformNode** link, UnkTransformNode* value) {
    __builtin_memcpy(link, &value, sizeof(value));
}

static inline void Clear(UnkTransformNode* node) {
    node->parent = nullptr;
    node->attached = false;
    node->prev = nullptr;
    node->next = nullptr;
    node->slot = -1;
}

static inline void Unlink(UnkTransformNode* self) {
    UnkTransformNode* prev = self->prev;
    UnkTransformNode* next = self->next;
    if (prev) {
        StoreLink(&prev->next, next);
        if (UnkTransformNode* after = self->next) {
            UnkTransformNode* before = self->prev;
            StoreLink(&after->prev, before);
        }
    } else {
        if (next)
            StoreLink(&next->prev, prev);
        UnkTransformNode* first = self->next;
        StoreLink(&self->parent->first, first);
    }
}

void DetachTreeNodeFromParentAndChildren(void* member) {
    UnkTransformNode* self = static_cast<UnkTransformNode*>(member);
    if (self->parent) {
        Unlink(self);
        if (self->slot < 0)
            --self->parent->count;
        Clear(self);
    } else if (!self->first) {
        return;
    }
    for (UnkTransformNode* child = self->first; child;) {
        UnkTransformNode* next = child->next;
        Clear(child);
        child = next;
    }
    self->first = nullptr;
    self->count = 0;
}

// Resets the transform record at +0x28 (base/UnkInitRecord_0x5c.h's layout) and updates the node.
bool fn_7100025bd0(UnkTransformNode* node);

void fn_71000257e0(UnkTransformNode* self, bool reset) {
    if (!self->parent)
        return;
    Unlink(self);
    if (reset) {
        ResetXformToIdentity(self->unk_0x20 + 0x8);
        fn_7100025bd0(self);
    }
    if (self->slot < 0)
        --self->parent->count;
    Clear(self);
}

// Moves the node (the member at `link`) under `target` in `mode`'s slot: it leaves its parent first (its transform
// reset and updated), then goes first among the new parent's children, keeping `extra` as its local matrix when
// that is not the identity. Whether the parent changed.
// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
bool fn_710002589c(void* link, UnkLinkTarget127_b66a1* target, u32 mode, void* extra) {
    UnkTransformNode* self = static_cast<UnkTransformNode*>(link);
    UnkTransformNode* parent = reinterpret_cast<UnkTransformNode*>(target);
    s32 slot = mode;
    if (self->parent == parent)
        return false;
    if (self->parent) {
        Unlink(self);
        ResetXformToIdentity(self->unk_0x20 + 0x8);
        fn_7100025bd0(self);
        if (self->slot < 0)
            --self->parent->count;
        Clear(self);
    }
    if (!parent) {
        s32 none = -1;
        self->parent = nullptr;
        self->attached = false;
        self->slot = none;
        self->prev = nullptr;
        self->next = nullptr;
        return true;
    }
    self->parent = parent;
    UnkTransformNode* first = parent->first;
    self->prev = nullptr;
    self->next = first;
    StoreLink(&parent->first, self);
    if (UnkTransformNode* after = self->next)
        after->prev = self;
    const base::math::Matrix44* matrix = static_cast<const base::math::Matrix44*>(extra);
    if (matrix) {
        bool identity = fn_7100076a5c(matrix);
        self->attached = !identity;
        if (__builtin_expect(!identity, 0)) {
            base::math::CopyMatrix(reinterpret_cast<base::math::Matrix44*>(self->local), *matrix);
            self->slot = slot;
        } else {
            self->slot = slot;
        }
    } else {
        self->attached = false;
        self->slot = slot;
    }
    if (slot < 0)
        ++parent->count;
    if (parent->field_0xcd)
        fn_7100025d10(reinterpret_cast<UnkUnit32Object_b65a1*>(parent));
    return true;
}
