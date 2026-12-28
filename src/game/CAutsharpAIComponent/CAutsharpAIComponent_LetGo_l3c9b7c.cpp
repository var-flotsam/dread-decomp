// CAutsharpAIComponent unit: lets go of the wall. Unless `check` asks to stay while the owner's target plays the
// release animation or something tagged is in reach, it clears the hold (+0x147a9) and switches the collider.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCountedArray.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/Matrix44.h"
#include "game/CAnimationComponent.h"
#include "game/CCharacterMovement.h"
#include "game/CCollisionComponent.h"
#include "game/UnkActor.h"
#include "game/UnkAutsharpAI_b0117.h"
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

__attribute__((visibility("hidden"))) extern CStrId g_unk_71726bee48;       // the collider to switch to
__attribute__((visibility("hidden"))) extern const u8 g_unk_7101649264[];  // the query circle's source
extern void* g_unk_7101a2e230[];                                            // vtable of the reach query's visitor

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

static inline void ReleaseRef(UnkRefObject* p) {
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
            ReleaseRef(hits.begin()[i].second);
            ReleaseRef(hits.begin()[i].first);
        }
    }
};

// The query's visitor (vtable g_unk_7101a2e230): the hits, and where the query was made from.
struct UnkHitVisitor_l3c9b7c : UnkHitList_l3c9b7c {
    base::math::Vector3 origin;  // 0x120c
    u64 field_0x1218;
    u32 field_0x1220;

    UnkHitVisitor_l3c9b7c(const base::math::Vector3& from) {
        vtable = g_unk_7101a2e230 + 2;
        origin = from;
        field_0x1218 = 0;
        field_0x1220 = 0;
    }
};
static_assert(__builtin_offsetof(UnkHitVisitor_l3c9b7c, origin) == 0x120c, "visitor");

static inline void SetIdentity(base::math::Matrix44* m) {
    *m = base::math::Matrix44{};
    m->m[15] = 1.0f;
    m->m[10] = 1.0f;
    m->m[5] = 1.0f;
    m->m[0] = 1.0f;
}

static inline UnkCollisionContainer* Collision(UnkAutsharpAI_b0117* self) {
    return reinterpret_cast<UnkActor*>(self->owner)->field_0x2a0;
}

void fn_71003c9b7c(UnkAutsharpAI_b0117* self, bool check) {
    UnkCollisionContainer* collision;
    if (check && !self->field_0x14780) {
        UnkAnimationComponent* anim = static_cast<UnkAnimationComponent*>(
            fn_7100d7c990(reinterpret_cast<UnkActor*>(self->owner))->field_0x220);
        if (!(anim && fn_7101177ae8(anim, 0xf4061ff25a2163d6)->data->Key() == 0x34fb0ed603175553)) {
            // Whether something tagged is within the actor's reach ahead of it.
            bool in_reach = false;
            {
                UnkAutsharpOwner_b0117* owner = self->owner;
                const CVector3D way{self->field_0x14760.x, self->field_0x14760.y, self->field_0x14760.z};
                base::math::Vector3 pos = owner->xform.GetTranslation();
                CVector3D ahead{pos.x + way.x, pos.y + way.y, pos.z + way.z};
                UnkLavaDropsShape_A2_b71 shape(g_unk_7101649264, fn_7100977b20(owner->field_0x218));
                base::math::Matrix44 xf;
                SetIdentity(&xf);
                xf.m[3] = pos.x;
                xf.m[7] = pos.y;
                xf.m[11] = pos.z;
                UnkHitVisitor_l3c9b7c visitor(pos);
                UnkTree* tree = static_cast<UnkTree*>(g_unk_7101d47310->field_0x608->field_0x820);
                CVector2D step;
                {
                    CVector3D delta = ahead - CVector3D{pos.x, pos.y, pos.z};
                    fn_710007b430(&step, &delta);
                }
                QueryCollisionTreeForTransformedShapeOverlaps(tree, 0x20, reinterpret_cast<UnkShape*>(&shape),
                                                              reinterpret_cast<const UnkMtx44*>(&xf), &visitor, 0);
                bool found;
                for (UnkHit_l3c9b7c *hit = visitor.hits.begin(), *last = visitor.hits.end(); hit != last; ++hit) {
                    found = false;
                    for (UnkTag_l3c9b7c **it = hit->first->object->tags.begin(), **end = hit->first->object->tags.end();
                         it != end; ++it) {
                        const bool match = (*it)->hash == 0xeca5efb02baf9968;
                        found |= match;
                        if (match)
                            break;
                    }
                    if (found) {
                        in_reach = true;
                        break;
                    }
                }
            }
            if (!in_reach)
                return;
        }
        self->field_0x147a9 = false;
        collision = Collision(self);
        if (!collision)
            return;
    } else {
        collision = Collision(self);
        self->field_0x147a9 = false;
    }
    u32 flags = 0x100;
    fn_71008635a4(collision, &g_unk_71726bee48, &flags);
}
