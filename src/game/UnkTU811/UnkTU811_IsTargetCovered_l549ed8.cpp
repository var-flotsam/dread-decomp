// UnkTU811 (CEmmyAIComponent's unit): whether the E.M.M.I.'s target is out of its reach. A target hanging on a
// sliding block answers by the block's position; otherwise the navigation mesh is probed 400 units to each side of
// the target.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCountedArray.h"
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "game/CBlackboard.h"
#include "game/CCharClassAIComponent.h"
#include "game/CSamusMagnetGloveMovementState/CParams.h"
#include "game/UnkActor.h"
#include "game/UnkNavMeshManager.h"
#include "game/UnkSweep2D.h"
#include "game/UnkTU1501.h"
#include "game/UnkTU2702.h"
#include "game/UnkTU811.h"
#include "game/behaviortree/CBehavior.h"
#include "game/behaviortree/CEmmyChaseAction.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkMoveState_l549ed8 {
    void* vtable;
    u8 pad_0x8[0x8];
    s32 id;  // 0x10
};

struct UnkMove_l549ed8;
struct UnkMoveVtable_l549ed8 {
    u8 pad_0x0[0x3b8];
    bool (*vf_0x3b8)(UnkMove_l549ed8* self);
};

struct UnkMove_l549ed8 {
    UnkMoveVtable_l549ed8* vtable;
    u8 pad_0x8[0x2d08 - 0x8];
    UnkMoveState_l549ed8* current;  // 0x2d08
    u8 pad_0x2d10[0x2d18 - 0x2d10];
    base::UnkCountedArray<UnkMoveState_l549ed8*, 15> states;  // 0x2d18
};

// The target's component at +0x1f0: its flag says whether the target can be looked for at all.
struct UnkTargetInfo_l549ed8 {
    u8 pad_0x0[0xf9];
    bool field_0xf9;
};

struct UnkTargetHolder_l549ed8 {
    u8 pad_0x0[0x10];
    UnkActor* actor;  // 0x10
};

struct UnkSlide_l549ed8 {
    u8 pad_0x0[0x350];
    f32 position;  // 0x350
};

// The bits of the hit filter; the default comes from a guarded static, its constructor not being constexpr.
struct UnkNavFilter_l549ed8 {
    u32 value;
    UnkNavFilter_l549ed8() : value(0) {}
};

inline const UnkNavFilter_l549ed8& DefaultFilter_l549ed8() {
    static UnkNavFilter_l549ed8 s_value asm("g_unk_71726b5354");
    return s_value;
}

struct UnkNavPoint_l549ed8 {
    f32 x;
    f32 y;
    UnkNavPoint_l549ed8() : x(0.0f), y(0.0f) {}
    UnkNavPoint_l549ed8(f32 x_, f32 y_) : x(x_), y(y_) {}
    UnkNavPoint_l549ed8(const UnkNavPoint_l549ed8& o) : x(o.x), y(o.y) {}
};

// The probe's result: the cell and side reached (none at first), points on the way and the filter.
struct UnkNavResult_l549ed8 {
    u16 cell;
    u8 side;
    UnkNavPoint_l549ed8 points[5];
    UnkNavFilter_l549ed8 filter;
    UnkNavResult_l549ed8() : cell(0xffff), side(0xff) {}
};

struct UnkSegment_l549ed8 {
    UnkNavPoint_l549ed8 start;
    UnkNavPoint_l549ed8 end;
    UnkNavPoint_l549ed8 delta;
    UnkSegment_l549ed8(const UnkNavPoint_l549ed8& s, const UnkNavPoint_l549ed8& e)
        : start(s), end(e), delta(e.x - s.x, e.y - s.y) {}
    UnkSegment_l549ed8& operator=(const UnkSegment_l549ed8& other) asm("fn_71001259f4");
};

// The navigation agent's settings.
struct UnkAgent_l549ed8 {
    u8 pad_0x0[0x218];
    u32 field_0x218;
    u8 pad_0x21c[0xc];
    u32 field_0x228;
};

struct UnkEmmyAI_l549ed8;
struct UnkEmmyAIVtable_l549ed8 {
    u8 pad_0x0[0x568];
    bool (*vf_0x568)(UnkEmmyAI_l549ed8* self, u16 cell, u8 side, void* a, void* b, void* c, u32 d, u32 e);
};

struct UnkEmmyAI_l549ed8 {
    UnkEmmyAIVtable_l549ed8* vtable;
    u8 pad_0x8[0x1260 - 0x8];
    CBlackboard blackboard;  // 0x1260
    u8 pad_blackboard[0x14b40 - 0x1260 - sizeof(CBlackboard)];
    UnkTargetHolder_l549ed8* target;  // 0x14b40
    u8 pad_0x14b48[0x27720 - 0x14b48];
    bool field_0x27720;
    u8 pad_0x27721[0x29ee0 - 0x27721];
    UnkAgent_l549ed8* agent;  // 0x29ee0
    u8 pad_0x29ee8[0x8];
    s32 field_0x29ef0;

