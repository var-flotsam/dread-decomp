// Unit 365 (navmesh::CNavMeshGenerator): creates a 0x188-byte object, retains it, appends it to the
// owner's list, then sets its owner (0x10), name (0x20) and the name's key, read from its data (0x18).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/UnkColliderNode.h"
#include "game/UnkManager_7100863a8c.h"
#include "game/logic/collision/CCollider.h"
#include "types.h"

using base::global::CStrId;

UnkColliderNode* fn_7100289ec0(UnkManager_7100863a8c* self, void* owner, const CStrId* name) {
    UnkColliderNode* obj = static_cast<UnkColliderNode*>(AllocateObject(0x188, self->group_alloc_flags));
    fn_7100d36624(reinterpret_cast<UnkObj_71007e44b8*>(obj));
    if (obj) {
        obj->vf_0x18();
        void* mem = self->groups.allocator->Allocate(sizeof(UnkColliderGroupLink), 8, self->groups.flags);
        if (mem) {
            UnkColliderGroupLink* link = static_cast<UnkColliderGroupLink*>(mem);
            link->group = obj;
            link->next = nullptr;
            self->groups.PushBack(link);
        }
    }
    obj->owner = owner;
    obj->name = *name;
    obj->name_key = name->data->string.key;
    return obj;
}
