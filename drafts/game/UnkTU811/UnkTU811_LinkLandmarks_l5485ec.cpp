// CEmmyAIComponent's unit (tools/tu_map.py unit 811): the start-up step that turns the automatic smart links of
// the E.M.M.I. into navigation links. Each definition names a start landmark and a list of end landmarks; where
// the mesh has a side below both ends, a link between the two sides is appended to the definition.
// Names and layouts are placeholders.
#include "base/CountedRef.h"
#include "base/UnkIdKindKey.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/UnkNavMeshManager.h"
#include "game/UnkObject_0x100.h"
#include "game/UnkSweep2D.h"
#include "game/UnkTU376.h"
#include "game/UnkXformNode.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CRntVector;
using base::math::CVector2D;
using base::math::CVector3D;

struct UnkAIObject_l0f9e2c;
struct UnkSelf_2b6280;
struct UnkPoint2_l2b5aa8;
struct UnkLinkKeys_l2b5aa8;
struct UnkLinkRecord_l2b5aa8;

// The record of a navigation link.
struct UnkRecord_b0194 {
    u64 raw[0x20];
    UnkRecord_b0194() { fn_71002b57bc(reinterpret_cast<UnkObject_0x100*>(this)); }
    UnkRecord_b0194(const UnkRecord_b0194& o) {
        fn_71002b58c0(reinterpret_cast<UnkObject_0x100*>(this), reinterpret_cast<const UnkObject_0x100*>(&o));
    }
    UnkRecord_b0194(UnkRecord_b0194&& o) {
        fn_71002b58c0(reinterpret_cast<UnkObject_0x100*>(this), reinterpret_cast<const UnkObject_0x100*>(&o));
    }
    ~UnkRecord_b0194() { fn_71002b6094(reinterpret_cast<UnkObject_0x100*>(this)); }
};
static_assert(sizeof(UnkRecord_b0194) == 0x100, "UnkRecord_b0194 layout");

void fn_71010f9e2c(UnkAIObject_l0f9e2c* self);
UnkRecord_b0194* fn_71005499f8(CRntVector<UnkRecord_b0194>* self, u32 index);
void fn_71002b6280(UnkSelf_2b6280* self, UnkWeakTarget* other);
void fn_71002b5aa8(UnkLinkRecord_l2b5aa8* self, const u16* from_id, const u8* from_kind,
                   const UnkPoint2_l2b5aa8* from_point, const base::math::Vector3* from_pos, u32 from_value,
                   const u16* to_id, const u8* to_kind, const UnkPoint2_l2b5aa8* to_point,
                   const base::math::Vector3* to_pos, u32 to_value, const base::global::CStrId* name, bool flag_a,
                   f32 a, f32 b, bool flag_b, bool flag_c, f32 c, const CRntVector<u16>* entries,
                   const UnkLinkKeys_l2b5aa8* keys_a, const UnkLinkKeys_l2b5aa8* keys_b,
                   const UnkLinkKeys_l2b5aa8* keys_c);

// A 2D point; it can be made from the x and y of a 3D one.
struct UnkPoint_l5485ec {
    f32 x;
    f32 y;

    UnkPoint_l5485ec(f32 x_, f32 y_) : x(x_), y(y_) {}
    UnkPoint_l5485ec(const CVector3D& v) { fn_710007b430(reinterpret_cast<CVector2D*>(this), &v); }
    UnkPoint_l5485ec(const UnkPoint_l5485ec& o) : x(o.x), y(o.y) {}

    UnkPoint_l5485ec operator+(const UnkPoint_l5485ec& o) const { return UnkPoint_l5485ec(x + o.x, y + o.y); }
    UnkPoint_l5485ec operator-(const UnkPoint_l5485ec& o) const { return UnkPoint_l5485ec(x - o.x, y - o.y); }
    UnkPoint_l5485ec operator*(f32 s) const { return UnkPoint_l5485ec(x * s, y * s); }
};

struct UnkSweep_l5485ec {
    UnkPoint_l5485ec start;
    UnkPoint_l5485ec end;
    UnkPoint_l5485ec delta;

    UnkSweep_l5485ec(const UnkPoint_l5485ec& s, const UnkPoint_l5485ec& e) : start(s), end(e), delta(e - s) {}
};

// What fn_7100ebfa7c finds: no cell (0xffff) and no side (0xff) until then.
struct UnkSweepHit_l5485ec {
    u16 cell;
    u8 side;
    CVector3D point;
    CVector3D field_0x10;
    CVector3D field_0x1c;
    f32 fraction;
    f32 field_0x2c;

