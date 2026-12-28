// game::logic::collision::CPolygonCollectionShape's unit (tools/tu_map.py unit 2515): reads the shape's polygons
// from a file (a count, then for each its vertex count, a float, the vertices, a flag and the bounds), then the
// shape's bounds, and calls the shape's virtual slot 0x80.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntFile.h"
#include "base/global/CRntVector.h"
#include "base/math/Vector3.h"
#include "game/UnkTU108.h"
#include "types.h"

using base::global::CRntFile;
using base::global::CRntVector;
using base::math::Vector3;

// A 2D point copied word by word.
struct UnkVec2_ld62ec0 {
    f32 x, y;

    UnkVec2_ld62ec0(f32 x, f32 y) : x(x), y(y) {}
    UnkVec2_ld62ec0(const UnkVec2_ld62ec0& o) : x(o.x), y(o.y) {}
    UnkVec2_ld62ec0& operator=(const UnkVec2_ld62ec0& o) {
        x = o.x;
        y = o.y;
        return *this;
    }
};

// A polygon: its vertices, flags, bounds and two words (UnkTileOutline of game/UnkTileOutline.h, whose points and
// bounds copy as one block where the original copies them word by word).
struct UnkPolygon_ld62ec0 {
    CRntVector<Vector3> vertices;
    f32 field_0x28;
    bool closed;          // 0x2c
    bool box_dirty;       // 0x2d
    UnkVec2_ld62ec0 min;  // 0x30
    UnkVec2_ld62ec0 max;  // 0x38
    u32 field_0x40;

    UnkPolygon_ld62ec0()
        : vertices(7), field_0x28(0.0f), closed(false), box_dirty(true), min(3.4028235e38f, 3.4028235e38f),
          max(-3.4028235e38f, -3.4028235e38f), field_0x40(0) {}
    ~UnkPolygon_ld62ec0() { vertices.Free(); }

    void Clear() {
        vertices.Clear();
        field_0x28 = 0.0f;
        closed = false;
        box_dirty = true;
    }
    void SetBounds(UnkVec2_ld62ec0 lo, UnkVec2_ld62ec0 hi) {
        min = lo;
        max = hi;
        box_dirty = false;
    }
};
static_assert(sizeof(UnkPolygon_ld62ec0) == 0x48, "layout");

struct UnkPolygons_ld62ec0 : CRntVector<UnkPolygon_ld62ec0> {
    // Out of line: grows the storage to at least n polygons.
    void Reserve(u32 n) asm("fn_710011f1ec");
};

struct UnkPolygonCollectionShape;

struct UnkPolygonCollectionShape_ld62ec0 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60();
    virtual void vf_0x68();
    virtual void vf_0x70();
    virtual void vf_0x78();
    virtual void vf_0x80();
    u8 pad_0x8[0xa0];
    UnkPolygons_ld62ec0 polygons;  // 0xa8
    UnkVec2_ld62ec0 min;           // 0xd0
    UnkVec2_ld62ec0 max;           // 0xd8
    bool box_dirty;                // 0xe0

    void SetBounds(UnkVec2_ld62ec0 lo, UnkVec2_ld62ec0 hi) {
        min = lo;
        max = hi;
        box_dirty = false;
    }
};
static_assert(__builtin_offsetof(UnkPolygonCollectionShape_ld62ec0, box_dirty) == 0xe0, "layout");

// A vertex as fn_7100118b94 takes it: the point and the word the file has for it.
struct UnkPolygonVertex_ld62ec0 {
    UnkVec2_ld62ec0 pos;
    u32 field_0x8;

    UnkPolygonVertex_ld62ec0(const UnkVec2_ld62ec0& pos, u32 word) : pos(pos), field_0x8(word) {}
};

template <class T>
static inline void Read(CRntFile* file, T* value) {
    CRntFile_Read(file, value, sizeof(T), 1);
}

// Sets the polygon count, building the new polygons and destroying the dropped ones.
static inline void Resize(UnkPolygons_ld62ec0& v, u32 n) {
    if (v.count < n) {
        v.Reserve(n);
        for (u32 i = v.count; i < n; ++i)
            new (&v.data[i]) UnkPolygon_ld62ec0();
    } else if (v.count > n) {
        for (u32 i = n; i < v.count; ++i)
            v.data[i].~UnkPolygon_ld62ec0();
    } else {
        return;
    }
    v.count = n;
}

// The polygon at `index`, growing the array to it when it may grow.
static inline UnkPolygon_ld62ec0& At(UnkPolygons_ld62ec0& v, u32 index) {
    if (v.grow_on_access && v.count <= index) {
        u32 capacity = v.capacity;
        if (capacity <= index && v.step != 0)
            capacity = (index / v.step + 1) * v.step;
        v.Reserve(capacity);
        u32 n = index + 1;
        v.Reserve(n);
        for (u32 i = v.count; i < n; ++i)
            new (&v.data[i]) UnkPolygon_ld62ec0();
        v.count = n;
    }
    return v.data[index];
}

void fn_7100d62ec0(UnkPolygonCollectionShape* shape, CRntFile* file) {
    auto* self = reinterpret_cast<UnkPolygonCollectionShape_ld62ec0*>(shape);
    self->polygons.Clear();
    self->box_dirty = true;
    u32 count = 0;
    Read(file, &count);
    Resize(self->polygons, count);
    self->box_dirty = true;

    for (u32 i = 0; i < count; ++i) {
        u32 vertex_count = 0;
        f32 value = 0.0f;
        Read(file, &vertex_count);
        Read(file, &value);

        UnkPolygon_ld62ec0& polygon = At(self->polygons, i);
        polygon.Clear();
        polygon.vertices.Reserve(vertex_count);
        polygon.field_0x28 = value;
        for (u32 j = 0; j < vertex_count; ++j) {
            UnkVec2_ld62ec0 pos(0.0f, 0.0f);
            u32 word = 1;
            Read(file, &pos);
            Read(file, &word);
            UnkPolygonVertex_ld62ec0 vertex(pos, word);
            fn_7100118b94(&polygon, reinterpret_cast<UnkVec3_71003e6530*>(&vertex));
        }

        bool closed = true;
        Read(file, &closed);
        fn_7100119f98(reinterpret_cast<UnkTileOutline*>(&polygon), closed);
        UnkVec2_ld62ec0 min(0.0f, 0.0f);
        UnkVec2_ld62ec0 max(0.0f, 0.0f);
        Read(file, &min);
        Read(file, &max);
        polygon.SetBounds(min, max);
    }

    UnkVec2_ld62ec0 min(0.0f, 0.0f);
    UnkVec2_ld62ec0 max(0.0f, 0.0f);
    Read(file, &min);
    Read(file, &max);
    self->SetBounds(min, max);
    self->vf_0x80();
}
