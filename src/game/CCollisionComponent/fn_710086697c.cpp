// A collider group read from the collision file (unit 1319, CCollisionComponent): its name, then the
// names of its members, each looked up among the records already read and linked both ways; the
// group is appended to the list of groups.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CRntFile.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/CCollisionComponent.h"
#include "game/UnkColliderNode.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkTU2506.h"
#include "game/UnkTU365.h"
#include "game/UnkTU56.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;

// The collision manager (src/game/CCollisionComponent/fn_7100863a8c.cpp) and the group it creates
// for an owner under a name.
struct UnkManager_7100863a8c;

static inline UnkManager_7100863a8c* GetManager() {
    if (!g_unk_71726a4788) {
        UnkManager_7100863a8c* m = static_cast<UnkManager_7100863a8c*>(AllocateObject(0x6b0, 0x3f));
        fn_7100d46804(m);
        g_unk_71726a4788 = m;
    }
    return g_unk_71726a4788;
}

// The file's reads: a string (its address in the file's buffer) and raw bytes.
struct UnkEntry;
#include "game/UnkBroadphaseObject.h"

struct UnkCollisionComponentOwner {
    u8 pad_0x0[0x10];
    void* owner;
};

// NON_MATCHING(major): fails tools/equiv_test.py --any-kind (2026-12-04). Was minor: the same calls in the same order; the locals sit in other stack slots (the
// frame is 0x10 bytes smaller) and the loops are scheduled differently.
void fn_710086697c(UnkCollisionComponentOwner* self, base::global::CRntFile* stream,
                   base::global::CRntVector<UnkCollisionRecord>* records, base::global::CRntVector<UnkColliderNode*>* groups) {
    const char* name;
    CRntFile_ReadCString(stream, &name);
    UnkManager_7100863a8c* manager = GetManager();
    UnkColliderNode* group;
    {
        CStrId id(name, true);
        group = fn_71008625a0(manager, self->owner, &id);
    }
    fn_7100d35a98(reinterpret_cast<UnkEntry*>(group), 1);
    u32 count = 0;
    CRntFile_Read(stream, &count, 4, 1);
    for (u32 i = 0; i < count; ++i) {
        const char* member;
        CRntFile_ReadCString(stream, &member);
        for (UnkCollisionRecord* r = records->data, *end = r + records->count; r != end; ++r) {
            s64 key;
            {
                CRntString text(member);
                key = text.key;
            }
            const auto& id = *reinterpret_cast<const CStrId*>(&r->field_0x0);
            if (base::reflection::refl_RntStringOf(id).key != key)
                continue;
            if (auto* collider = reinterpret_cast<UnkColliderNode*>(r->field_0x28)) {
                group->children[group->child_count++] = collider;
                collider->parents[collider->parent_count++] = group;
                group->flags |= collider->vf_0x58();
                group->field_0x6b = group->field_0x6b ? true : collider->field_0x6b;
                group->field_0x28 = collider->field_0x28;
            }
            break;
        }
    }
    groups->PushBack(group);
}
