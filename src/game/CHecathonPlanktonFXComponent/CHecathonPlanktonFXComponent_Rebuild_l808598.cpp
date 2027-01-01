// CHecathonPlanktonFXComponent (tools/tu_map.py unit 1271): rebuilds the effect for the area's polygon. Each
// floor edge gets an emitter whose points stand a tile apart along it, emitters without an edge are put back,
// and the polygon's outline, seen from `position`, becomes the strip's triangles.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>
#include <new>

#include "base/FixedVector.h"
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/math/CVector4D.h"
#include "base/math/CVectorOps.h"
#include "base/math/IsNear.h"
#include "base/math/UnkScaleTolerance.h"
#include "base/math/UnkSegment2D.h"
#include "base/math/Vector3.h"
#include "base/spatial/UnkPolygon2D.h"
#include "game/UnkActor.h"
#include "game/UnkCopiedVector.h"
#include "game/UnkModel.h"
#include "game/UnkPlanktonEmitter_l808234.h"
#include "game/UnkPlanktonFX_l808234.h"
#include "game/UnkPlanktonInstance_b44a2.h"
#include "game/UnkPolygonEdges.h"
#include "game/UnkRenderManager.h"
#include "game/UnkSceneObject.h"
#include "game/UnkTU109.h"
#include "game/UnkTU252.h"
#include "game/UnkTU315.h"
#include "game/UnkTU83.h"
#include "game/logic/collision/UnkPolygonHit.h"
#include "game/malloc.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::CVector4D;
using base::math::UnkVector4D;
using base::math::Vector3;

struct UnkPlanktonPolygons_l808598 {
    u8 pad_0x0[0xa8];
    u8 pool[0x48];  // the polygons (UnkPool_0x48)
};

// A floor edge: a segment whose length is not computed.
struct UnkFloorEdge_l808598 {
    f32 start_x;
    f32 start_y;
    f32 end_x;
    f32 end_y;
    f32 length;

    explicit UnkFloorEdge_l808598(const UnkSegment2D& seg)
        : start_x(seg.start.x), start_y(seg.start.y), end_x(seg.end.x), end_y(seg.end.y), length(-1.0f) {}
};

// The strip's model as the scene object it also is (as fn_710080d3a8 takes it).
static inline UnkSceneObject* Scene(UnkModel* model) {
    return reinterpret_cast<UnkSceneObject*>(model);
}

// The actor's position: the translation column of its transform.
static inline CVector3D Position(const UnkActor* actor) {
    return {actor->field_0x44, actor->field_0x54, actor->field_0x64};
}

static inline UnkPlanktonInstance_b44a2* Instance(UnkModel* model) {
    return fn_71001be428(Scene(model)->field_0x130);
}

// A vertex's second word, as the bits the original tests.
static inline u32 Flags(const UnkPolygonVertex& vertex) {
    return reinterpret_cast<const u32&>(vertex.field_0x8);
}

// Where a point stands (its field_0x8).
static inline UnkVec2Result& Place(UnkPlanktonPoint_l808234& point) {
    return reinterpret_cast<UnkVec2Result&>(point.field_0x8);
}

static inline CVector2D Sub(const CVector2D& a, const CVector2D& b) {
    return CVector2D{a.x - b.x, a.y - b.y};
}

static inline CVector2D Plus(const CVector2D& a, const CVector2D& b) {
    return CVector2D{a.x + b.x, a.y + b.y};
}

static inline f32 SquaredLength(const CVector2D& v) {
    return v.x * v.x + v.y * v.y;
}

static inline f32 SquaredDistance(const CVector2D& a, const CVector2D& b) {
    return (a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y);
}

static inline CVector2D Normalized(CVector2D v) {
    f32 length = sqrtf(SquaredLength(v));
    if (length != 0.0f)
        return CVector2D{v.x / length, v.y / length};
    return v;
}

// Whether two points are the same within the game's tolerance.
inline bool SamePoint_l808598(const CVector2D* a, const CVector2D* b) {
    return a->x - g_unk_7101647774 <= b->x && a->x + g_unk_7101647774 >= b->x &&
           a->y - g_unk_7101647774 <= b->y && a->y + g_unk_7101647774 >= b->y;
}

static inline bool SamePoint(const Vector3* a, const Vector3* b) {
    return a->x - 0.001f <= b->x && a->x + 0.001f >= b->x && a->y - 0.001f <= b->y && a->y + 0.001f >= b->y &&
           a->z - 0.001f <= b->z && a->z + 0.001f >= b->z;
}

