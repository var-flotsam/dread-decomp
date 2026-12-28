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

struct UnkSmartLinkRule_ovb0112;

void fn_710026f790(UnkSmartLinkRule_ovb0112* self, void* target, UnkNavMesh* mesh, u32 a, u16 cell, u32 b,
                   bool reverse, void* c, void* d, u32 e, u32 f);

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

// Whether `v` is within a thousandth of `t`.
inline bool Near_l270448(f32 t, f32 v) {
    return t - 0.001f <= v && t + 0.001f >= v;
}

inline bool Near_l270448(const CVector2D& t, const CVector2D& v) {
    return Near_l270448(t.x, v.x) && Near_l270448(t.y, v.y);
}

void fn_7100270448(UnkFixedRule_l270448* self, UnkFixedRuleActor_l270448* actor, UnkNavMesh* mesh, u32 a,
                   u16 cell, u32 side, const CVector2D* from, const CVector2D* to, void* c, void* d, u32 e, u32 f) {
    if (static_cast<u8>(side) == 0xff)
        return;
    if (cell != 0xffff) {
        if (self->name.data != &g_string_pool->empty && actor) {
            bool reverse = false;
            if (Near_l270448(CVector2D{self->start.x, self->start.y}, *from)) {
                const CVector2D end = self->end;
                if (!Near_l270448(end, *to)) {
                    if (!Near_l270448(CVector2D{-end.x, -end.y}, *to))
                        return;
                    reverse = true;
                }
            } else {
                if (!Near_l270448(CVector2D{-self->start.x, self->start.y}, *from))
                    return;
                if (!Near_l270448(CVector2D{-self->end.x, self->end.y}, *to))
                    return;
                reverse = true;
            }
            if (reverse && !self->both_ways)
                return;

            if (UnkFixedRuleFilter_l270448* filter = self->filter) {
                u32 mask = filter->mask;
                if (mask != 0) {
                    u32 kind = fn_71002b009c(fn_710027a328(mesh, cell)) & mask;
                    if (self->value != kind)
                        return;
                }
            }
            if (UnkStruct_7101176ea8* animations = actor->animations) {
                if (void* entry = fn_7101176d34(animations, reinterpret_cast<void*>(self->name.data->Key())))
                    fn_710026f790(reinterpret_cast<UnkSmartLinkRule_ovb0112*>(self), entry, mesh, a, cell, side,
                                  reverse, c, d, e, f);
            }
        }
    }
}
