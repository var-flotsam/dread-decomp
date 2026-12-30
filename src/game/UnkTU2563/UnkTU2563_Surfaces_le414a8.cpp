// Unit 2563 (CMinimapData hint): collects what the map draws of the scenario's logic shapes and of its moving magnet
// surfaces: a layer per part of a shape, and per path of a moving surface its line (from the edge of the surface's
// box), its kind and its two ends.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include <new>

#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CChozoCommanderSentenceSphereAttack.h"
#include "game/CCollisionComponent.h"
#include "game/CHydrogigaPolypsAttack.h"
#include "game/CLogicShapeComponent.h"
#include "game/CMinimapData.h"
#include "game/SLogicPathNode.h"
#include "game/UnkBufferStringPool.h"
#include "game/UnkCentralUnitEntry.h"
#include "game/UnkCentralUnitList.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU108.h"
#include "game/UnkTU2563.h"
#include "game/UnkTU341.h"
#include "game/UnkTU57.h"
#include "game/UnkTU811.h"
#include "game/behaviortree/CGoToWallFronPathAction.h"
#include "types.h"
#include "../../../src/game_aca57c/UnkBufferString.h"

using base::global::CRntString;
using base::global::CRntVector;
using base::global::CStrId;
using base::math::CVector2D;
using base::math::CVector3D;
using base::reflection::ReflectedObject;

// The id of an actor's definition.
struct UnkNameHolder_b0161 {
    CStrId id;
};

struct UnkActor_le414a8 {
    u8 pad_0x0[0x30];
    CStrId id;  // 0x30
    u8 pad_0x38[0xc];
    f32 x;  // 0x44
    u8 pad_0x48[0xc];
    f32 y;  // 0x54
    u8 pad_0x58[0xc];
    f32 z;  // 0x64

    CVector3D Position() const { return {x, y, z}; }
};

struct UnkComponent_le414a8 : ReflectedObject {
    u8 pad_0x8[0x10];
    UnkActor_le414a8* owner;  // 0x18
};

// One part of a logic shape, and the start of a layer's record.
struct UnkShapePart_le414a8 {
    u64 field_0x0[5];
    u32 field_0x28;
    bool field_0x2c;
    bool field_0x2d;
    u64 field_0x30[2];
    u32 field_0x40;

    UnkShapePart_le414a8& operator=(const UnkShapePart_le414a8& other) {
        field_0x28 = other.field_0x28;
        field_0x2c = other.field_0x2c;
        field_0x2d = true;
        fn_710011dac0(reinterpret_cast<UnkPartsRecord*>(this), reinterpret_cast<const UnkPartsRecord*>(&other));
        field_0x40 = other.field_0x40;
        return *this;
    }
};
static_assert(sizeof(UnkShapePart_le414a8) == 0x48, "UnkShapePart_le414a8 layout");

struct UnkLayer_le414a8 {
    UnkShapePart_le414a8 part;
    u8 outline[0x60];  // 0x48
};

struct UnkCorners_le414a8 {
    CVector3D min;
    CVector3D max;
};

struct UnkShape_le414a8 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual s32 vf_0x18();
    virtual void vf_0x20();
    virtual UnkCorners_le414a8 vf_0x28(void* transform);
    u64 field_0x8;
    u8 pad_0x10[0x98];
    CRntVector<UnkShapePart_le414a8> parts;  // 0xa8
};
static_assert(__builtin_offsetof(UnkShape_le414a8, parts) == 0xa8, "parts");

struct UnkLogicShape_le414a8 : UnkComponent_le414a8 {
    u8 pad_0x20[0x10];
    UnkShape_le414a8* shape;  // 0x30
};

// A point of a path.
struct UnkPathNode_le414a8 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual const CVector3D& vf_0x18();  // The position.
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30(const CVector3D& offset);  // Moves the point.
    u8 pad_0x8[0x18];
};
static_assert(sizeof(UnkPathNode_le414a8) == 0x20, "UnkPathNode_le414a8 layout");

