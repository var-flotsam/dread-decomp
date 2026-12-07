// Unit 2566 (minimap manager): draws the nav-mesh occluders an entity's properties list: for each occluder
// group, reads its collider offset, wakes the group's actor when the map is the current scenario's, and
// adds each occluder whose box (moved by the offset) overlaps the view. Names and layouts are placeholders.
#include "base/global/CStrId.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CNavMeshItemComponent.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkMapNamedDef_ovb0203.h"
#include "game/UnkMinimapStatics.h"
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

// The occluders of one group: the ids of their shapes.
struct UnkOccluderGroup_ea40b4 {
    u64* ids;
    u32 count;
    u8 pad_0xc[0x1c];
};

// The occluder groups, by the name of their actor.
struct UnkOccluderMap_ea40b4 {
    UnkOccluderGroup_ea40b4* values;
    CStrId* keys;
    u32 count;
};

struct UnkOccluderShape_ea40b4 {
    u8 pad_0x0[0x50];
    f32 min_x, min_y, max_x, max_y;
};

struct UnkMarkerColor_ea40b4 {
    u64 field_0x0;
    u64 field_0x8;
};

struct UnkMarkerOffset_ea40b4 {
    f32 x, y;
    u32 z;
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

struct UnkVector2_ea40b4 {
    f32 x, y;
};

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

    UnkOccluderMap_ea40b4* map = static_cast<UnkOccluderMap_ea40b4*>(data);
    u64 map_scenario = reinterpret_cast<u64>(self->scenario.data);
    u64 current = reinterpret_cast<u64>(fn_7100de9bf8(g_unk_7101d47310)->data);
    UnkOccluderGroup_ea40b4* group = map->values;
    for (CStrId* name = map->keys; name != map->keys + map->count; ++name, ++group) {
        UnkVector2_ea40b4 offset = {};
        {
            UnkSubId_7100fc4b34 key = SubId(g_unk_717273e258, *name);
            fn_71008ac458(reinterpret_cast<char*>(properties), reinterpret_cast<const base::UnkStrIdMember*>(&key),
                          &offset);
        }
        if (map_scenario == current && !fn_710002fb70(self->timer)) {
            u64 actor_id = name->data->string.key;
            u32 kind = g_unk_71727bebb8;
            if (void* actor = fn_7100deba8c(g_unk_7101d47310, &actor_id, &kind))
                if (void* life = fn_71007fe6b8(actor))
                    fn_710088c47c(static_cast<UnkMushroomTimer_ov110*>(life));
        }
        u64* id = group->ids;
        for (u32 n = group->count; n != 0; --n, ++id) {
            UnkOccluderShape_ea40b4* shape = reinterpret_cast<UnkOccluderShape_ea40b4*>(
                fn_7100e45a14(self->shapes, reinterpret_cast<const u64*>(name), *id));
            if (!shape)
                continue;
            if (shape->max_x + offset.x < self->bounds[0] || !(offset.x + shape->min_x <= self->bounds[2]) ||
                shape->max_y + offset.y < self->bounds[1] || !(shape->min_y + offset.y <= self->bounds[3]))
                continue;
            UnkMarkerOffset_ea40b4 arg;
            arg.x = offset.x;
            arg.y = offset.y;
            arg.z = 0;
            UnkMarkerColor_ea40b4 color = {};
            fn_7100eb8a20(&g_unk_71729cdaa0.lists[0], &g_unk_71729cdaa0.lists[3], &g_unk_71729cdaa0.lists[1],
                          shape, reinterpret_cast<const UnkMinimapMarkerColor&>(color),
                          reinterpret_cast<const UnkMinimapMarkerArg&>(arg));
        }
    }
}