// CRntVector::PushBackCopy, with the count read again after the array when the element is built.
static inline void Append(base::global::CRntVector<Vector3>& list, const Vector3& value) {
    u32 n = list.count;
    u32 old_capacity = list.capacity;
    u32 new_capacity = old_capacity;
    if (old_capacity <= n && list.step != 0)
        new_capacity = (n / list.step + 1) * list.step;
    if ((s32)n >= (s32)new_capacity)
        for (;;) {
        }
    list.Reserve(new_capacity);
    new (&list.data[list.count]) Vector3(value);
    ++list.count;
}

// The first corner like `point`, or the end.
static inline Vector3* Find(base::global::CRntVector<Vector3>& corners, const Vector3& point) {
    for (u32 i = 0; i < corners.count; ++i)
        if (SamePoint(&corners.data[i], &point))
            return &corners.data[i];
    return corners.end();
}

// The middle of the tile `x` lies on.
inline f32 TileMiddle(const f32& x) {
    s32 tile = static_cast<s32>(static_cast<s32>(x) * 0.01f);
    s32 left = tile * 100;
    return (x != static_cast<f32>(left) && tile < 0 ? left - 100 : left) + 50;
}

static inline CVector2D Taken(CVector2D a, const CVector2D& b) {
    for (u32 axis = 0; axis < 2; ++axis)
        (&a.x)[axis] -= (&b.x)[axis];
    return a;
}

static inline CVector2D Scaled(CVector2D v, f32 s) {
    for (u32 axis = 0; axis < 2; ++axis)
        (&v.x)[axis] *= s;
    return v;
}

static inline CVector2D NormalizedAxes(CVector2D v) {
    const f32 length = sqrtf(SquaredLength(v));
    if (length != 0.0f) {
        for (u32 axis = 0; axis < 2; ++axis)
            (&v.x)[axis] /= length;
    }
    return v;
}

// The emitter's point at `i`, made with the ones before it when the list is shorter.
static inline UnkPlanktonPoint_l808234& PointAt(UnkPlanktonEmitter_l808234* emitter, u32 i) {
    const u32 n = i + 1;
    if (n > emitter->points.count) {
        for (u32 j = emitter->points.count; j < n; ++j)
            new (&emitter->points.items()[j]) UnkPlanktonPoint_l808234();
        emitter->points.count = n;
    }
    return emitter->points.items()[i];
}

// Gives an emitter its segment and the number of its points.
static inline void SetEmitter(UnkPlanktonEmitter_l808234* emitter, const UnkSegment2D& seg, u32 count) {
    fn_7100125b44(&emitter->segment, &seg);
    emitter->field_0x1c8 = true;
    emitter->field_0x20 = seg.start.x;
    emitter->field_0x24 = seg.end.x;
    emitter->field_0x1c4 = count;
}

// A point seen from the front.
struct UnkFlatPoint_l808598 : CVector2D {
    explicit UnkFlatPoint_l808598(const CVector3D* v) { fn_710007b430(this, v); }
};

// A corner as the type fn_710007b430 takes.
static inline const CVector3D* Corner(const base::global::CRntVector<Vector3>& corners, u32 i) {
    return reinterpret_cast<const CVector3D*>(&corners.data[i]);
}

