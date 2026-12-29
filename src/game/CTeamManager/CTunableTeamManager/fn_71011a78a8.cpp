// Destructors (complete and deleting) of three objects that each hold a list of reference nodes:
// restore the vtable, release each node's reference and free the node through the list's
// allocator, then empty the list (the deleting ones free the object instead).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "game/CRodotukSuckAttack.h"
#include "game/CTeamManager/CTunableTeamManager.h"
#include "game/UnkRefList.h"
#include "game/UnkRefListOwner.h"
#include "game/UnkRefObj_011a78a8.h"
#include "game/UnkRef_011a78a8.h"
#include "game/UnkTU2744.h"
#include "game/UnkTU852.h"
#include "types.h"

struct UnkRefNode_0x18 {
    UnkRef_011a78a8 ref;
    u64 field_0x8;
    UnkRefNode_0x18* next;
};

struct UnkRefNode_0x10 {
    UnkRef_011a78a8 ref;
    UnkRefNode_0x10* next;
};

using UnkOwnerA = UnkRefListOwner<g_unk_7101cb5608, UnkRefNode_0x18, 0>;
using UnkOwnerB = UnkRefListOwner<g_unk_7101cb5668, UnkRefNode_0x18, 8>;
using UnkOwnerC = UnkRefListOwner<g_unk_7101cb58e8, UnkRefNode_0x10, 8>;

void fn_71011a78a8(UnkOwnerA& self) {
    self.~UnkOwnerA();
}

void fn_71011a793c(UnkOwnerA& self) {
    delete &self;
}

void fn_71011a7b90(UnkOwnerB& self) {
    self.~UnkOwnerB();
}

void fn_71011a7c24(UnkOwnerB& self) {
    delete &self;
}

void fn_71011bbd2c(UnkOwnerC& self) {
    self.~UnkOwnerC();
}

void fn_71011bbdc0(UnkOwnerC& self) {
    delete &self;
}

// The same destructors in two other units, the allocator right after the tail, with their own
// vtables: fn_710059d82c and fn_710059d8c0, fn_710066a41c and fn_710066cad0.

using UnkOwnerD = UnkRefListOwner<g_unk_7101a4d918, UnkRefNode_0x10, 0>;
using UnkOwnerE = UnkRefListOwner<g_unk_7101a5db18, UnkRefNode_0x10, 0>;

void fn_710059d82c(UnkOwnerD& self) {
    self.~UnkOwnerD();
}

void fn_710059d8c0(UnkOwnerD& self) {
    delete &self;
}

void fn_710066a41c(UnkOwnerE& self) {
    self.~UnkOwnerE();
}

void fn_710066cad0(UnkOwnerE& self) {
    delete &self;
}
