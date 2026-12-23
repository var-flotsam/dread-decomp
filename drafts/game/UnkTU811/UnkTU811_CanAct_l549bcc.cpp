// UnkTU811 (CEmmyAIComponent's unit): whether the E.M.M.I. may act against its target (movement state,
// breakable tile group and the component's links). Names and layouts are placeholders.
#include "base/CountedRef.h"
#include "base/UnkCountedArray.h"
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CSamusMagnetGloveMovementState/CParams.h"
#include "game/UnkActor.h"
#include "game/UnkManager_71726af468.h"
#include "game/UnkTU1501.h"
#include "game/UnkTU365.h"
#include "game/UnkTU811.h"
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
};

struct UnkReach_l549bcc;
struct UnkReachVtable_l549bcc {
    u8 pad_0x0[0x50];
    bool (*vf_0x50)(UnkReach_l549bcc* self, const CVector2D* point);
};

struct UnkReach_l549bcc {
    UnkReachVtable_l549bcc* vtable;
};

struct UnkTrackerView_l549bcc {
    u8 pad_0x0[0x30];
    UnkReach_l549bcc* reach;  // 0x30
};

struct UnkLinkHolder_l549bcc : base::RefCounted {
    void* source;  // 0x10
};

struct UnkLink_l549bcc {
    u8 pad_0x0[0x8];
    u8 field_0x8[0x28];
    u32 state;  // 0x30
    u8 pad_0x34[4];
    base::CountedRef handle;  // 0x38
};
static_assert(sizeof(UnkLink_l549bcc) == 0x40, "UnkLink_l549bcc layout");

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
    u8 pad_0x14bc4[0x2a6c8 - 0x14bc4];
    base::global::CRntVector<UnkLink_l549bcc> links;  // 0x2a6c8
};

inline UnkManager_71726af468* GetManager_l549bcc() {
    if (!g_unk_71726af468) {
        UnkManager_71726af468* manager = static_cast<UnkManager_71726af468*>(AllocateObject(0x2610, 0x3f));
        fn_7100da7e2c(manager);
        g_unk_71726af468 = manager;
    }
    return g_unk_71726af468;
}

inline UnkMove_l549bcc* Movement_l549bcc(UnkActor* actor) {
    return static_cast<UnkMove_l549bcc*>(actor->field_0x208);
}

inline CVector3D Position_l549bcc(const UnkActor* actor) {
    return CVector3D{actor->field_0x44, actor->field_0x54, actor->field_0x64};
}

bool fn_7100549bcc(UnkEmmyAI_l549bcc* self) {
    UnkRequest_l549bcc* request = &self->request;
    if (request->active && request->id != -1 && request->slot != 0xff) {
        if (!fn_7100daaae0(reinterpret_cast<UnkTunableManager_ldaaae0*>(GetManager_l549bcc()), 0))
            return true;
    }

    UnkActor* target = request->target ? request->target->actor : nullptr;
    const bool able = fn_71005436e8(reinterpret_cast<UnkEmmyAIComponent_b46a1*>(self));
    if (!target || !able)
        return false;
    if (!target->field_0x208)
        return false;
    if (!fn_71009e12d0(target->field_0x208) &&
        !Movement_l549bcc(target)->vtable->vf_0x3b8(Movement_l549bcc(target)))
        return false;

    UnkMove_l549bcc* move = Movement_l549bcc(target);
    UnkMoveState_l549bcc* state = move->Find(fn_71009a60fc());
    u32 free = !state || state != move->current;
    if (!free)
        return false;

    move = Movement_l549bcc(target);
    UnkMoveState_l549bcc* hang = move->Find(6);
    if (hang && move->current == hang && hang->group && hang->group->link) {
        base::reflection::ReflectedObject* group = hang->group->link->object;
        if (group)
            free = !fn_710009d50c(group->refl_GetDynamicClass(), fn_7100ca0484());
    }

    if (free) {
        for (UnkLink_l549bcc& entry : self->links) {
            UnkLink_l549bcc* link = &entry;
            if (link->state == 1) {
                {
                    UnkRefPtr reference = fn_710023b580(link->field_0x8);
                    fn_7100234f78(&link->handle, reinterpret_cast<const base::CountedRef*>(&reference));
                }
                link->state = 2;
            }
            auto* holder = static_cast<UnkLinkHolder_l549bcc*>(link->handle.ptr);
            if (!holder || !holder->source)
                continue;
            auto* tracker = reinterpret_cast<UnkTrackerView_l549bcc*>(fn_710028aca8(holder->source));
            if (!tracker)
                continue;
            UnkReach_l549bcc* reach = tracker->reach;
            if (!reach)
                continue;
            CVector2D point;
            {
                const CVector3D position = Position_l549bcc(target);
                fn_710007b430(&point, &position);
            }
            if (reach->vtable->vf_0x50(reach, &point)) {
                free = 0;
                break;
            }
        }
    }
    return free != 0;
}
