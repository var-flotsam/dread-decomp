// Unit 1449: fn_710097c738 checks whether the grapple can aim at the magnet surface the movement's request
// finds: the item is owned, the surface faces the grapple's direction and lies across the line to it; the
// offset to the surface is written to *point. Names and layouts are placeholders.
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/UnkScaleTolerance.h"
#include "base/math/UnkSegment2D.h"
#include "base/math/Vector3.h"
#include "game/CInventoryComponent.h"
#include "game/UnkAirRequest_B71a6.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkItemProperties.h"
#include "game/UnkTU1450.h"
#include "types.h"

#include <math.h>

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkInventory;
struct UnkGrappleStart_l97c268;
struct UnkAirMoveState_B71a6;

bool fn_71009a64cc(UnkAirMoveState_B71a6* state, const UnkAirWords_B71a6* words, s32 a, UnkAirRequest_B71a6* req,
                   s32 b);

struct UnkGrappleParams_l97c738 {
    u8 pad_0x0[0xba4];
    f32 dir_x;  // 0xba4
    f32 dir_y;  // 0xba8
    u8 pad_0xbac[0xbad - 0xbac];
    bool field_0xbad;
    bool field_0xbae;
};

struct UnkGrappleHolder_l97c738 {
    u64 field_0x0;
    u64 params;
};

struct UnkGrappleStart_l97c738 {
    u64 field_0x0;
    UnkGrappleHolder_l97c738* holder;
    u8 pad_0x10[0x230 - 0x10];
    UnkAirWords_B71a6 field_0x230;

    // The holder keeps the params as a handle word.
    UnkGrappleParams_l97c738* Params() const {
        return reinterpret_cast<UnkGrappleParams_l97c738*>(holder ? holder->params : 0);
    }
};

struct UnkMoveState_l97c738 {
    void* vtable;
    u8 pad_0x8[0x8];
    u32 kind;
};

#pragma pack(push, 4)
struct UnkMovement_l97c738 {
    u8 pad_0x0[0x2d18];
    u32 state_count;
    UnkMoveState_l97c738* states[1];  // 0x2d1c, 4-byte aligned
};
#pragma pack(pop)

struct UnkGrappleOwner_l97c738 {
    u8 pad_0x0[0x44];
    f32 x;  // 0x44
    u8 pad_0x48[0x54 - 0x48];
    f32 y;  // 0x54
    u8 pad_0x58[0x64 - 0x58];
    f32 z;  // 0x64
};

struct UnkItemOwner_l97c738 {
    u8 pad_0x0[0x270];
    UnkInventory* inventory;
};

UnkItemOwner_l97c738* fn_710097f1a8(UnkUnit1452_b56* self);

// The view of the request fn_71009a64cc fills.
struct UnkMagnetHit_l97c738 {
    u8 pad_0x0[0x4c];
    CVector3D position;    // 0x4c
    CVector3D normal;      // 0x58
    UnkSegment2D segment;  // 0x64
};

static inline const CGameBBPropID& ItemId_l97c738(UnkPropertyEx<>& item) {
    CGameBBPropID& qid = ItemQualifiedId(item);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(item), base::global::CStrId::Empty());
    return qid;
}

static inline UnkMoveState_l97c738* FindState_l97c738(UnkMovement_l97c738* self, u32 kind) {
    UnkMoveState_l97c738** end = self->states + self->state_count;
    for (UnkMoveState_l97c738** it = self->states; it != end; ++it) {
        if ((*it)->kind == kind)
            return *it;
    }
    return nullptr;
}

static inline bool NearOne_l97c738(f32 v) {
    return v + 0.001f >= 1.0f && v - 0.001f <= 1.0f;
}

bool fn_710097c738(UnkGrappleStart_l97c268* start, base::math::Vector3* point) {
    UnkGrappleStart_l97c738* self = reinterpret_cast<UnkGrappleStart_l97c738*>(start);
    const UnkGrappleParams_l97c738* params = self->Params();
    if (!params->field_0xbae && !params->field_0xbad)
        return false;

    UnkMovement_l97c738* movement =
        reinterpret_cast<UnkMovement_l97c738*>(fn_710097f198(reinterpret_cast<UnkSmBase_b60*>(self)));
    UnkGrappleOwner_l97c738* owner =
        reinterpret_cast<UnkGrappleOwner_l97c738*>(fn_710097f1b8(reinterpret_cast<UnkUnit1452_b56*>(self)));
    UnkAirRequest_B71a6 req;
    UnkInventory* inventory = fn_710097f1a8(reinterpret_cast<UnkUnit1452_b56*>(self))->inventory;
    if (!inventory || !fn_71011428bc(inventory, ItemId_l97c738(g_unk_717275a9d8)))
        return false;

    u32 kind = fn_71009a60fc();
    UnkMoveState_l97c738* state = kind <= 14 ? FindState_l97c738(movement, kind) : nullptr;
    if (!fn_71009a64cc(reinterpret_cast<UnkAirMoveState_B71a6*>(state), &self->field_0x230, 0, &req, 1))
        return false;

    UnkMagnetHit_l97c738& hit = reinterpret_cast<UnkMagnetHit_l97c738&>(req);
    const CVector2D& a = hit.segment.start;
    const CVector2D& b = hit.segment.end;
    f32 tol = g_unk_7101647774;
    CVector2D dir;
    if (a.x - tol > b.x || a.x + tol < b.x || a.y - tol > b.y || tol + a.y < b.y) {
        UnkVec2Result n = fn_7100125e78(&hit.segment);
        dir.x = n.x;
        dir.y = n.y;
    } else {
        // A segment of no length: the direction comes from the surface normal.
        CVector3D back;
        back.x = -hit.normal.x;
        back.y = -hit.normal.y;
        back.z = -hit.normal.z;
        fn_710007b430(&dir, &back);
    }

    if (!NearOne_l97c738(params->dir_x * dir.x + params->dir_y * dir.y))
        return false;

    f32 dx = hit.position.x - owner->x;
    f32 dy = hit.position.y - owner->y;
    f32 dz = hit.position.z - owner->z;
    f32 inv = 1.0f / (sqrtf(dx * dx + dy * dy + dz * dz) + 0.0001f);
    f32 nx = dx * inv;
    f32 ny = dy * inv;
    f32 nz = dz * inv;
    // The side of the aim direction: (dir.x, dir.y, 0) crossed with the z axis.
    f32 sx = dir.y * 1.0f - 0.0f * 0.0f;
    f32 sy = 0.0f * 0.0f - dir.x;
    f32 sz = dir.x * 0.0f - dir.y * 0.0f;
    if (!NearOne_l97c738(fabsf(sx * nx + sy * ny + nz * sz)))
        return false;

    point->x = dx;
    point->y = dy;
    point->z = dz;
    return true;
}
