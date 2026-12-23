// CAutsharpAIComponent unit: lets go of the wall. Unless `check` asks to stay while the owner plays the release
// animation or something tagged is in reach, it clears the hold and switches the collider. Names and layouts are
// placeholders.
#include "base/UnkCountedArray.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "game/CAnimationComponent.h"
#include "game/CCharacterMovement.h"
#include "game/UnkActor.h"
#include "game/UnkGameManager.h"
#include "game/UnkLavaDropsShape_A2_b71.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU437.h"
#include "game/UnkXformNode.h"
#include "game_s2/UnkRefObject.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector2D;
using base::math::CVector3D;

struct UnkCollisionContainer;
void fn_71008635a4(UnkCollisionContainer* self, const CStrId* id, const u32* extra);

__attribute__((visibility("hidden"))) extern CStrId g_unk_71726bee48;  // the collider to switch to
__attribute__((visibility("hidden"))) extern const u8 g_unk_7101649264[];  // the query circle's source
extern void* g_unk_7101a2e230[];  // vtable of the reach query's visitor

struct UnkTag_l3c9b7c {
    u8 pad_0x0[0x18];
    u64 hash;  // 0x18
};

struct UnkTagged_l3c9b7c {
    u8 pad_0x0[0x164];
    base::UnkCountedArray<UnkTag_l3c9b7c*, 16> tags;  // 0x164
};

struct UnkHitSource_l3c9b7c : UnkRefObject {
    UnkTagged_l3c9b7c* object;  // 0x10
};

static inline void ReleaseRef_l3c9b7c(UnkRefObject* p) {
    if (p && --p->ref_count == 0)
        p->vf_0x10();
}

struct UnkHit_l3c9b7c {
    UnkHitSource_l3c9b7c* first;
    UnkRefObject* second;
    u8 pad_0x10[0x38];
};
static_assert(sizeof(UnkHit_l3c9b7c) == 0x48, "hit");

// The hits of one query (vtable g_unk_7101a23c58).
struct UnkHitList_l3c9b7c {
    void** vtable;
    base::UnkCountedArray<UnkHit_l3c9b7c, 64> hits;  // 0x8

    UnkHitList_l3c9b7c() {
        vtable = g_unk_7101a23c58 + 2;
        hits.count = 0;
    }
    ~UnkHitList_l3c9b7c() {
        vtable = g_unk_7101a23c58 + 2;
        for (u64 i = 0; i < hits.count; i++) {
            ReleaseRef_l3c9b7c(hits.begin()[i].second);
            ReleaseRef_l3c9b7c(hits.begin()[i].first);
        }
    }
};

// The query's visitor (vtable g_unk_7101a2e230): the hits, and where the query was made from.
struct UnkHitVisitor_l3c9b7c : UnkHitList_l3c9b7c {
    base::math::Vector3 origin;  // 0x120c
    u64 field_0x1218;
    u32 field_0x1220;

    UnkHitVisitor_l3c9b7c(const base::math::Vector3& from) : origin(from), field_0x1218(0), field_0x1220(0) {
        vtable = g_unk_7101a2e230 + 2;
    }
};
static_assert(__builtin_offsetof(UnkHitVisitor_l3c9b7c, origin) == 0x120c, "visitor");

struct UnkOwner_l3c9b7c {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
    u8 pad_0x94[0x218 - 0x94];
    void* movement;  // 0x218
    u8 pad_0x220[0x80];
    UnkCollisionContainer* collision;  // 0x2a0
};
static_assert(__builtin_offsetof(UnkOwner_l3c9b7c, collision) == 0x2a0, "owner");

struct UnkAutsharpAI_b0117 {
    u8 pad_0x0[0x30];
    UnkOwner_l3c9b7c* owner;  // 0x30
    u8 pad_0x38[0x14760 - 0x38];
    CVector3D facing;  // 0x14760
    u8 pad_0x1476c[0x14780 - 0x1476c];
    bool field_0x14780;
    u8 pad_0x14781[0x147a9 - 0x14781];
    bool holding;  // 0x147a9
};
static_assert(__builtin_offsetof(UnkAutsharpAI_b0117, holding) == 0x147a9, "layout");


static inline bool HasTag_l3c9b7c(UnkTagged_l3c9b7c* object) {
    bool found = false;
    for (UnkTag_l3c9b7c **it = object->tags.begin(), **end = object->tags.end(); it != end; ++it) {
        found |= (*it)->hash == 0xeca5efb02baf9968;
        if (found)
            break;
    }
    return found;
}

// Whether something tagged is within the actor's reach ahead of it.
static inline bool TagInReach_l3c9b7c(UnkAutsharpAI_b0117* self) {
    UnkOwner_l3c9b7c* owner = self->owner;
    base::math::Vector3 pos = owner->xform.GetTranslation();
    CVector3D ahead{self->facing.x + pos.x, self->facing.y + pos.y, self->facing.z + pos.z};
    UnkLavaDropsShape_A2_b71 shape(g_unk_7101649264, fn_7100977b20(owner->movement));
    base::math::Matrix44 xf;
    xf.m[0] = 1.0f;
    xf.m[1] = 0.0f;
    xf.m[2] = 0.0f;
    xf.m[3] = 0.0f;
    xf.m[4] = 0.0f;
    xf.m[5] = 0.0f;
    xf.m[6] = 1.0f;
    xf.m[7] = 0.0f;
    xf.m[8] = 0.0f;
    xf.m[9] = 0.0f;
    xf.m[10] = 1.0f;
    xf.m[11] = 0.0f;
    xf.m[12] = 0.0f;
    xf.m[13] = 0.0f;
    xf.m[14] = 0.0f;
    xf.m[15] = 1.0f;
    xf.m[3] = pos.x;
    xf.m[7] = pos.y;
    xf.m[11] = pos.z;
    UnkHitVisitor_l3c9b7c visitor(pos);
    UnkTree* tree = static_cast<UnkTree*>(g_unk_7101d47310->field_0x608->field_0x820);
    CVector3D delta{ahead.x - pos.x, ahead.y - pos.y, ahead.z - pos.z};
    CVector2D dir;
    fn_710007b430(&dir, &delta);
    QueryCollisionTreeForTransformedShapeOverlaps(tree, 0x20, reinterpret_cast<UnkShape*>(&shape),
                                                  reinterpret_cast<const UnkMtx44*>(&xf), &visitor, 0);
    for (UnkHit_l3c9b7c *it = visitor.hits.begin(), *end = visitor.hits.end(); it != end; ++it) {
        if (HasTag_l3c9b7c(it->first->object))
            return true;
    }
    return false;
}

void fn_71003c9b7c(UnkAutsharpAI_b0117* self, bool check) {
    UnkCollisionContainer* collision;
    if (check && !self->field_0x14780) {
        UnkAnimationComponent* anim = static_cast<UnkAnimationComponent*>(
            fn_7100d7c990(reinterpret_cast<UnkActor*>(self->owner))->field_0x220);
        if (!(anim && fn_7101177ae8(anim, 0xf4061ff25a2163d6)->data->Key() == 0x34fb0ed603175553)) {
            if (!TagInReach_l3c9b7c(self))
                return;
        }
        self->holding = false;
        collision = self->owner->collision;
        if (!collision)
            return;
    } else {
        collision = self->owner->collision;
        self->holding = false;
    }
    u32 flags = 0x100;
    fn_71008635a4(collision, &g_unk_71726bee48, &flags);
}