// A path: its points and whether it is closed.
struct UnkPath_le414a8 {
    void** vtable;
    CRntVector<UnkPathNode_le414a8> nodes;  // 0x8
    bool field_0x30;
    u8 pad_0x31[0x1f];

    UnkPath_le414a8& operator=(const UnkPath_le414a8& other) {
        fn_7100e4e898(reinterpret_cast<UnkPolyVector*>(&nodes), reinterpret_cast<const UnkPolyVector*>(&other.nodes));
        field_0x30 = other.field_0x30;
        return *this;
    }
};
static_assert(sizeof(UnkPath_le414a8) == 0x50, "UnkPath_le414a8 layout");

struct UnkPathList_le414a8 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual u32 vf_0x28();  // The number of paths.
    u64 field_0x8;
    UnkPath_le414a8* data;  // 0x10
};

struct UnkPathHolder_le414a8 {
    u8 pad_0x0[0x30];
    UnkPathList_le414a8 paths;  // 0x30
};

// A moving magnet surface as the map draws it (CMinimapData::SMovingMagnetSurfaceData).
struct UnkSurface_le414a8 {
    CStrId id;             // 0x0
    s32 kind;              // 0x8
    UnkPath_le414a8 path;  // 0x10
    bool reversed;         // 0x60
    CVector2D start;       // 0x64
    CVector2D end;         // 0x6c
    u8 pad_0x74[0xc4];
};
static_assert(sizeof(UnkSurface_le414a8) == 0x138, "UnkSurface_le414a8 layout");

struct UnkMinimapEntry_0x138;
void fn_7100e62e24(base::global::CRntVector<UnkMinimapEntry_0x138>* self, u32 n);  // Resize.

struct UnkSurfaces_le414a8 : CRntVector<UnkSurface_le414a8> {
    UnkSurface_le414a8& AddOne() {
        fn_7100e62e24(reinterpret_cast<CRntVector<UnkMinimapEntry_0x138>*>(this), count + 1);
        u32 n = count;
        UnkSurface_le414a8* end = &data[n];
        return n ? end[-1] : *end;
    }
};

void* fn_7100e45040(void* self, void* key);

// The layers by id.
struct UnkLayers_le414a8 {
    u8 field_0x0[0x28];

    // Appends an empty layer under `key`.
    UnkLayer_le414a8* Add(const CStrId& key) {
        return static_cast<UnkLayer_le414a8*>(fn_7100e45040(this, const_cast<CStrId*>(&key)));
    }
};

struct UnkMinimapData_le414a8 {
    u8 pad_0x0[0x6258];
    UnkLayers_le414a8 layers;      // 0x6258
    UnkSurfaces_le414a8 surfaces;  // 0x6280
};

struct UnkCollider_le414a8 {
    u8 pad_0x0[0x158];
    UnkShape_le414a8* shape;  // 0x158
};

struct UnkCollisionPart_le414a8 {
    u8 pad_0x0[0x28];
    UnkCollider_le414a8* object;  // 0x28
};

struct UnkSlidingBlockDef_le414a8 {
    u8 pad_0x0[0x5c];
    bool hidden;  // 0x5c
};

struct UnkSlidingBlock_le414a8 {
    u8 pad_0x0[0x40];
    UnkSlidingBlockDef_le414a8* definition;  // 0x40
};

struct UnkActorNode_le414a8 {
    void* previous;
    UnkActor_le414a8* actor;     // 0x8
    UnkActorNode_le414a8* next;  // 0x10
};

struct UnkActorGroup_le414a8 {
    u8 pad_0x0[0x50];
    UnkActorNode_le414a8* first;  // 0x50
    u8 pad_0x58[0x8];
};

