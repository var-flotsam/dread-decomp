// UnkTU811 (CEmmyAIComponent's unit): whether the E.M.M.I. may act against its target (movement state,
// breakable tile group and the component's links).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/CountedRef.h"
#include "base/UnkCountedArray.h"
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CGameLink.h"
#include "game/CSamusMagnetGloveMovementState/CParams.h"
#include "game/UnkActor.h"
#include "game/UnkManager_71726af468.h"
#include "game/UnkTU1501.h"
#include "game/UnkTU365.h"
#include "game/UnkTU811.h"
#include "game/UnkTracker.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkTunableManager_ldaaae0;
bool fn_7100daaae0(UnkTunableManager_ldaaae0* self, u32 key);

struct UnkGroupLink_l549bcc {
    u8 pad_0x0[0x10];
    base::reflection::ReflectedObject* object;  // 0x10
};

struct UnkGroupSlot_l549bcc {
    u8 pad_0x0[0x10];
    UnkGroupLink_l549bcc* link;  // 0x10
};

struct UnkMoveState_l549bcc {
    void* vtable;
    u8 pad_0x8[0x8];
    s32 id;  // 0x10
    u8 pad_0x14[0x1b8 - 0x14];
    UnkGroupSlot_l549bcc* group;  // 0x1b8
};

struct UnkMove_l549bcc;
struct UnkMoveVtable_l549bcc {
    u8 pad_0x0[0x3b8];
    bool (*vf_0x3b8)(UnkMove_l549bcc* self);
};

struct UnkMove_l549bcc {
    UnkMoveVtable_l549bcc* vtable;
    u8 pad_0x8[0x2d08 - 0x8];
    UnkMoveState_l549bcc* current;                             // 0x2d08
    u8 pad_0x2d10[0x2d18 - 0x2d10];
    base::UnkCountedArray<UnkMoveState_l549bcc*, 15> states;  // 0x2d18

    UnkMoveState_l549bcc* Find(u32 id) {
        if (id >= 15)
            return nullptr;
        return base::FindState(states, id);
    }

    bool IsIn(u32 id) {
        UnkMoveState_l549bcc* state = Find(id);
        return current == state && state;
    }

    bool IsOut(u32 id) {
        UnkMoveState_l549bcc* state = Find(id);
        return state != current || !state;
    }
};

struct UnkReach_l549bcc;
struct UnkReachVtable_l549bcc {
    u8 pad_0x0[0x50];
    bool (*vf_0x50)(UnkReach_l549bcc* self, const CVector2D* point);
};

struct UnkReach_l549bcc {
    UnkReachVtable_l549bcc* vtable;
};

struct UnkTargetHolder_l549bcc {
    u8 pad_0x0[0x10];
    UnkActor* actor;  // 0x10
};

struct UnkRequest_l549bcc {
    UnkTargetHolder_l549bcc* target;  // 0x0
    u32 active;                       // 0x8
    u8 pad_0xc[0x80 - 0xc];
    s16 id;   // 0x80
    u8 slot;  // 0x82
};

struct UnkEmmyAI_l549bcc {
    u8 pad_0x0[0x14b40];
    UnkRequest_l549bcc request;  // 0x14b40
    u8 pad_0x14bc4[0x2a6c8 - 0x14bc8];
    base::global::CRntVector<CGameLink<void>> links;  // 0x2a6c8
};

static_assert(__builtin_offsetof(UnkEmmyAI_l549bcc, links) == 0x2a6c8, "UnkEmmyAI_l549bcc layout");

inline UnkManager_71726af468* GetManager_l549bcc() {
    UnkManager_71726af468* manager = g_unk_71726af468;
    if (!manager) {
        manager = static_cast<UnkManager_71726af468*>(AllocateObject(0x2610, 0x3f));
        fn_7100da7e2c(manager);
        g_unk_71726af468 = manager;
    }
    return manager;
}

// The link's target, looked up on first use.
inline void* Resolve_l549bcc(CGameLink<void>& link) {
    if (link.state == 1) {
        {
            UnkRefPtr reference = fn_710023b580(&link.path);
            fn_7100234f78(&link.handle, reinterpret_cast<const base::CountedRef*>(&reference));
        }
        link.state = 2;
    }
    return link.Target();
}

inline bool IsBreakableTile_l549bcc(base::reflection::ReflectedObject* object) {
    return object && fn_710009d50c(object->refl_GetDynamicClass(), fn_7100ca0484());
}

inline UnkMove_l549bcc* Movement_l549bcc(UnkActor* actor) {
    return static_cast<UnkMove_l549bcc*>(actor->field_0x208);
}

inline CVector3D Position_l549bcc(const UnkActor* actor) {
    return CVector3D{actor->field_0x44, actor->field_0x54, actor->field_0x64};
}

// CLEANUP(steering): comparison: can_act > 0 keeps the flag's second test before the loop
bool fn_7100549bcc(UnkEmmyAI_l549bcc* self) {
    UnkRequest_l549bcc* request = &self->request;
    if (request->active && request->id != -1 && request->slot != 0xff) {
        if (!fn_7100daaae0(reinterpret_cast<UnkTunableManager_ldaaae0*>(GetManager_l549bcc()), 0))
            return true;
    }

    UnkActor* target = request->target ? request->target->actor : nullptr;
    const bool able = fn_71005436e8(reinterpret_cast<UnkEmmyAIComponent_b46a1*>(self));
    if (!target || !able || !target->field_0x208)
        return false;
    if (!fn_71009e12d0(target->field_0x208) &&
        !Movement_l549bcc(target)->vtable->vf_0x3b8(Movement_l549bcc(target)))
        return false;

    s32 can_act = Movement_l549bcc(target)->IsOut(fn_71009a60fc());
    UnkMove_l549bcc* move = Movement_l549bcc(target);
    if (!can_act)
        return false;
    if (move->IsIn(6)) {
        UnkMoveState_l549bcc* hang = move->current;
        if (hang->group && hang->group->link)
            can_act = !IsBreakableTile_l549bcc(hang->group->link->object);
    }
    bool result = can_act != 0;
    if (can_act > 0) {
        for (CGameLink<void>& link : self->links) {
            void* source = Resolve_l549bcc(link);
            if (!source)
                continue;
            UnkTracker* tracker = fn_710028aca8(source);
            if (!tracker)
                continue;
            auto* reach = reinterpret_cast<UnkReach_l549bcc*>(tracker->field_0x30);
            if (!reach)
                continue;
            CVector2D point;
            {
                const CVector3D position = Position_l549bcc(target);
                fn_710007b430(&point, &position);
            }
            if (reach->vtable->vf_0x50(reach, &point)) {
                result = false;
                break;
            }
        }
    }
    return result;
}
