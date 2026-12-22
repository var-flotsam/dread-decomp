// Unit 2566 (minimap manager): draws the nav-mesh occluders an entity's properties list, waking each
// group's actor in the current scenario and adding the occluders that overlap the view. Names and layouts
// are placeholders.
#include "base/UnkCollectionIter.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CNavMeshItemComponent.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkMapNamedDef_ovb0203.h"
#include "game/UnkMinimapStatics.h"
#include "game/UnkNavElemMap_ovb0100.h"
#include "game/UnkSubId_7100fc4b34.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2566.h"
#include "game/UnkTU39.h"
#include "game/UnkTUProperty.h"
#include "types.h"

using base::global::CStrId;
using base::reflection::CType;

struct UnkMapOwner_e45a14;
struct UnkInnerEntry_e45a14;
struct UnkMushroomTimer_ov110;
struct UnkMinimapMarkerColor;
struct UnkMinimapMarkerArg;

extern UnkPropertyEx<> g_unk_717273e210;  // "NAVMESH_OCCLUDERS"

bool fn_71008ac458(char* self, const base::UnkStrIdMember* key, void* out);
UnkInnerEntry_e45a14* fn_7100e45a14(UnkMapOwner_e45a14* self, const u64* outer_key, u64 inner_key);
void* fn_71007fe6b8(void* object);
void fn_710088c47c(UnkMushroomTimer_ov110* self);
void fn_7100eb8a20(UnkMinimapDrawList* lists0, UnkMinimapDrawList* lists3, UnkMinimapDrawList* lists1,
                   const void* shape, const UnkMinimapMarkerColor& color, const UnkMinimapMarkerArg& arg);

// A property value: inline when small, else on the heap.
struct UnkAnyValue_ea40b4 {
    void* data;
    const CType* type;
    u32 field_0x10;
    u32 on_heap;
};

struct UnkTypeSize_ea40b4 {
    u8 pad_0x0[0x18];
    u64 size;
};

// The keyed property values of an entity.
struct UnkProperties_ea40b4 {
    u8 pad_0x0[0x20];
    UnkAnyValue_ea40b4* values;  // 0x20
    base::global::StringPoolEntry** keys;  // 0x28
    u32 count;  // 0x30

    UnkAnyValue_ea40b4* Find(const CStrId& key) {
        for (u64 i = 0; i < count; ++i)
            if (keys[i] == key.data)
                return &values[i];
        return values + count;
    }
};

struct UnkOccluderShape_ea40b4 {
    u8 pad_0x0[0x50];
    f32 min_x, min_y, max_x, max_y;
};

struct UnkMarkerColor_ea40b4 {
    f32 r, g, b, a;
    UnkMarkerColor_ea40b4() = default;
    UnkMarkerColor_ea40b4(const UnkMarkerColor_ea40b4& o) : r(o.r), g(o.g), b(o.b), a(o.a) {}
};

struct UnkMinimapView_ea40b4 {
    u8 pad_0x0[0x68];
    UnkMapOwner_e45a14* shapes;  // 0x68
    u8 pad_0x70[0xa0];
    CStrId scenario;  // 0x110
    u8 pad_0x118[0xd63c18];
    f32 bounds[4];  // 0xd63d30
    u8 pad_0xd63d40[0x100];
    u8 timer[1];  // 0xd63e40
};

// The ids of one group, as the iterator's copy of them frees them.
struct UnkOccluderIds_ea40b4 : UnkNavElemVector_ovb0100 {
    ~UnkOccluderIds_ea40b4() { Free(); }
};

using UnkOccluderIter_ea40b4 = base::UnkIterValue<UnkOccluderIds_ea40b4, CStrId>;

static inline const CGameBBPropID& BuiltPropertyId(UnkPropertyEx<>& property) {
    CGameBBPropID& id = reinterpret_cast<CGameBBPropID&>(property.field_0x10);
    if (id.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&id, reinterpret_cast<GameBBPropDef*>(&property), CStrId::Empty());
    return id;
}