struct UnkScenario_le414a8 {
    u8 pad_0x0[0x28];
    UnkActorGroup_le414a8* groups;  // 0x28
    void* field_0x30;
    u32 group_count;  // 0x38
};

struct UnkMinimapMarker;
void fn_7100e3da0c(UnkMinimapMarker* self);
struct UnkPathPoint_l4e1d14;
struct UnkVec3Result;
struct UnkPathElementArray;
void fn_7101059a04(UnkPathElementArray* self, void* offset);  // Moves every point.
struct UnkPolygon2D;
void fn_7100ebcd70(const UnkPolygon2D* polygon, UnkDashMesh* mesh, f32 width, f32 z);
ReflectedObject* fn_710081c4a8(void* owner);
void* fn_7100e45194(void* actor);  // An actor's component of one class, or null.

struct UnkLayerName_le414a8 : UnkBufferString<0x80, g_unk_7101a1b750> {
    explicit UnkLayerName_le414a8(const CRntString& text) { CRntString_Assign(Str(), &text); }
};

// The id's string, counting the read.
inline const CRntString& ReadString(const CStrId& id) {
    ++id.data->reads;
    return id.data->string;
}

// Whether the id's text contains `str` (an empty id contains nothing).
inline bool Contains(const CStrId& id, const char* str) {
    ++id.data->reads;
    if (id.data == &g_string_pool->empty)
        return false;
    return CRntString_Contains(&id.data->String(), str);
}

inline void Normalize(CVector3D& v) {
    f32 scale = 1.0f / (Length(v) + 0.0001f);
    v.x *= scale;
    v.y *= scale;
    v.z *= scale;
}

inline CVector3D Raised(const CVector2D& v) { return {v.x, v.y, 0.0f}; }

// Sets `out` to `v` on the map's plane, turned by a right angle.
inline void Perpendicular(CVector2D& out, const CVector3D& v) {
    CVector2D flat;
    fn_710007b430(&flat, &v);
    out.x = -flat.y;
    out.y = flat.x;
}

inline void Negate(CVector2D& v) {
    v.x = -v.x;
    v.y = -v.y;
}

struct UnkRect_le414a8 {
    CVector2D min;
    CVector2D max;

    explicit UnkRect_le414a8(const UnkCorners_le414a8& corners) {
        fn_710007b430(&min, &corners.min);
        fn_710007b430(&max, &corners.max);
    }
    CVector2D Center() const { return (min + max) * 0.5f; }
};

