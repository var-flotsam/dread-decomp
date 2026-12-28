// Unit 110 (2D geometry): contact points between two axis-aligned boxes. Each corner of their overlap that lies
// on an edge of both boxes becomes a contact with the two outward normals there; with none and `inside`, the
// centre of the contained box is the only contact.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "game/UnkBox2D.h"
#include "game/UnkContact2D.h"
#include "game/malloc.h"
#include "types.h"

using base::math::CVector2D;

// Up to N contact points, built in place.
template <u32 N>
struct UnkContactList_l12b330 {
    u32 count;
    u8 storage[N * sizeof(UnkContact2D)];

    UnkContact2D* Begin() { return reinterpret_cast<UnkContact2D*>(storage); }

    // The point at `index`; the points up to it are zeroed and counted when it lies past the count.
    UnkContact2D& At(u32 index) {
        u32 size = index + 1;
        if (count < size) {
            __builtin_memset(&storage[count * sizeof(UnkContact2D)], 0, (u64)(size - count) * sizeof(UnkContact2D));
            count = size;
        }
        return Begin()[index];
    }

    // The first point, counted and zeroed when there is none.
    UnkContact2D& First() {
        if (count == 0) {
            __builtin_memset(storage, 0, sizeof(UnkContact2D));
            count = 1;
        }
        return Begin()[0];
    }
};

// Appends the contact at `p`.
inline void AddContact_710012b330(UnkContactList_l12b330<4>* contacts, CVector2D p, CVector2D a, CVector2D b) {
    UnkContact2D contact = {};
    contact.SetPoint(p.x, p.y);
    contact.SetNormalA(a);
    contact.SetNormalB(b);
    contacts->At(contacts->count) = contact;
}

static inline f32 Max_710012b330(f32 a, f32 b) {
    return a > b ? a : b;
}

static inline f32 Min_710012b330(f32 a, f32 b) {
    return a < b ? a : b;
}

static inline UnkBox2D Overlap_710012b330(const UnkBox2D* a, const UnkBox2D* b) {
    return UnkBox2D{Max_710012b330(a->x0, b->x0), Max_710012b330(a->y0, b->y0), Min_710012b330(a->x1, b->x1),
                    Min_710012b330(a->y1, b->y1)};
}

inline bool IsOnEdge_710012b330(const UnkBox2D* box, CVector2D p) {
    return p.x == box->x0 || p.x == box->x1 || p.y == box->y0 || p.y == box->y1;
}

// The same, with the last three tests made together.
inline bool IsOnBorder_710012b330(const UnkBox2D* box, CVector2D p) {
    return p.x == box->x0 || ((p.x == box->x1) | (p.y == box->y0) | (p.y == box->y1));
}

inline bool HoldsCentre_710012b330(const UnkBox2D* box, CVector2D p) {
    return p.x >= box->x0 && ((p.x <= box->x1) & (p.y >= box->y0) & (p.y <= box->y1));
}

inline bool HoldsCorner_710012b330(const UnkBox2D* box, CVector2D p) {
    return p.x >= box->x0 && p.x <= box->x1 && ((p.y >= box->y0) & (p.y <= box->y1));
}

static inline CVector2D Centre_710012b330(const UnkBox2D* box) {
    return CVector2D{(box->x0 + box->x1) * 0.5f, (box->y0 + box->y1) * 0.5f};
}

bool fn_710012b330(const UnkBox2D* a, const void* other, UnkContactBuffer<4>* out, bool inside) {
    const UnkBox2D* b = static_cast<const UnkBox2D*>(other);
    UnkContactList_l12b330<4>* contacts = reinterpret_cast<UnkContactList_l12b330<4>*>(out);
    const UnkBox2D overlap = Overlap_710012b330(a, b);
    const f32 width = overlap.x1 - overlap.x0;
    const f32 height = overlap.y1 - overlap.y0;
    if (Min_710012b330(height, width) >= 0.0f) {
        const CVector2D left_top{overlap.x0, overlap.y1};
        if (IsOnEdge_710012b330(a, left_top) && IsOnEdge_710012b330(b, left_top)) {
            const bool a_leftmost = a->x0 < b->x0;
            const CVector2D normal_a{a_leftmost ? 0.0f : -1.0f, a_leftmost ? 1.0f : 0.0f};
            const CVector2D normal_b{a_leftmost ? -1.0f : 0.0f, a_leftmost ? 0.0f : 1.0f};
            AddContact_710012b330(contacts, left_top, normal_a, normal_b);
        }
        const CVector2D right_bottom{overlap.x1, overlap.y0};
        if (IsOnBorder_710012b330(a, right_bottom) && IsOnBorder_710012b330(b, right_bottom)) {
            const bool a_rightmost = a->x1 > b->x1;
            const CVector2D normal_a{a_rightmost ? 0.0f : 1.0f, a_rightmost ? -1.0f : 0.0f};
            const CVector2D normal_b{a_rightmost ? 1.0f : 0.0f, a_rightmost ? 0.0f : -1.0f};
            AddContact_710012b330(contacts, right_bottom, normal_a, normal_b);
        }
        const CVector2D left_bottom{overlap.x0, overlap.y0};
        if (IsOnBorder_710012b330(a, left_bottom) && IsOnBorder_710012b330(b, left_bottom)) {
            const bool a_leftmost = a->x0 < b->x0;
            const CVector2D normal_a{a_leftmost ? 0.0f : -1.0f, a_leftmost ? -1.0f : 0.0f};
            const CVector2D normal_b{a_leftmost ? -1.0f : 0.0f, a_leftmost ? 0.0f : -1.0f};
            AddContact_710012b330(contacts, left_bottom, normal_a, normal_b);
        }
        const CVector2D right_top{overlap.x1, overlap.y1};
        if (IsOnBorder_710012b330(a, right_top) && IsOnBorder_710012b330(b, right_top)) {
            const bool a_rightmost = a->x1 > b->x1;
            const CVector2D normal_a{a_rightmost ? 0.0f : 1.0f, a_rightmost ? 1.0f : 0.0f};
            const CVector2D normal_b{a_rightmost ? 1.0f : 0.0f, a_rightmost ? 0.0f : 1.0f};
            AddContact_710012b330(contacts, right_top, normal_a, normal_b);
        }

        if (contacts->count == 0 && inside) {
            if (HoldsCentre_710012b330(a, Centre_710012b330(b))) {
                UnkContact2D& first = contacts->First();
                const CVector2D centre = Centre_710012b330(b);
                first.SetPoint(centre.x, centre.y);
            } else if (HoldsCorner_710012b330(b, CVector2D{a->x0, a->y0})) {
                UnkContact2D& first = contacts->First();
                const CVector2D centre = Centre_710012b330(a);
                first.SetPoint(centre.x, centre.y);
            }
        }
    }
    return contacts->count != 0;
}
