// CCollisionComponent unit (tools/tu_map.py unit 1319): the collision manager creates a collider group
// for an owner under a name and appends it to its list of groups.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CCollisionComponent.h"
#include "game/UnkColliderNode.h"
#include "game/UnkManager_7100863a8c.h"
#include "types.h"

using base::global::CStrId;

// The collider group's constructor (game::logic::collision::CColliderGroup, 0x330 bytes).
void fn_7100d45754(UnkColliderNode* self);

UnkColliderNode* fn_71008625a0(UnkManager_7100863a8c* self, void* owner, const CStrId* name) {
    UnkColliderNode* group = static_cast<UnkColliderNode*>(AllocateObject(0x330, self->group_alloc_flags));
    fn_7100d45754(group);
    if (group) {
        group->vf_0x18();
        void* mem = self->groups.allocator->Allocate(sizeof(UnkColliderGroupLink), 8, self->groups.flags);
        if (mem) {
            UnkColliderGroupLink* link = static_cast<UnkColliderGroupLink*>(mem);
            link->group = group;
            link->next = nullptr;
            self->groups.PushBack(link);
        }
    }
    // Faithful to the original: the group is written without a null check.
    group->owner = owner;
    group->name = *name;
    group->name_key = name->data->string.key;
    return group;
}
