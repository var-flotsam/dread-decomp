#pragma once

// A collider as CCollisionComponent (unit 1319) uses it, and the list of the groups it is in.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkCollisionNode_ovb0107;

// The groups a collider is in: a count followed directly by the pointers.
struct UnkNodeList_ovb0107 {
    u32 count;

    UnkCollisionNode_ovb0107** begin() {
        return reinterpret_cast<UnkCollisionNode_ovb0107**>(reinterpret_cast<char*>(this) + 4);
    }
    UnkCollisionNode_ovb0107** end() { return begin() + count; }
};

struct UnkCollisionNode_ovb0107 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual u32 vf_0x58();
    virtual void vf_0x60(u32 flags);
    u8 unk_0x8[0x15c];
    UnkNodeList_ovb0107 parents;  // 0x164
};
