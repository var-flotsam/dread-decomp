// Creates a 0x188-byte object, retains it and appends it to the owner's list, then sets its
// owner pointer (0x10), name (0x20) and an index (0x18). Returns the object.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/UnkManager_7100863a8c.h"
#include "game/logic/collision/CCollider.h"
#include "types.h"

using base::global::CStrId;

struct UnkObj_71007e44b8 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();  // adds a reference

    u8 unk_0x8[0x8];
    void* owner;  // 0x10
    u64 index;    // 0x18
    CStrId name;  // 0x20
};

struct UnkStruct_71007e44b8;
UnkObj_71007e44b8* fn_71007e44b8(UnkStruct_71007e44b8* list, void* owner, const CStrId* name, u32 index) {
    UnkManager_7100863a8c* self = reinterpret_cast<UnkManager_7100863a8c*>(list);
    UnkObj_71007e44b8* obj = static_cast<UnkObj_71007e44b8*>(AllocateObject(0x188, self->group_alloc_flags));
    fn_7100d36624(obj);
    if (obj) {
        obj->vf_0x18();
        UnkColliderGroupLink* node =
            static_cast<UnkColliderGroupLink*>(self->groups.allocator->Allocate(sizeof(UnkColliderGroupLink), 8,
                                                                               self->groups.flags));
        if (node) {
            node->group = reinterpret_cast<UnkColliderNode*>(obj);
            node->next = nullptr;
            if (self->groups.count == 0) {
                self->groups.head = node;
                self->groups.tail = node;
            } else {
                self->groups.tail->next = node;
                node->next = nullptr;
                self->groups.tail = node;
            }
            ++self->groups.count;
        }
    }
    u64 idx = index;
    obj->owner = owner;
    obj->name = *name;
    obj->index = idx;
    return obj;
}