void fn_7100e414a8(UnkMinimapData_le414a8* self) {
    UnkCentralUnitList* shapes = fn_7100914230();
    for (UnkCentralUnitEntry **it = shapes->data, **end = it + shapes->count; it != end; ++it) {
        UnkCentralUnitEntry* entry = *it;
        if (!entry)
            continue;
        ReflectedObject* object = entry->object;
        if (!object || !fn_710009d50c(object->refl_GetDynamicClass(), fn_7100912a38()))
            continue;
        UnkLogicShape_le414a8* component = static_cast<UnkLogicShape_le414a8*>(object);
        if (!fn_71005b6320(component->owner))
            continue;
        UnkShape_le414a8* shape = component->shape;
        if (!shape || shape->vf_0x18() != 0x10)
            continue;
        for (u32 i = 0, count = shape->parts.count; i < count; ++i) {
            const UnkShapePart_le414a8& part = shape->parts.data[i];
            UnkLayerName_le414a8 name(ReadString(component->owner->id));
            CRntString_AppendCString(&name, ":");
            fn_710007f688(reinterpret_cast<UnkMissionLogName_ovb0079*>(&name), i);
            UnkLayer_le414a8* layer = self->layers.Add(CStrId(*name.Str(), true));
            layer->part = part;
            fn_7100ebcd70(reinterpret_cast<const UnkPolygon2D*>(&layer->part),
                          reinterpret_cast<UnkDashMesh*>(layer->outline), 50.0f, 500.0f);
        }
    }

    auto* scenario = reinterpret_cast<UnkScenario_le414a8*>(g_unk_7101d47310->field_0x608);
    for (UnkActorGroup_le414a8 *group = scenario->groups, *end = group + scenario->group_count; group != end; ++group) {
        for (UnkActorNode_le414a8* node = group->first; node; node = node->next) {
            UnkActor_le414a8* actor = node->actor;
            auto* component = static_cast<UnkComponent_le414a8*>(fn_710081c4a8(actor));
            if (!component)
                continue;
            auto* collision = static_cast<UnkCollisionContainer_l864374*>(fn_710043acb4(actor));
            CRntVector<UnkCollisionRecord_l864374*> parts(0xf);
            fn_7100864374(collision, 0x20000, &parts, false);
            void* platform = fn_7100e45194(actor);
            auto* block = reinterpret_cast<UnkSlidingBlock_le414a8*>(fn_710054a2cc(actor));
            s32 kind;
            if (platform)
                kind = 1;
            else if (block && block->definition->hidden)
                kind = 2;
            else
                kind = 0;
            auto* holder = reinterpret_cast<UnkPathHolder_le414a8*>(fn_7100382150(reinterpret_cast<UnkActor*>(actor)));
            if (holder) {
                UnkPathList_le414a8* paths = &holder->paths;
                for (u32 i = 0, count = paths->vf_0x28(); i < count; ++i) {
                    UnkSurface_le414a8& surface = self->surfaces.AddOne();
                    surface.id = component->owner->id;
                    surface.kind = kind;
                    surface.path = holder->paths.data[i];

                    UnkPathNode_le414a8& first = surface.path.nodes[0];
                    CVector3D direction = surface.path.nodes[1].vf_0x18() - first.vf_0x18();
                    Normalize(direction);
                    u32 node_count = surface.path.nodes.count;
                    UnkPathNode_le414a8& last = surface.path.nodes[node_count - 1];
                    CVector3D lastDirection = last.vf_0x18() - surface.path.nodes[node_count - 2].vf_0x18();
                    Normalize(lastDirection);

                    UnkShape_le414a8* shape = reinterpret_cast<UnkCollisionPart_le414a8*>(parts[i])->object->shape;
                    UnkRect_le414a8 box(shape->vf_0x28(&shape->field_0x8));
                    const CVector2D min = box.min;
                    const CVector2D max = box.max;
                    const CVector2D size = max - min;
                    if (size.x > size.y) {
                        surface.start = {max.x + actor->x, min.y + actor->y};
                        surface.end = {min.x + actor->x, min.y + actor->y};
                    } else {
                        f32 x = first.vf_0x18().x > max.x ? max.x : min.x;
                        surface.start = {x + actor->x, min.y + actor->y};
                        surface.end = {x + actor->x, max.y + actor->y};
                    }

                    if (kind == 2) {
                        CVector3D position = actor->Position() + Raised(box.Center());
                        fn_71010590c0(reinterpret_cast<UnkPathPoint_l4e1d14*>(&first),
                                      reinterpret_cast<const UnkVec3Result*>(&position));
                    } else {
                        first.vf_0x30(direction * -50.0f);
                        last.vf_0x30(lastDirection * 50.0f);
                        surface.reversed =
                            Contains(fn_7100232fcc(actor)->id, "left") ||
                            (Contains(fn_7100232fcc(actor)->id, "bottom") && direction.x < 0.0f);
                        CVector2D normal;
                        Perpendicular(normal, direction);
                        if (surface.reversed)
                            Negate(normal);
                        CVector3D offset = {normal.x * -25.0f, normal.y * -25.0f, 0.0f};
                        fn_7101059a04(reinterpret_cast<UnkPathElementArray*>(&surface.path), &offset);
                    }
                    fn_7100e3da0c(reinterpret_cast<UnkMinimapMarker*>(&surface));
                }
            }
            parts.Free();
        }
    }
}
