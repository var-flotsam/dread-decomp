// CAutclastChargeAttack's unit (tools/tu_map.py, unit 555): walks the navigation mesh's sides from where the
// autclast stands, one way or the other, and tells whether a turned stretch long enough begins before the walk
// runs out.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/UnkSegment2D.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CCharClassAIComponent.h"
#include "game/CCharClassAutclastAIComponent.h"
#include "game/CEnemyMovement.h"
#include "game/UnkNavMeshCell.h"
#include "game/UnkTU362.h"
#include "game/UnkVec2f_A5.h"
#include "game/navmesh/CNavMesh.h"
#include "types.h"

using base::math::CVector2D;
using base::reflection::ReflectedObject;

struct CAttack;
struct UnkEnemyMovement_A5;
UnkVec2f_A5 fn_71010c9a1c(UnkEnemyMovement_A5* self);

// CTunableCharClassAutclastAIComponent's values read here.
struct UnkAutclastTunable_l3b5a14 {
    u8 pad_0x0[0x24];
    s32 cells;  // 0x24
    u8 pad_0x28[0x4];
    f32 cell_length;  // 0x2c
    u8 pad_0x30[0x24];
    f32 turned_length;  // 0x54
};

// Where the movement stands on the nav mesh: a cell and a side.
struct UnkNavPlace_l3b5a14 {
    u16 cell;
    u8 side;
    u8 pad_0x3[0x9];
    ~UnkNavPlace_l3b5a14() { fn_710028760c(reinterpret_cast<UnkElem_7100286624*>(this)); }
};

// A point, copied member by member.
struct UnkPoint_l3b5a14 {
    f32 x;
    f32 y;

    explicit UnkPoint_l3b5a14(const CVector2D& o) : x(o.x), y(o.y) {}
    UnkPoint_l3b5a14& operator=(const CVector2D& o) {
        x = o.x;
        y = o.y;
        return *this;
    }
};

struct UnkAutclastMoveParams_l3b5a14 {
    u8 pad_0x0[0x8c];
    CVector2D point;  // 0x8c
};

struct UnkAutclastMovement_l3b5a14 {
    void** vtable;
    u8 pad_0x8[0x8e0];
    UnkAutclastMoveParams_l3b5a14 params;  // 0x8e8

    UnkAutclastMoveParams_l3b5a14* Params() { return fn_71010cc3a4(this) == 1 ? &params : nullptr; }
    const u16* Cell() { return reinterpret_cast<const u16* (*)(UnkAutclastMovement_l3b5a14*)>(vtable[0x2d0 / 8])(this); }
    UnkNavPlace_l3b5a14 Place() {
        return reinterpret_cast<UnkNavPlace_l3b5a14 (*)(UnkAutclastMovement_l3b5a14*)>(vtable[0x2d8 / 8])(this);
    }
};

struct UnkAutclastAISlot_l3b5a14 {
    u8 pad_0x0[0x10];
    ReflectedObject* component;  // 0x10
};

struct UnkAutclastOwner_l3b5a14 {
    u8 pad_0x0[0x218];
    UnkAutclastMovement_l3b5a14* movement;  // 0x218
    u8 pad_0x220[0x20];
    UnkAutclastAISlot_l3b5a14* ai;  // 0x240
};

struct UnkAutclastChargeAttack_l3b5a14 {
    u8 pad_0x0[0x8];
    UnkAutclastOwner_l3b5a14* owner;  // 0x8
    u8 pad_0x10[0x48];
    UnkNavMesh* navmesh;  // 0x58
};

// The object when it is of the class, else null.
static inline ReflectedObject* CastTo(ReflectedObject* object, const base::reflection::CClass* (*get_class)()) {
    return object && fn_710009d50c(object->refl_GetDynamicClass(), get_class()) ? object : nullptr;
}

static inline const CVector2D& Vertex(UnkNavMesh* mesh, u16 index) {
    return *reinterpret_cast<const CVector2D*>(CNavMesh_GetVertex(mesh, index));
}

// The side after `side` of `cell`, forward or back, for a body 100 units wide each way; false when there is none.
static inline bool NextSide(UnkNavMesh* mesh, u16 cell, u8 side, bool forward, u32 flags, u16* next_cell, u8* next_side) {
    CVector2D widths{100.0f, 100.0f};
    return fn_710027c460(mesh, cell, side, forward, &widths, flags, next_cell, next_side);
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
bool fn_71003b5a14(CAttack* attack, s32 direction) {
    auto* self = reinterpret_cast<UnkAutclastChargeAttack_l3b5a14*>(attack);
    UnkAutclastMovement_l3b5a14* movement = self->owner->movement;
    UnkPoint_l3b5a14 point(movement->Params()->point);
    UnkVec2f_A5 up = fn_71010c9a1c(reinterpret_cast<UnkEnemyMovement_A5*>(movement));
    u16 cell = *movement->Cell();
    u8 side = movement->Place().side;

    const auto& tunable = reinterpret_cast<const UnkAutclastTunable_l3b5a14&>(g_tunable_char_class_autclast_ai_component);
    s32 cells = tunable.cells + 1;
    f32 remaining = tunable.cell_length * static_cast<f32>(cells);
    while (remaining > 0.0f) {
        UnkNavMeshSidePair ends = fn_71002afe60(fn_710027a328(self->navmesh, cell), &side);
        UnkSegment2D edge(Vertex(self->navmesh, ends.a), Vertex(self->navmesh, ends.b));
        const CVector2D& far_end = direction == 0 ? edge.start : edge.end;
        f32 length = base::math::Length(CVector2D{far_end.x - point.x, far_end.y - point.y});
        if (length >= remaining)
            return false;

        {
            // The sides past the corner, while they face another way than the autclast.
            f32 turned = tunable.turned_length;
            ReflectedObject* ai = CastTo(self->owner->ai->component, fn_7100408b2c);
            u32 flags = fn_7100413fd0(reinterpret_cast<UnkSource_7100286798*>(ai));
            u8 next_side;
            u16 next_cell;
            while (NextSide(self->navmesh, cell, side, direction == 1, flags, &next_cell, &next_side)) {
                side = next_side;
                cell = next_cell;
                UnkNavMeshSidePair next_ends = fn_71002afe60(fn_710027a328(self->navmesh, cell), &side);
                UnkSegment2D next(Vertex(self->navmesh, next_ends.a), Vertex(self->navmesh, next_ends.b));
                point = direction == 1 ? next.start : next.end;
                UnkVec2Result normal = fn_7100125e78(&next);
                if (normal.x * up.x + normal.y * up.y > 0.99f)
                    break;
                turned -= fn_7100125fbc(&next);
                if (turned <= 0.0f)
                    return true;
            }
        }
        remaining -= length;
    }
    return false;
}
