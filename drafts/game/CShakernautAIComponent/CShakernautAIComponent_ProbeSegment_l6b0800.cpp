// CShakernautAIComponent: tests a segment from a projected point, offset by a stored 2D vector
// scaled by 4000, against the collision tree with mask 0x20. Names and layouts are placeholders.
#include "base/UnkDestructors.h"
#include "base/math/CVector.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU365.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

struct UnkProbeRefA_l6b0800 {
    base::RefCounted* ptr;
    UnkProbeRefA_l6b0800() : ptr(nullptr) {}
    ~UnkProbeRefA_l6b0800() {
        if (base::RefCounted* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
};
struct UnkProbeRefB_l6b0800 {
    base::RefCounted* ptr;
    UnkProbeRefB_l6b0800() : ptr(nullptr) {}
    ~UnkProbeRefB_l6b0800() {
        if (base::RefCounted* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
};

struct UnkProbeVec_l6b0800 {
    f32 x, y, z;
    UnkProbeVec_l6b0800(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
};

struct UnkProbeHit_l6b0800 {
    UnkProbeRefA_l6b0800 object;
    UnkProbeRefB_l6b0800 field_0x8;
    s32 id;
    UnkProbeVec_l6b0800 point;
    UnkProbeVec_l6b0800 field_0x20;
    UnkProbeVec_l6b0800 normal;
    u32 field_0x38;
    u32 flags;
    u32 field_0x40;

    UnkProbeHit_l6b0800()
        : id(-1), point(0.0f, 0.0f, 0.0f), field_0x20(0.0f, 0.0f, 0.0f), normal(0.0f, 0.0f, 0.0f), field_0x38(0),
          flags(0), field_0x40(0) {}
};
static_assert(sizeof(UnkProbeHit_l6b0800) == 0x48, "hit layout");

struct UnkProbeQuery_l6b0800 {
    void** vtable;
    UnkProbeHit_l6b0800 hit;
    bool field_0x50;
    u32 field_0x54;
    CVector3D origin;
    u64 field_0x68;

    explicit UnkProbeQuery_l6b0800(const CVector3D& o) {
        vtable = g_unk_7101a20fa8 + 2;
        field_0x50 = false;
        origin = o;
        field_0x68 = 0;
    }
    ~UnkProbeQuery_l6b0800() { vtable = g_unk_7101a20ed8 + 2; }
};

struct UnkProbeSegment_l6b0800 {
    CVector2D start;
    CVector2D end;
    CVector2D delta;

    UnkProbeSegment_l6b0800(const CVector2D& s, const CVector2D& e) {
        start.x = s.x;
        start.y = s.y;
        end.x = e.x;
        end.y = e.y;
        delta.x = e.x - s.x;
        delta.y = e.y - s.y;
    }
};

struct UnkProbeOwner_l6b0800 {
    u8 pad_0x0[0x14810];
    CVector2D direction;  // 0x14810
};

bool fn_71006b0800(UnkProbeOwner_l6b0800* self, const CVector3D* pos) {
    UnkGameManager* gm = g_unk_7101d47310;
    UnkTree* tree = gm->field_0x608 ? static_cast<UnkTree*>(gm->field_0x608->field_0x820) : nullptr;
    CVector2D from;
    UnkProbeQuery_l6b0800 query(*pos);
    fn_710007b430(&from, pos);
    CVector2D at;
    fn_710007b430(&at, pos);
    UnkProbeSegment_l6b0800 segment(
        from, CVector2D{self->direction.x * 4000.0f + at.x, self->direction.y * 4000.0f + at.y});
    return fn_7100d5c518(tree, 0x20, reinterpret_cast<const UnkBox*>(&segment), &query, 2);
}
