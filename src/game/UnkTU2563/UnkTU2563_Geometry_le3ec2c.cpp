// Unit 2563 (CMinimapData hint): rebuilds the map's geometry records from the scenario's collision entries (one
// record per entry that does not fit in the shared one, then the shared one), and sets up the cells over the
// bounds of all of them.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkFreedVectorPair.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/Vector3.h"
#include "game/CGoliathXBurstProjectionBombMovement.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2563.h"
#include "game/UnkTU2566.h"
#include "types.h"

using base::global::CRntVector;
using base::global::CStrId;
using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;

// A vector that frees its storage when destroyed.
template <class T>
struct UnkOwnedVector_le3ec2c : CRntVector<T> {
    explicit UnkOwnedVector_le3ec2c(u32 flags) : CRntVector<T>(flags) {}
    ~UnkOwnedVector_le3ec2c() { this->Free(); }
};

struct UnkVertices_le3ec2c : UnkOwnedVector_le3ec2c<Vector3> {
    using UnkOwnedVector_le3ec2c::UnkOwnedVector_le3ec2c;

    void PushBack(const Vector3& v) {
        fn_710058c768(reinterpret_cast<UnkPushedVector*>(this), reinterpret_cast<const UnkValues3*>(&v));
    }
    UnkVertices_le3ec2c& operator=(const UnkVertices_le3ec2c& other) {
        if (this != &other) {
            Clear();
            Reserve(other.capacity);
            for (const Vector3& v : other)
                PushBack(v);
        }
        return *this;
    }
};

struct UnkIndices_le3ec2c : UnkOwnedVector_le3ec2c<u16> {
    using UnkOwnedVector_le3ec2c::UnkOwnedVector_le3ec2c;

    UnkIndices_le3ec2c& operator=(const UnkIndices_le3ec2c& other) {
        CRntVector<u16>::operator=(other);
        return *this;
    }
};

inline CVector2D Min_le3ec2c(const CVector2D& a, const CVector2D& b) {
    return {a.x < b.x ? a.x : b.x, a.y < b.y ? a.y : b.y};
}

inline CVector2D Max_le3ec2c(const CVector2D& a, const CVector2D& b) {
    return {a.x > b.x ? a.x : b.x, a.y > b.y ? a.y : b.y};
}

inline void Splat_le3ec2c(CVector2D& out, const f32& value) {
    out.x = value;
    out.y = value;
}

struct UnkGeometry_le3ec2c {
    UnkVertices_le3ec2c vertices{0xf};              // 0x0
    UnkIndices_le3ec2c indices{0xf};                // 0x28
    CVector2D min{__FLT_MAX__, __FLT_MAX__};        // 0x50
    CVector2D max{-__FLT_MAX__, -__FLT_MAX__};      // 0x58

    void UpdateBounds() {
        Splat_le3ec2c(min, __FLT_MAX__);
        max = {-__FLT_MAX__, -__FLT_MAX__};
        for (const Vector3& v : vertices) {
            CVector2D p;
            fn_710007b430(&p, reinterpret_cast<const CVector3D*>(&v));
            min = Min_le3ec2c(min, p);
            max = Max_le3ec2c(max, p);
        }
    }
};
static_assert(sizeof(UnkGeometry_le3ec2c) == 0x60, "UnkGeometry_le3ec2c layout");

// Works on a new record's vertices and indices, before its bounds.
void fn_7100e3dc3c(UnkGeometry_le3ec2c* geometry);

struct UnkGeometries_le3ec2c : CRntVector<UnkGeometry_le3ec2c> {
    inline void Resize(u32 n) {
        fn_7100e52b58(reinterpret_cast<UnkPairArray*>(this), n);
        for (u32 i = count; i < n; ++i)
            new (&data[i]) UnkGeometry_le3ec2c();
        count = n;
    }
    UnkGeometry_le3ec2c& Last() {
        UnkGeometry_le3ec2c* end = &data[count];
        return count ? end[-1] : *end;
    }
};

struct UnkCollisionEntry_le3ec2c {
    u8 pad_0x0[0x208];
};

struct UnkScenario_le3ec2c {
    u8 pad_0x0[0x3f8];
    u8 field_0x3f8[0x7d0 - 0x3f8];
    UnkCollisionEntry_le3ec2c* entries;  // 0x7d0
    u32 entry_count;                     // 0x7d8
};

struct UnkNavCellSet_l2b3ccc;
struct UnkNavMesh;
bool fn_71002b3ccc(UnkNavCellSet_l2b3ccc* self, UnkNavMesh* mesh, u32 max_vertices, CVector2D* min,
                   CVector2D* max, base::global::CRntVector<base::math::Vector3>* vertices,
                   base::global::CRntVector<u16>* indices);

// Appends the entry's geometry to the two vectors and gives its bounds; false when it would pass `limit` vertices.
static inline bool AppendEntry(UnkCollisionEntry_le3ec2c* entry, void* collision, u32 limit, CVector2D* min,
                               CVector2D* max, UnkVertices_le3ec2c* vertices, UnkIndices_le3ec2c* indices) {
    return fn_71002b3ccc(reinterpret_cast<UnkNavCellSet_l2b3ccc*>(entry), static_cast<UnkNavMesh*>(collision), limit,
                         min, max, reinterpret_cast<base::global::CRntVector<base::math::Vector3>*>(vertices),
                         reinterpret_cast<base::global::CRntVector<u16>*>(indices));
}

// The map's cells, named after the scenario they cover.
struct UnkCells_le3ec2c {
    CStrId scenario;
};

void fn_7100e78338(UnkCells_le3ec2c* self, void* collision, const CVector2D* min, const CVector2D* max);