static inline UnkSubId_7100fc4b34 SubId(UnkMapNamedDef_ovb0203& def, const CStrId& name) {
    if (!def.name.str || !def.name.str[0])
        fn_7100ae9d7c(&def.name, &def, CStrId::Empty());
    return fn_71003327a4(&def.name, &name);
}

static inline void* FindActor(UnkGameManager* manager, const CStrId& name) {
    const u64 id = name.data->string.key;
    alignas(8) const u32 kind = g_unk_71727bebb8;
    return fn_7100deba8c(manager, &id, &kind);
}

// Whether a moved shape reaches past the view's left, right and lower edges; the caller tests the upper one.
inline bool ReachesSidesAndBottom_lea40b4(const UnkMinimapView_ea40b4* view, const UnkOccluderShape_ea40b4* shape,
                                          const base::math::CVector2D& offset) {
    return shape->max_x + offset.x >= view->bounds[0] && shape->min_x + offset.x <= view->bounds[2] &&
           shape->max_y + offset.y >= view->bounds[1];
}

// Adds a shape to the minimap's draw lists, in a colour and moved by an offset.
static inline void AddMarker(const void* shape, UnkMarkerColor_ea40b4 color, base::math::Vector3 offset) {
    fn_7100eb8a20(&g_unk_71729cdaa0.lists[0], &g_unk_71729cdaa0.lists[3], &g_unk_71729cdaa0.lists[1], shape,
                  reinterpret_cast<const UnkMinimapMarkerColor&>(color),
                  reinterpret_cast<const UnkMinimapMarkerArg&>(offset));
}

void fn_7100ea40b4(UnkMinimapView_ea40b4* self, void* unused, UnkProperties_ea40b4* properties) {
    if (!properties)
        return;
    const CGameBBPropID& prop_id = BuiltPropertyId(g_unk_717273e210);
    UnkAnyValue_ea40b4* value = properties->Find(prop_id.id);
    if (value == properties->values + properties->count)
        return;
    const CType* type = value->type;
    if (!type)
        return;
    void* data = value;
    if (value->on_heap == 1 || reinterpret_cast<const UnkTypeSize_ea40b4*>(type)->size > 8)
        data = value->data;
    bool is_map = fn_710009d50c(type, reinterpret_cast<const CType*>(&g_unk_717273e7f0));
    if (!data || !is_map)
        return;

    UnkNavElemMap_ovb0100* map = static_cast<UnkNavElemMap_ovb0100*>(data);
    const CStrId* current_id = fn_7100de9bf8(g_unk_7101d47310);
    const auto* scenario = self->scenario.data;
    const auto* current = current_id->data;
    const CStrId* keys = map->keys;
    UnkOccluderIds_ea40b4* values = static_cast<UnkOccluderIds_ea40b4*>(map->values);
    UnkOccluderIter_ea40b4 it;
    it.SetRef(keys, values);
    for (; it.ref.index != map->keys + map->count; ++it.ref.index, ++it.ref.element) {
        base::math::CVector2D offset = {};
        {
            UnkSubId_7100fc4b34 key = SubId(reinterpret_cast<UnkMapNamedDef_ovb0203&>(g_unk_717273e258), it.Index());
            fn_71008ac458(reinterpret_cast<char*>(properties), reinterpret_cast<const base::UnkStrIdMember*>(&key),
                          &offset);
        }
        if (scenario == current && !fn_710002fb70(self->timer)) {
            if (void* actor = FindActor(g_unk_7101d47310, it.Index()))
                if (void* life = fn_71007fe6b8(actor))
                    fn_710088c47c(static_cast<UnkMushroomTimer_ov110*>(life));
        }
        for (u64 id : it.Element()) {
            UnkOccluderShape_ea40b4* shape = reinterpret_cast<UnkOccluderShape_ea40b4*>(
                fn_7100e45a14(self->shapes, reinterpret_cast<const u64*>(&it.Index()), id));
            if (shape && ReachesSidesAndBottom_lea40b4(self, shape, offset) &&
                shape->min_y + offset.y <= self->bounds[3]) {
                AddMarker(shape, UnkMarkerColor_ea40b4(), base::math::Vector3(offset.x, offset.y, 0.0f));
            }
        }
    }
}
