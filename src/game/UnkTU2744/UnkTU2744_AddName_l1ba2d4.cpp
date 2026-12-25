// Unit 2744 (gui manager): adds a name to the root's list of names unless it is already listed.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkLinkedList.h"
#include "base/UnkNamedRegistry.h"
#include "base/global/CRntString.h"
#include "game/UnkTU57.h"
#include "types.h"

struct UnkGuiRoot;
using base::global::CRntString;

struct UnkNameNode_l1ba2d4 {
    base::UnkNamedEntry name;
    UnkNameNode_l1ba2d4* next;
};

// The root's tail, which the placeholder UnkGuiRoot does not cover.
struct UnkGuiRootNames_l1ba2d4 {
    u8 pad_0x0[0xd70];
    base::UnkLinkedList<UnkNameNode_l1ba2d4> names;
};

void fn_71011ba2d4(UnkGuiRoot* root, const CRntString& name) {
    auto* self = reinterpret_cast<UnkGuiRootNames_l1ba2d4*>(root);
    auto* key = reinterpret_cast<const UnkCompared_0x30*>(&name);
    for (auto* n = self->names.head; n; n = n->next)
        if (fn_710007f120(reinterpret_cast<const UnkCompared_0x30*>(n), key))
            return;
    auto* node = static_cast<UnkNameNode_l1ba2d4*>(
        self->names.allocator->Allocate(sizeof(UnkNameNode_l1ba2d4), 8, self->names.flags));
    if (!node)
        return;
    CRntString_CopyConstruct(&node->name, reinterpret_cast<const base::UnkNamedEntry*>(&name));
    node->next = nullptr;
    if (self->names.count == 0) {
        self->names.head = self->names.tail = node;
        self->names.count = 1;
    } else {
        self->names.tail->next = node;
        node->next = nullptr;
        self->names.tail = node;
        ++self->names.count;
    }
}