    UnkSweepHit_l5485ec()
        : cell(0xffff), side(0xff), point{0.0f, 0.0f, 0.0f}, field_0x10{0.0f, 0.0f, 0.0f},
          field_0x1c{0.0f, 0.0f, 0.0f}, fraction(0.0f), field_0x2c(0.0f) {}
};
static_assert(sizeof(UnkSweepHit_l5485ec) == 0x30, "UnkSweepHit_l5485ec layout");

// The scene object a landmark leads to.
struct UnkLandmark_l5485ec {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38

    CVector3D Position() const { return CVector3D{xform.m[0][3], xform.m[1][3], xform.m[2][3]}; }
    CVector3D Up() {
        const base::math::Matrix44& m = xform.GetMatrix();
        return CVector3D{m.m[1], m.m[5], m.m[9]};
    }
};

struct UnkLandmarkHandle_l5485ec : base::RefCounted {
    UnkLandmark_l5485ec* target;  // 0x10
};

// A link to an object of the scene (CGameLink's layout), resolved on first use.
struct UnkLandmarkLink_l5485ec {
    u8 pad_0x0[0x8];
    u8 source[0x28];  // 0x8
    u32 state;        // 0x30: 1 until resolved, then 2
    u8 pad_0x34[4];
    base::CountedRef handle;  // 0x38

    UnkLandmark_l5485ec* Get() {
        if (state == 1) {
            {
                UnkRefPtr fresh = fn_710023b580(source);
                fn_7100234f78(&handle, reinterpret_cast<const base::CountedRef*>(&fresh));
            }
            state = 2;
        }
        auto* h = static_cast<UnkLandmarkHandle_l5485ec*>(handle.ptr);
        return h ? h->target : nullptr;
    }
};
static_assert(sizeof(UnkLandmarkLink_l5485ec) == 0x40, "UnkLandmarkLink_l5485ec layout");

// CEmmyAutoGlobalSmartLinkDef: the landmarks (reflected) and the links made from them.
struct UnkSmartLinkDef_l5485ec {
    void* vtable;
    UnkLandmarkLink_l5485ec start;             // 0x8
    CRntVector<UnkLandmarkLink_l5485ec> ends;  // 0x48
    UnkLandmarkLink_l5485ec activateShape;     // 0x70
    bool field_0xb0;
    CRntVector<UnkRecord_b0194> links;  // 0xb8
};
static_assert(__builtin_offsetof(UnkSmartLinkDef_l5485ec, links) == 0xb8, "UnkSmartLinkDef_l5485ec layout");

struct UnkEmmyAI_l5485ec {
    u8 pad_0x0[0x30];
    UnkWeakTarget* owner;  // 0x30
    u8 pad_0x38[0x2a688 - 0x38];
    CRntVector<UnkSmartLinkDef_l5485ec*> smartLinks;  // 0x2a688
};
static_assert(__builtin_offsetof(UnkEmmyAI_l5485ec, smartLinks) == 0x2a688, "UnkEmmyAI_l5485ec layout");

// The element at `index` (the array's GrowAt, out of line).
UnkSmartLinkDef_l5485ec** fn_71005497c4(CRntVector<UnkSmartLinkDef_l5485ec*>* self, u32 index);

// The head of a link record.
struct UnkLinkFlags_l5485ec {
    bool valid;
    u8 pad_0x1[0x40];
    bool field_0x41;
};

template <class T>
struct UnkList_l5485ec : CRntVector<T> {
    UnkList_l5485ec() : CRntVector<T>(0xf) {}
    ~UnkList_l5485ec() { this->Free(); }
};
using UnkCells_l5485ec = UnkList_l5485ec<u16>;
using UnkSides_l5485ec = UnkList_l5485ec<UnkIdKindKey>;

static inline UnkNavMeshManager* NavMeshManager() {
    UnkNavMeshManager* manager = g_unk_71726a4510;
    if (!manager) {
        manager = static_cast<UnkNavMeshManager*>(AllocateObject(0x62ec8, 0x3f));
        fn_7100ebf278(manager);
        g_unk_71726a4510 = manager;
    }
    return manager;
}

static inline bool Sweep(const UnkSweep_l5485ec& sweep, UnkSweepHit_l5485ec* hit) {
    return fn_7100ebfa7c(NavMeshManager(), reinterpret_cast<const UnkSweep2D*>(&sweep), reinterpret_cast<Result*>(hit),
                         90.0f, 1, -1.0f);
}

// The record as it is built: from the start's side to the end's, taking no time.
struct alignas(8) UnkBuiltRecord_l5485ec {
    u8 storage[0x100];