struct UnkMinimapData_le3ec2c {
    u8 pad_0x0[0x60];
    UnkCells_le3ec2c cells;  // 0x60
    u8 pad_0x68[0x5fd8 - 0x68];
    UnkGeometries_le3ec2c geometries;  // 0x5fd8
};
static_assert(__builtin_offsetof(UnkMinimapData_le3ec2c, geometries) == 0x5fd8, "geometries");

// Statics of this TU that aren't reconstructed: padding that puts the descriptors at
// their original offsets in the TU's merged globals (see layout_gap in gen_reflection.py).
namespace {
alignas(8) char unk_statics_0[0x8];
alignas(8) char unk_statics_1[0x8];
alignas(8) char unk_statics_2[0x8];
alignas(8) char unk_statics_3[0x8];
alignas(8) char unk_statics_4[0x8];
alignas(8) char unk_statics_5[0x8];
alignas(8) char unk_statics_6[0x8];
alignas(8) char unk_statics_7[0x8];
alignas(8) char unk_statics_8[0x8];
alignas(8) char unk_statics_9[0x8];
alignas(8) char unk_statics_10[0x8];
alignas(8) char unk_statics_11[0x8];
alignas(8) char unk_statics_12[0x8];
alignas(8) char unk_statics_13[0x8];
alignas(8) char unk_statics_14[0x8];
alignas(8) char unk_statics_15[0x8];
alignas(8) char unk_statics_16[0x8];
alignas(8) char unk_statics_17[0x8];
alignas(8) char unk_statics_18[0x8];
alignas(8) char unk_statics_19[0x8];
alignas(8) char unk_statics_20[0x8];
alignas(8) char unk_statics_21[0x8];
char unk_statics_anchor;
}  // namespace
// CLEANUP(steering): padding: the unit's string ids between the cell sizes and their guards
void refl_UnkStaticsUse_7100e3ec2c(void** out) {
    out[0] = unk_statics_0;
    out[1] = unk_statics_1;
    out[2] = unk_statics_2;
    out[3] = unk_statics_3;
    out[4] = unk_statics_4;
    out[5] = unk_statics_5;
    out[6] = unk_statics_6;
    out[7] = unk_statics_7;
    out[8] = unk_statics_8;
    out[9] = unk_statics_9;
    out[10] = unk_statics_10;
    out[11] = unk_statics_11;
    out[12] = unk_statics_12;
    out[13] = unk_statics_13;
    out[14] = unk_statics_14;
    out[15] = unk_statics_15;
    out[16] = unk_statics_16;
    out[17] = unk_statics_17;
    out[18] = unk_statics_18;
    out[19] = unk_statics_19;
    out[20] = unk_statics_20;
    out[21] = unk_statics_21;
    out[22] = &unk_statics_anchor;
}

// CLEANUP(steering): padding: the unit's string ids between the cell sizes and their guards
void fn_7100e3ec2c(UnkMinimapData_le3ec2c* self) {
    constexpr u32 kMaxVertices = 60000;

    UnkScenario_le3ec2c* scenario = reinterpret_cast<UnkScenario_le3ec2c*>(g_unk_7101d47310->field_0x608);
    u32 entry_count = scenario->entry_count;
    void* collision = scenario->field_0x3f8;

    UnkVertices_le3ec2c vertices(0xf);
    vertices.Reserve(kMaxVertices);
    UnkIndices_le3ec2c indices(0xf);
    indices.Reserve(kMaxVertices * 2);

    self->geometries.Clear();

    CVector2D min = {__FLT_MAX__, __FLT_MAX__};
    CVector2D max = {__FLT_MIN__, __FLT_MIN__};
    for (u32 i = 0; i < entry_count; ++i) {
        CVector2D entry_min = {0.0f, 0.0f};
        CVector2D entry_max = {0.0f, 0.0f};
        if (!AppendEntry(&scenario->entries[i], collision, kMaxVertices, &entry_min, &entry_max, &vertices,
                         &indices)) {
            self->geometries.Resize(self->geometries.count + 1);
            UnkGeometry_le3ec2c& geometry = self->geometries.Last();
            geometry.vertices = vertices;
            geometry.indices = indices;
            fn_7100e3dc3c(&geometry);
            geometry.UpdateBounds();
            vertices.Clear();
            indices.Clear();
            AppendEntry(&scenario->entries[i], collision, kMaxVertices, &entry_min, &entry_max, &vertices,
                        &indices);
        }
        if (entry_min.x < min.x)
            min.x = entry_min.x;
        if (entry_min.y < min.y)
            min.y = entry_min.y;
        if (entry_max.x > max.x)
            max.x = entry_max.x;
        if (entry_max.y > max.y)
            max.y = entry_max.y;
    }

    // Flatten what is left to one height.
    Vector3* vertex = vertices.begin();
    Vector3* vertices_end = vertices.end();
    while (vertex != vertices_end)
        (vertex++)->z = 200.0f;
    if (vertices.count != 0) {
        self->geometries.Resize(self->geometries.count + 1);
        UnkGeometry_le3ec2c& geometry = self->geometries.Last();
        geometry.vertices = vertices;
        geometry.indices = indices;
        fn_7100e3dc3c(&geometry);
        geometry.UpdateBounds();
    }

    static const f32 s_cell_width = g_unk_710164be30 + g_unk_710164be30;
    static const f32 s_cell_height = g_unk_710164be30 + g_unk_710164be30;
    const f32 cell_width = s_cell_width;
    const f32 cell_height = s_cell_height;
    max.x += cell_width;
    max.y += cell_height;
    min.x -= cell_width;
    min.y -= cell_height;

    self->cells.scenario = *fn_7100de9bf8(g_unk_7101d47310);
    fn_7100e78338(&self->cells, collision, &min, &max);
}
