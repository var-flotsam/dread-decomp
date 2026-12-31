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

static inline UnkColliderNode* CreateGroup(UnkManager_7100863a8c* manager, void* owner, CStrId name) {
    return fn_71008625a0(manager, owner, &name);
}

static inline bool HasName(const UnkCollisionRecord& record, CRntString name) {
    const CStrId& id = reinterpret_cast<const CStrId&>(record.field_0x0);
    return base::reflection::refl_RntStringOf(id).key == name.key;
}

static inline void Link(UnkColliderNode* group, UnkColliderNode* collider) {
    group->children.begin()[group->children.count] = collider;
    ++group->children.count;
    collider->parents.begin()[collider->parents.count] = group;
    ++collider->parents.count;
}

void fn_710086697c(UnkCollisionComponentOwner* self, base::global::CRntFile* stream,
                   base::global::CRntVector<UnkCollisionRecord>* records, base::global::CRntVector<UnkColliderNode*>* groups) {
    const char* name;
    CRntFile_ReadCString(stream, &name);
    UnkManager_7100863a8c* manager = GetManager();
    UnkColliderNode* group = CreateGroup(manager, self->owner, CStrId(name, true));
    fn_7100d35a98(reinterpret_cast<UnkEntry*>(group), 1);
    u32 count = 0;
    CRntFile_Read(stream, &count, 4, 1);
    for (u32 i = 0; i < count; ++i) {
        const char* member;
        CRntFile_ReadCString(stream, &member);
        for (UnkCollisionRecord* r = records->begin(); r != records->end(); ++r) {
            if (!HasName(*r, CRntString(member)))
                continue;
            if (auto* collider = reinterpret_cast<UnkColliderNode*>(r->field_0x28)) {
                Link(group, collider);
                group->flags = group->flags | collider->vf_0x58();
                bool flag = group->field_0x6b;
                if (!flag)
                    flag = collider->field_0x6b;
                group->field_0x6b = flag;
                group->field_0x28 = collider->field_0x28;
            }
            break;
        }
    }
    groups->PushBack(group);
}
