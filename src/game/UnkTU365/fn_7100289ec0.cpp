// Unit 365 (navmesh::CNavMeshGenerator): creates a 0x188-byte object, retains it, appends it to the
// owner's list, then sets its owner (0x10), name (0x20) and the name's key, read from its data (0x18).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/UnkColliderNode.h"
#include "game/UnkManager_7100863a8c.h"
#include "game/logic/collision/CCollider.h"
#include "types.h"

using base::global::CStrId;

struct UnkObj_l289ec0;

struct UnkNameData_l289ec0 {
    u8 pad_0x0[0x30];
    u64 index;  // 0x30
};

struct UnkNameRef_l289ec0 {
    CStrId name;
    UnkNameData_l289ec0* Data() const { return *reinterpret_cast<UnkNameData_l289ec0* const*>(&name); }
};

struct UnkList_l289ec0;
// NON_MATCHING(minor): the same instructions in another order or with other registers; passes tools/equiv_test.py.
UnkObj_l289ec0* fn_7100289ec0(UnkList_l289ec0* list, void* owner, const UnkNameRef_l289ec0* ref) {
    UnkManager_7100863a8c* self = reinterpret_cast<UnkManager_7100863a8c*>(list);
    UnkColliderNode* obj = static_cast<UnkColliderNode*>(AllocateObject(0x188, self->group_alloc_flags));
    fn_7100d36624(reinterpret_cast<UnkObj_71007e44b8*>(obj));
    if (obj) {
        obj->vf_0x18();
        UnkColliderGroupLink* node =
            static_cast<UnkColliderGroupLink*>(self->groups.allocator->Allocate(sizeof(UnkColliderGroupLink), 8,
                                                                               self->groups.flags));
        if (node) {
            node->group = obj;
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
    obj->owner = owner;
    obj->name = ref->name;
    obj->name_key = ref->Data()->index;
    return reinterpret_cast<UnkObj_l289ec0*>(obj);
}
