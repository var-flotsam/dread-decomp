// Unit 1095 (behaviortree::CXParasiteGoToPointAction): picks the point to go to (an entity named by
// the blackboard, or the point its AI marks on its model, else a stored point) and keeps it and its
// offset from the owner; otherwise the owner flees.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../../src/game_aca57c/UnkBufferString.h"
#include "base/UnkMatrix44Words.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"

#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CModelUpdaterComponent.h"
#include "game/UnkActor.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU1102.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2702.h"
#include "game/UnkTU54.h"
#include "game/UnkVec3fOps.h"
#include "game/behaviortree/CBehavior.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;
using base::math::CVector3D;
using base::reflection::ReflectedObject;

// The AI component's marked node (its id) and the offset from it.

struct UnkGoToPoint_l6e2b9c {
    u8 pad_0x0[0x18];
    UnkActor* owner;  // 0x18
    u8 pad_0x20[0x10];
    CStrId point_key;   // 0x30
    CStrId entity_key;  // 0x38
    u8 pad_0x40[0x4];
    base::math::Vector3 target;  // 0x44
    base::math::Vector3 offset;  // 0x50
};

// The address of a temporary, for the callees that take their matrix by pointer.
template <class T>
static inline const T* AddressOf(const T& value) {
    return &value;
}

static inline UnkActor* FindEntity(UnkGameManager* manager, const CStrId& name, u32 flags_value) {
    u64 id;
    alignas(8) u32 flags;
    u32 k = flags_value;
    u64 key = name.data->Key();
    id = key;
    flags = k;
    return reinterpret_cast<UnkActor*>(fn_7100debbc8(manager, &id, &flags));
}

static inline base::math::Vector3 Position(const UnkActor* actor) {
    return base::math::Vector3(actor->field_0x44, actor->field_0x54, actor->field_0x64);
}

bool fn_71006e2b9c(UnkGoToPoint_l6e2b9c* self) {
    UnkBufferString<0x100, g_inline_string_256_allocator_vtable> name;
    if (self->entity_key.data != &g_string_pool->empty &&
        CBehavior_ReadStringProperty(reinterpret_cast<UnkStringEqualsCondition_A2_b72*>(self), &self->entity_key,
                                     reinterpret_cast<UnkInlineString_A2_b72*>(&name))) {
        UnkActor* found = FindEntity(g_unk_7101d47310, CStrId(*name.Str(), true), g_unk_71727bebb8);
        if (found) {
            self->target = Position(found);
            if (char* ai = static_cast<char*>(found->field_0x240)) {
                UnkEntity* shape = static_cast<UnkEntity*>(found->field_0x228);
                const CStrId* node = reinterpret_cast<const CStrId*>(fn_710110f224(ai));
                if (shape && node->data != &g_string_pool->empty) {
                    base::math::Matrix44 m = {};
                    m.m[15] = 1.0f;
                    m.m[10] = 1.0f;
                    m.m[5] = 1.0f;
                    m.m[0] = 1.0f;
                    bool placed;
                    {
                        u64 key = reinterpret_cast<const CStrId*>(fn_710110f224(ai))->data->Key();
                        placed = fn_71011735e8(shape, &key, &m, 0);
                    }
                    if (placed) {
                        self->target = base::math::Vector3(m.m[3], m.m[7], m.m[11]);
                        // The offset turned by the node's rotation (the matrix without its translation).
                        base::math::Vector3 moved = TransformPointByMatrixWithPerspectiveDivide(
                            reinterpret_cast<const UnkMat4f*>(AddressOf(
                                CopyMatrixWithoutTranslation(reinterpret_cast<const UnkMatrix44Words*>(&m)))),
                            reinterpret_cast<const base::math::Vector3*>(fn_710110f230(ai)));
                        self->target.x = moved.x + self->target.x;
                        self->target.y = moved.y + self->target.y;
                        self->target.z = moved.z + self->target.z;
                    }
                }
            }
            self->offset = self->target - Position(self->owner);
            return true;
        }
    } else if (self->point_key.data != &g_string_pool->empty &&
               CBehavior_LoadVector3DValue(reinterpret_cast<UnkSelf*>(self), &self->point_key,
                                           reinterpret_cast<CVector3D*>(&self->target))) {
        return true;
    }
    ReflectedObject* ai = static_cast<ReflectedObject*>(self->owner->field_0x240);
    if (ai && fn_710009d50c(ai->refl_GetDynamicClass(), fn_71006e5f28()))
        fn_71006e892c(reinterpret_cast<UnkXParasiteAI*>(ai));
    return false;
}