    bool vf_0x568(u16 cell, u8 side, void* a, void* b, void* c, u32 d, u32 e) {
        return vtable->vf_0x568(this, cell, side, a, b, c, d, e);
    }

    // Whether the navigation mesh can be crossed along the segment, and where that ends.
    bool Probe(const UnkSegment_l549ed8& segment, UnkNavResult_l549ed8& result);
    // Whether a path leads to where the probe ended.
    bool Reaches(const UnkNavResult_l549ed8& result) {
        return vf_0x568(result.cell, result.side, nullptr, nullptr,
                        fn_71010fb398(reinterpret_cast<UnkComponent_7100286798*>(this)), agent->field_0x228,
                        agent->field_0x218);
    }
};
static_assert(__builtin_offsetof(UnkEmmyAI_l549ed8, target) == 0x14b40, "UnkEmmyAI_l549ed8 layout");
static_assert(__builtin_offsetof(UnkEmmyAI_l549ed8, field_0x29ef0) == 0x29ef0, "UnkEmmyAI_l549ed8 layout");

static inline UnkNavMeshManager* NavMeshManager_l549ed8() {
    UnkNavMeshManager* manager = g_unk_71726a4510;
    if (!manager) {
        manager = static_cast<UnkNavMeshManager*>(AllocateObject(0x62ec8, 0x3f));
        fn_7100ebf278(manager);
        g_unk_71726a4510 = manager;
    }
    return manager;
}

inline bool UnkEmmyAI_l549ed8::Probe(const UnkSegment_l549ed8& segment, UnkNavResult_l549ed8& result) {
    return fn_7100ebfa7c(NavMeshManager_l549ed8(), reinterpret_cast<const UnkSweep2D*>(&segment),
                         reinterpret_cast<Result*>(&result), 0.0f,
                         fn_7100413fd0(reinterpret_cast<UnkSource_7100286798*>(agent)), -1.0f);
}

inline UnkMove_l549ed8* Movement_l549ed8(UnkActor* actor) {
    return static_cast<UnkMove_l549ed8*>(actor->field_0x208);
}

inline CVector3D Position_l549ed8(const UnkActor* actor) {
    return CVector3D{actor->field_0x44, actor->field_0x54, actor->field_0x64};
}

static inline bool Near(f32 a, f32 b) { return a - 0.001f <= b && a + 0.001f >= b; }

// Whether there is a state and it is the current one.
static inline bool IsCurrent(const UnkMoveState_l549ed8* state, const UnkMoveState_l549ed8* current) {
    return state && current == state;
}

// Whether both the blackboard's value and the component's state say that a chase is on.
static inline bool IsChasing(s32 value, s32 state) { return value == 1 && state == 1; }

bool fn_7100549ed8(UnkEmmyAI_l549ed8* self) {
    UnkActor* target = self->target ? self->target->actor : nullptr;
    if (target && target->field_0x208 &&
        (fn_71009e12d0(target->field_0x208) ||
         Movement_l549ed8(target)->vtable->vf_0x3b8(Movement_l549ed8(target)))) {
        UnkMove_l549ed8* move = Movement_l549ed8(target);
        const u32 id = fn_71009a60fc();
        if (id > 14)
            return false;
        UnkMoveState_l549ed8* state = base::FindState(move->states, id);
        if (!IsCurrent(state, move->current))
            return false;
        void* hold = fn_71009ad440(reinterpret_cast<UnkHangMoveState_A6_b70*>(state));
        if (!hold)
            return false;
        auto* slide = reinterpret_cast<const UnkSlide_l549ed8*>(fn_710054a2cc(hold));
        if (!slide)
            return false;
        if (!fn_71009ae798(reinterpret_cast<UnkFootstepMode*>(state)))
            return false;
        return !Near(slide->position, 1.0f);
    }

    if (!static_cast<const UnkTargetInfo_l549ed8*>(target->field_0x1f0)->field_0xf9)
        return true;
    if (target->field_0x208 && fn_71009e8524(target->field_0x208))
        return false;

    s32 value = 0;
    if (CBlackboard::CSection* section = fn_7101047270(&self->blackboard, g_unk_71726b7cb8))
        fn_7100395a30(section, g_unk_71726debe0, &value);

    s32 covered = 1;
    if (self->field_0x27720 || !IsChasing(value, self->field_0x29ef0)) {
        CVector2D point;
        {
            const CVector3D position = Position_l549ed8(target);
            fn_710007b430(&point, &position);
        }
        UnkSegment_l549ed8 segment(UnkNavPoint_l549ed8(point.x, point.y),
                                   UnkNavPoint_l549ed8(point.x - 400.0f, point.y));
        UnkNavResult_l549ed8 result;
        if (self->Probe(segment, result) && self->Reaches(result)) {
            covered = 0;
        } else {
            segment = UnkSegment_l549ed8(UnkNavPoint_l549ed8(point.x, point.y),
                                         UnkNavPoint_l549ed8(point.x + 400.0f, point.y));
            result.filter = DefaultFilter_l549ed8();
            covered = !(self->Probe(segment, result) && self->Reaches(result));
        }
    }
    return covered != 0;
}