void fn_7100808598(UnkPlanktonFX_l808234* self, UnkPlanktonPolygons_l808598* polygons, const CVector3D* position,
                   bool instant, f32 t) {
    if (!instant)
        self->stripActive = false;
    const UnkPolygon2D* polygon = reinterpret_cast<const UnkPolygon2D*>(
        ResolveHandleToPoolSlot(reinterpret_cast<UnkPool_0x48*>(polygons->pool), 0));
    if (!polygon)
        return;

    base::FixedVector<UnkFloorEdge_l808598, 10> floors;
    for (u32 i = 0; i < polygon_edges::EdgeCount(polygon); ++i) {
        UnkSegment2D seg = polygon_edges::EdgeAt(polygon, i);
        u32 flags = Flags(polygon->vertices[i]);
        UnkVec2Result normal = fn_7100125e78(&seg);
        if (flags != 0 || !(normal.y > 0.7f))
            continue;
        new (&floors.items()[floors.count]) UnkFloorEdge_l808598(seg);
        ++floors.count;
        // The emitter whose segment shares more than an end with the edge, else the first free one.
        s32 free = -1;
        s32 found = -1;
        s32 index = 0;
        for (u32 j = 0; j < 10; ++j, ++index) {
            u32 overlaps = fn_710012be70(&self->emitters.At(j).segment, &seg, nullptr, 0.0f, true);
            if (overlaps && (SamePoint_l808598(&self->emitters.At(j).segment.start, &seg.end) ||
                             SamePoint_l808598(&self->emitters.At(j).segment.end, &seg.start)))
                overlaps = 0;
            bool used = self->emitters.At(j).field_0x1c8;
            if (overlaps) {
                found = index;
                break;
            }
            if (!used && free == -1)
                free = index;
        }
        UnkPlanktonEmitter_l808234* emitter = nullptr;
        if (found != -1)
            emitter = &self->emitters.At(found);
        else if (free != -1)
            emitter = &self->emitters.At(free);
        f32 length = SquaredDistance(seg.end, seg.start);
        CVector2D step = Scaled(Normalized(Taken(seg.end, seg.start)), 100.0f);
        CVector2D half = Normalized(Taken(seg.end, seg.start));
        half.x *= 50.0f;
        half.y *= 50.0f;
        UnkVec2Result first(reinterpret_cast<const UnkVec2Result&>(seg.start));
        const f32 y = first.y;
        first.x = TileMiddle(first.x);
        CVector2D next = {step.x + first.x, step.y + y};
        CVector2D ahead = CVector2D{half.x + next.x, half.y + next.y};
        for (u32 axis = 0; axis < 2; ++axis)
            (&ahead.x)[axis] -= (&seg.start.x)[axis];
        if (SquaredLength(ahead) > length) {
            if (emitter) {
                SetEmitter(emitter, seg, 1);
                PointAt(emitter, 0).active = true;
                Place(PointAt(emitter, 0)) = first;
                for (u32 i = 1; i < 17; ++i) {
                    fn_7100219e58(g_unk_7101d47300, PointAt(emitter, i).handle, false);
                    PointAt(emitter, i).active = false;
                    PointAt(emitter, i).field_0x8 = 0;
                }
            }
        } else {
            if (emitter) {
                Place(PointAt(emitter, 0)) = first;
                PointAt(emitter, 0).active = true;
            }
            s32 count = 1;
            while (SquaredLength(Sub(CVector2D{half.x + next.x, half.y + next.y}, seg.start)) < length) {
                if (emitter) {
                    Place(PointAt(emitter, count)) = UnkVec2Result(next.x, next.y);
                    PointAt(emitter, count).active = true;
                }
                next.x += step.x;
                next.y += step.y;
                ++count;
            }
            if (emitter) {
                Place(PointAt(emitter, count)) = UnkVec2Result(next.x, next.y);
                PointAt(emitter, count).active = true;
                SetEmitter(emitter, seg, count + 1);
                PointAt(emitter, 0).active = true;
                Place(PointAt(emitter, 0)) = first;
                for (u32 i = count + 1; i < 17; ++i) {
                    fn_7100219e58(g_unk_7101d47300, PointAt(emitter, i).handle, false);
                    PointAt(emitter, i).active = false;
                    PointAt(emitter, i).field_0x8 = 0;
                }
            }
        }
    }

    for (u32 i = 0; i < 10; ++i) {
        if (!self->emitters.At(i).field_0x1c8)
            continue;
        bool unused = true;
        for (UnkFloorEdge_l808598 *edge = floors.items(), *end = edge + floors.count; edge != end; ++edge) {
            UnkSegment2D seg;
            seg.start.x = edge->start_x;
            seg.start.y = edge->start_y;
            seg.end.x = edge->end_x;
            seg.end.y = edge->end_y;
            seg.field_0x10 = -1.0f;
            bool hit = fn_710012be70(&self->emitters.At(i).segment, &seg, nullptr, 0.0f, true);
            unused &= !hit;
            if (hit)
                break;
        }
        if (!unused)
            continue;
        {
            UnkEmptySegment_l808234 empty;
            fn_7100125b44(&self->emitters.At(i).segment, &empty);
        }
        self->emitters.At(i).field_0x1c4 = 0;
        self->emitters.At(i).field_0x1c8 = false;
        self->emitters.At(i).field_0x20 = 0;
        self->emitters.At(i).field_0x24 = 0;
        self->emitters.At(i).field_0x1c4 = 0;
        for (u32 j = 0; j < 17; ++j) {
            fn_7100219e58(g_unk_7101d47300, self->emitters.At(i).points.At(j).handle, false);
            self->emitters.At(i).points.At(j).active = false;
            self->emitters.At(i).points.At(j).field_0x8 = 0;
        }
    }

    base::global::CRntVector<Vector3> triangles(0xf);
    base::global::CRntVector<Vector3> outline(0xf);
    UnkSegment2D first_edge = polygon_edges::EdgeAt(polygon, 0);
    Append(outline, Vector3(first_edge.start.x, first_edge.start.y, 0.0f));
    for (u32 i = 0; i < polygon_edges::EdgeCount(polygon); ++i) {
        UnkSegment2D edge = polygon_edges::EdgeAt(polygon, i);
        UnkVec2Result end(reinterpret_cast<const UnkVec2Result&>(edge.end));
        Vector3 corner(end.x, end.y, 0.0f);
        if (Find(outline, corner) == outline.end())
            Append(outline, corner);
    }

    UnkSegment2D base(UnkFlatPoint_l808598(Corner(outline, 0)),
                      UnkFlatPoint_l808598(Corner(outline, outline.count - 1)));
    for (u32 i = 0; i < outline.count - 1; ++i) {
        UnkSegment2D ray((UnkFlatPoint_l808598(position)), UnkFlatPoint_l808598(Corner(outline, i)));
        UnkContactPoint contact = {};
        if (fn_710012be70(&base, &ray, reinterpret_cast<UnkContact_710012be70*>(&contact), 1.0f, false)) {
            Vector3 point(contact.point.x, contact.point.y, contact.point.z);
            Append(triangles, point);
            Append(triangles, outline.data[i + 1]);
            Append(triangles, outline.data[i]);
            UnkSegment2D next_ray((UnkFlatPoint_l808598(position)), UnkFlatPoint_l808598(Corner(outline, i + 1)));
            UnkContactPoint next_contact = {};
            if (fn_710012be70(&base, &next_ray, reinterpret_cast<UnkContact_710012be70*>(&next_contact), 1.0f,
                              false)) {
                Append(triangles, Vector3(next_contact.point.x, next_contact.point.y, next_contact.point.z));
                Append(triangles, outline.data[i + 1]);
                Append(triangles, point);
            }
        }
    }
    fn_71000cbcf0(reinterpret_cast<UnkCopiedVector<UnkThreeWords>*>(&self->list_0x1298),
                  reinterpret_cast<const UnkCopiedVector<UnkThreeWords>*>(&triangles));

    if (!instant && self->model) {
        f32 alpha = IsNear(t, 1.0f) ? 1.0f : t;
        CVector4D colour = {1.0f, 1.0f - t, 1.0f, alpha};

        base::global::CRntVector<u16> indices(0xf);
        base::global::CRntVector<UnkVector4D> colours(0xf);
        u32 n = self->list_0x1298.count;
        indices.Reserve(n);
        colours.Reserve(n);
        for (u32 i = 0; i < n; ++i) {
            indices.GrowAt(i) = i;
            Assign(*fn_7100149230(&colours, i), colour);
        }

        fn_71001be430(Scene(self->model)->field_0x130, 0, false);
        fn_71001be430(Scene(self->model)->field_0x130, 1, false);
        self->toggle = self->toggle == 0;
        fn_7100148148(Scene(self->model), self->toggle, UnkSceneSpan{self->list_0x1298.data, self->list_0x1298.count},
                      UnkSceneSpan{colours.data, colours.count});
        fn_7100148178(Scene(self->model), self->toggle, UnkSceneSpan{indices.data, indices.count}, true);

        {
            UnkPlanktonInstance_b44a2* instance = Instance(self->model);
            CVector3D ownerPosition = Position(self->owner);
            CVector4D place = {ownerPosition.x, ownerPosition.y, ownerPosition.z, 1.0f};
            Assign(instance->position, place);
            if (instance->positionMaterial)
                *instance->positionMaterial->params = place;
        }
        {
            UnkPlanktonInstance_b44a2* instance = Instance(self->model);
            CVector4D intensity = {self->intensity, 0.0f, 0.0f, 1.0f};
            Assign(instance->param, intensity);
            if (instance->material)
                *instance->material->params = intensity;
        }

        fn_71001be430(Scene(self->model)->field_0x130, self->toggle, true);
        fn_7100149490(Scene(self->model), true);
        colours.Free();
        indices.Free();
    }

    if (self->field_0x1288) {
        self->field_0x1288 = false;
        for (u32 i = 0; i < 10; ++i)
            self->emitters.At(i).field_0x1ca = true;
    }
    outline.Free();
    triangles.Free();
}
