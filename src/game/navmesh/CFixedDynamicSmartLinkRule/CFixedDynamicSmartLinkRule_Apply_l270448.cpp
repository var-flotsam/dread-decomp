// navmesh::CFixedDynamicSmartLinkRule's unit (unit 354): applies the rule to a link between two points that
// are the rule's own (forward) or their mirror images (reverse, only when the rule goes both ways).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "game/CAnimationComponent.h"
#include "game/UnkNavMeshCell.h"
#include "game/UnkTU367.h"
#include "types.h"

using base::math::CVector2D;

struct UnkRule_l26f790;  // the rule as its application to a cell's side reads it
struct UnkTimeline;
struct UnkLinks_l26f790;
void fn_710026f790(UnkRule_l26f790* self, UnkTimeline* timeline, UnkNavMesh* mesh, u32 flags, u16 cell_id, u8 side,
                   bool reverse, void* used, UnkLinks_l26f790* links, u32 cell_flags, u32 neighbour_flags);

struct UnkFixedRuleFilter_l270448 {
    u8 pad_0x0[0x64];
    u32 mask;  // 0x64
};

struct UnkFixedRule_l270448 {
    u8 pad_0x0[0x18];
    UnkFixedRuleFilter_l270448* filter;  // 0x18
    CVector2D start;  // 0x20
    CVector2D end;    // 0x28
    u8 pad_0x30[0x44];
    u32 value;  // 0x74
    u8 pad_0x78[0x9];
    bool both_ways;  // 0x81
    u8 pad_0x82[0x6];
    base::global::CStrId name;  // 0x88
};
static_assert(__builtin_offsetof(UnkFixedRule_l270448, name) == 0x88, "layout");

struct UnkFixedRuleActor_l270448 {
    u8 pad_0x0[0x220];
    UnkStruct_7101176ea8* animations;  // 0x220
};

inline bool Near_l270448(f32 t, f32 v) {
    return t - 0.001f <= v && t + 0.001f >= v;
}

inline bool Near_l270448(const CVector2D& t, const CVector2D& v) {
    return Near_l270448(t.x, v.x) && Near_l270448(t.y, v.y);
}

void fn_7100270448(UnkFixedRule_l270448* self, UnkFixedRuleActor_l270448* actor, UnkNavMesh* mesh, u32 a, u32 cell,
                   u8 side, const CVector2D* from, const CVector2D* to, void* c, UnkLinks_l26f790* d, u32 e, u32 f) {
    if (side == 0xff || static_cast<u16>(cell) == 0xffff)
        return;
    if (self->name.data == &g_string_pool->empty || !actor)
        return;

    const CVector2D start = self->start;
    bool reverse;
    if (Near_l270448(start, *from)) {
        const CVector2D end = self->end;
        if (Near_l270448(end, *to)) {
            reverse = false;
        } else if (Near_l270448(CVector2D{-end.x, -end.y}, *to)) {
            if (!self->both_ways)
                return;
            reverse = true;
        } else {
            return;
        }
    } else if (Near_l270448(CVector2D{-start.x, start.y}, *from) &&
               Near_l270448(CVector2D{-self->end.x, self->end.y}, *to)) {
        if (!self->both_ways)
            return;
        reverse = true;
    } else {
        return;
    }

    const u32 mask = self->filter ? self->filter->mask : 0;
    if (mask != 0) {
        const u32 kind = fn_71002b009c(&fn_710027a328(mesh, cell)) & mask;
        if (self->value != kind)
            return;
    }
    if (UnkStruct_7101176ea8* animations = actor->animations) {
        if (void* entry = fn_7101176d34(animations, reinterpret_cast<void*>(self->name.data->Key())))
            fn_710026f790(reinterpret_cast<UnkRule_l26f790*>(self), static_cast<UnkTimeline*>(entry), mesh, a, cell,
                          side, reverse, c, d, e, f);
    }
}