    UnkBuiltRecord_l5485ec(const u16& from_cell, const u8& from_side, const UnkPoint_l5485ec& from_point,
                           const base::math::Vector3& from_angle, const u16& to_cell, const u8& to_side,
                           const UnkPoint_l5485ec& to_point, const base::math::Vector3& to_angle,
                           const UnkCells_l5485ec& cells, const UnkSides_l5485ec& sides,
                           const UnkSides_l5485ec& from_sides, const UnkSides_l5485ec& to_sides) {
        fn_71002b5aa8(reinterpret_cast<UnkLinkRecord_l2b5aa8*>(this), &from_cell, &from_side,
                      reinterpret_cast<const UnkPoint2_l2b5aa8*>(&from_point), &from_angle, 0, &to_cell, &to_side,
                      reinterpret_cast<const UnkPoint2_l2b5aa8*>(&to_point), &to_angle, 0, &g_empty_str_id, false,
                      0.0f, 0.0f, false, false, 0.0f, &cells, reinterpret_cast<const UnkLinkKeys_l2b5aa8*>(&sides),
                      reinterpret_cast<const UnkLinkKeys_l2b5aa8*>(&from_sides),
                      reinterpret_cast<const UnkLinkKeys_l2b5aa8*>(&to_sides));
    }
    ~UnkBuiltRecord_l5485ec() { fn_71002b6094(reinterpret_cast<UnkObject_0x100*>(this)); }

    UnkRecord_b0194&& Record() { return reinterpret_cast<UnkRecord_b0194&&>(*this); }
};

void fn_71005485ec(UnkEmmyAI_l5485ec* self) {
    const f32 kAbove = 10.0f;
    const f32 kBelow = 110.0f;

    fn_71010f9e2c(reinterpret_cast<UnkAIObject_l0f9e2c*>(self));
    for (u32 i = 0; i < self->smartLinks.count; ++i) {
        UnkSmartLinkDef_l5485ec*& def = *fn_71005497c4(&self->smartLinks, i);
        if (!def->start.Get() || def->ends.count == 0)
            continue;

        const UnkPoint_l5485ec from(def->start.Get()->Position());
        u16 from_cell = 0xffff;
        u8 from_side = 0xff;
        const UnkSweep_l5485ec from_sweep(UnkPoint_l5485ec(def->start.Get()->Up()) * kAbove + from,
                                          from - UnkPoint_l5485ec(def->start.Get()->Up()) * kBelow);
        UnkSweepHit_l5485ec from_hit;
        if (Sweep(from_sweep, &from_hit)) {
            from_cell = from_hit.cell;
            from_side = from_hit.side;
        }
        if (from_cell == 0xffff || from_side == 0xff)
            continue;

        def->links.Reserve(def->ends.count);
        for (UnkLandmarkLink_l5485ec& end : def->ends) {
            if (!end.Get())
                continue;

            const UnkPoint_l5485ec to(end.Get()->Position());
            u16 to_cell = 0xffff;
            u8 to_side = 0xff;
            const UnkSweep_l5485ec to_sweep(UnkPoint_l5485ec(end.Get()->Up()) * kAbove + to,
                                            to - UnkPoint_l5485ec(end.Get()->Up()) * kBelow);
            UnkSweepHit_l5485ec to_hit;
            if (Sweep(to_sweep, &to_hit)) {
                to_cell = to_hit.cell;
                to_side = to_hit.side;
            }
            if (to_cell == 0xffff || to_side == 0xff)
                continue;

            UnkCells_l5485ec cells;
            UnkSides_l5485ec sides;
            UnkSides_l5485ec from_sides;
            UnkSides_l5485ec to_sides;
            cells.PushBackCopy(from_cell);
            cells.PushBackCopy(to_cell);
            sides.PushBackCopy(UnkIdKindKey(from_cell, from_side));
            sides.PushBackCopy(UnkIdKindKey(to_cell, to_side));
            from_sides.PushBackCopy(UnkIdKindKey(from_cell, from_side));
            to_sides.PushBackCopy(UnkIdKindKey(to_cell, to_side));

            def->links.EmplaceBack(UnkBuiltRecord_l5485ec(from_cell, from_side, from,
                                                           def->start.Get()->xform.GetAngle(), to_cell, to_side, to,
                                                           end.Get()->xform.GetAngle(), cells, sides, from_sides,
                                                           to_sides)
                                        .Record());
            UnkRecord_b0194* link = fn_71005499f8(&def->links, def->links.count - 1);
            fn_71002b6280(reinterpret_cast<UnkSelf_2b6280*>(link), self->owner);
            UnkLinkFlags_l5485ec* flags = reinterpret_cast<UnkLinkFlags_l5485ec*>(link);
            flags->field_0x41 = true;
            flags->valid = false;
        }
    }
}
