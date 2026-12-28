// Unit 1449 (tools/tu_map.py): whether the grapple can turn into a magnet-glove grab: the owner holds
// ITEM_MAGNET_GLOVE, the movement's glove state accepts the point, the surface it finds faces the grapple's
// direction and is reached straight on. Writes the offset to the surface to *offset.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCountedArray.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/IsNear.h"
#include "base/math/UnkScaleTolerance.h"
#include "base/math/UnkSegment2D.h"
#include "base/math/Vector3.h"
#include "game/CInventoryComponent.h"
#include "game/CSamusMagnetGloveMovementState/CParams.h"
#include "game/UnkAirRequest_B71a6.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkItemProperties.h"
#include "game/UnkTU1450.h"
#include "types.h"

#include <math.h>
#include <new>

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkInventory;
struct UnkGrappleStart_l97c268;

struct UnkAirMoveState_B71a6 {
    void* vtable;
    u8 pad_0x8[0x8];
    s32 id;
};

struct UnkMovement_l97c738 {
    u8 pad_0x0[0x2d18];
    base::UnkCountedArray<UnkAirMoveState_B71a6*, 15> states;  // 0x2d18
};

struct UnkGrappleState_l97c738 {
    u8 pad_0x0[0xba4];
    CVector2D direction;  // 0xba4
    u8 pad_0xbac[0xbad - 0xbac];
    bool field_0xbad;
    bool field_0xbae;
};

struct UnkGrappleHolder_l97c738 {
    u64 field_0x0;
    UnkGrappleState_l97c738* state;
};

struct UnkGrappleStart_l97c738 {
    u64 field_0x0;
    UnkGrappleHolder_l97c738* holder;
    u8 pad_0x10[0x230 - 0x10];
    UnkAirWords_B71a6 words;

    UnkGrappleState_l97c738* Grapple() const { return holder ? holder->state : nullptr; }
};

struct UnkGrappleOwner_l97c738 {
    u8 pad_0x0[0x44];
    f32 x;  // 0x44
    u8 pad_0x48[0x54 - 0x48];
    f32 y;  // 0x54
    u8 pad_0x58[0x64 - 0x58];
    f32 z;  // 0x64

    CVector3D Position() const { return CVector3D{x, y, z}; }
};

struct UnkOwner_l97e088 {
    u8 pad_0x0[0x270];
    UnkInventory* inventory;
};

// The surface part of the request fn_71009a64cc fills.
struct UnkGrabRequest_l97c738 {
    u8 pad_0x0[0x4c];
    CVector3D position;    // 0x4c
    CVector3D normal;      // 0x58
    UnkSegment2D segment;  // 0x64
};

struct UnkHandler_l97e088;
UnkOwner_l97e088* fn_710097f1a8(UnkHandler_l97e088* self);

static inline const CGameBBPropID& ItemId_l97c738(UnkPropertyEx<>& item) {
    CGameBBPropID& qid = ItemQualifiedId(item);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(item), base::global::CStrId::Empty());
    return qid;
}

inline bool SamePoint_l97c738(const CVector2D& a, const CVector2D& b) {
    return a.x - g_unk_7101647774 <= b.x && a.x + g_unk_7101647774 >= b.x && a.y - g_unk_7101647774 <= b.y &&
           a.y + g_unk_7101647774 >= b.y;
}

bool fn_710097c738(UnkGrappleStart_l97c268* start, base::math::Vector3* offset) {
    UnkGrappleStart_l97c738* self = reinterpret_cast<UnkGrappleStart_l97c738*>(start);
    UnkGrappleState_l97c738* grapple = self->Grapple();
    if (!grapple->field_0xbae && !grapple->field_0xbad)
        return false;

    UnkMovement_l97c738* movement =
        reinterpret_cast<UnkMovement_l97c738*>(fn_710097f198(reinterpret_cast<UnkSmBase_b60*>(self)));
    UnkGrappleOwner_l97c738* owner =
        reinterpret_cast<UnkGrappleOwner_l97c738*>(fn_710097f1b8(reinterpret_cast<UnkUnit1452_b56*>(self)));
    UnkAirRequest_B71a6 req;
    UnkInventory* inventory = fn_710097f1a8(reinterpret_cast<UnkHandler_l97e088*>(self))->inventory;
    if (inventory && fn_71011428bc(inventory, ItemId_l97c738(g_unk_717275a9d8))) {
        u32 kind = fn_71009a60fc();
        UnkAirMoveState_B71a6* state = kind <= 14 ? base::FindState(movement->states, kind) : nullptr;
        if (fn_71009a64cc(state, &self->words, 0, &req, 1)) {
            const UnkGrabRequest_l97c738& grab = reinterpret_cast<const UnkGrabRequest_l97c738&>(req);
            // The surface's 2D normal: its edge's, or the 3D one turned back when the edge has no length.
            bool degenerate = SamePoint_l97c738(grab.segment.start, grab.segment.end);
            CVector2D normal;
            if (degenerate) {
                CVector3D back = -grab.normal;
                fn_710007b430(&normal, &back);
            } else {
                new (&normal) UnkVec2Result(fn_7100125e78(&grab.segment));
            }
            if (IsNear(Dot(grapple->direction, normal), 1.0f)) {
                CVector3D delta = grab.position - owner->Position();
                CVector3D dir = Normalized(delta);
                CVector3D side = Cross(CVector3D{normal.x, normal.y, 0.0f}, CVector3D{0.0f, 0.0f, 1.0f});
                if (IsNear(fabsf(Dot(side, dir)), 1.0f)) {
                    offset->x = delta.x;
                    offset->y = delta.y;
                    offset->z = delta.z;
                    return true;
                }
            }
        }
    }
    return false;
}
