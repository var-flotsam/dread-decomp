// lua_bind's unit (tools/tu_map.py): the script binding AddPatrol, which files a new patrol under an id with an
// entity's world graph (fn_710055b104) and, when the shape component it names holds one polygon, links every graph
// node inside it to its neighbours inside it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "../../../lib/lua/lua.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/reflection/CClass.h"
#include "game/UnkGameManager.h"
#include "game/UnkLuaStrData.h"
#include "game/UnkTU108.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2677.h"
#include "game/UnkTU811.h"
#include "types.h"

using base::global::CRntVector;
using base::global::CStrId;
using base::global::StringPool;
using base::global::StringPoolEntry;
using base::math::CVector2D;

struct UnkRegObj_lfbbd78;
struct UnkRegistryArray_lfbbbdc;
struct UnkWorldGraphNodes;
struct UnkWorldGraphNode;
struct UnkPatrol_lfb9cb0;
struct UnkGraph_lfb9cb0;

// A string id as the lists hold it: copied with a reference, moved by taking the string and leaving the empty one,
// released as CStrId is.
struct UnkNodeId_lfb9cb0 {
    StringPoolEntry* data;

    UnkNodeId_lfb9cb0(const UnkNodeId_lfb9cb0& other) : data(other.data) {
        if (&g_string_pool->empty != data)
            ++data->ref_count;
    }
    UnkNodeId_lfb9cb0(UnkNodeId_lfb9cb0&& other) : data(other.data) { other.data = &g_string_pool->empty; }
    ~UnkNodeId_lfb9cb0() {
        if (StringPool* pool = g_string_pool) {
            if (data && data != &pool->empty) {
                --data->ref_count;
                if (data->ref_count == 0) {
                    StringPool_Release(pool, data);
                    pool = g_string_pool;
                }
            }
            data = &pool->empty;
        }
    }
};

void fn_71006f8e40(UnkPatrol_lfb9cb0* self, UnkGraph_lfb9cb0* graph, const CStrId* name);  // the constructor
// Links the node at `index`, called `name`, to the nodes listed by name and by index.
void fn_71006f9510(UnkPatrol_lfb9cb0* self, const UnkNodeId_lfb9cb0* name,
                   const CRntVector<UnkNodeId_lfb9cb0>* names, u32 index, const CRntVector<s32>* indices);
void fn_7100fbbbdc(UnkRegistryArray_lfbbbdc* self, u32 capacity);
void fn_7100fbbd78(UnkRegObj_lfbbd78* self, const UnkRegObj_lfbbd78* other);
base::reflection::ReflectedObject* fn_71009143d8(void* key);
s32 CWorldGraph_GetNodeIndex(const UnkWorldGraphNodes* self, const UnkWorldGraphNode* node);

// A shape; type 0x10 is a list of polygons.
struct UnkShape_lfb9cb0 {
    void** vtable;
    u8 pad_0x8[0xa0];
    UnkEntry* polygons;  // 0xa8
    u32 polygon_count;   // 0xb0

    // vtable slot 0x18: the type.
    s32 vf_0x18() { return reinterpret_cast<s32 (*)(UnkShape_lfb9cb0*)>(vtable[0x18 / 8])(this); }
};

// The shape if it is a list of polygons, else null.
static inline UnkShape_lfb9cb0* AsPolygons_lfb9cb0(UnkShape_lfb9cb0* shape) {
    return shape->vf_0x18() == 0x10 ? shape : nullptr;
}

// The logic shape component.
struct UnkShapeComponent_lfb9cb0 {
    u8 pad_0x0[0x30];
    UnkShape_lfb9cb0* shape;
};

struct UnkGraphNode_lfb9cb0 {
    CVector2D pos;
    UnkNodeId_lfb9cb0 name;  // 0x8
    u8 pad_0x10[0x10];
    UnkGraphNode_lfb9cb0** links;  // 0x20
    u32 link_count;                // 0x28
    u8 pad_0x2c[0x54];

    UnkGraphNode_lfb9cb0** begin() const { return links; }
    UnkGraphNode_lfb9cb0** end() const { return links + link_count; }
};
static_assert(sizeof(UnkGraphNode_lfb9cb0) == 0x80, "UnkGraphNode_lfb9cb0 layout");

struct UnkPatrol_lfb9cb0 {
    u8 pad_0x0[0x90];
    UnkShape_lfb9cb0* zone;  // 0x90
    u8 pad_0x98[0x28];
    f32 longest_link;          // 0xc0
    f32 inverse_longest_link;  // 0xc4
    u8 pad_0xc8[0x8];
};
static_assert(sizeof(UnkPatrol_lfb9cb0) == 0xd0, "UnkPatrol_lfb9cb0 layout");

// The patrols by id: two parallel arrays.
struct UnkPatrolMap_lfb9cb0 {
    UnkPatrol_lfb9cb0* values;
    CStrId* keys;
    u32 count;
    u32 capacity;
    u32 step;

    void Add(const CStrId& key, const UnkPatrol_lfb9cb0& value) {
        if (count == capacity)
            fn_7100fbbbdc(reinterpret_cast<UnkRegistryArray_lfbbbdc*>(this), count + step);
        new (&keys[count]) CStrId(key);
        fn_7100fbbd78(reinterpret_cast<UnkRegObj_lfbbd78*>(&values[count]),
                      reinterpret_cast<const UnkRegObj_lfbbd78*>(&value));
        ++count;
    }

    // The position of `key`, or the count when it is not filed.
    u64 IndexOf(const CStrId& key) const {
        u64 end = count;
        u64 i = 0;
        for (; i != end; ++i) {
            if (keys[i] == key)
                break;
        }
        return i;
    }

    UnkPatrol_lfb9cb0& operator[](const CStrId& key) { return values[IndexOf(key)]; }
};

struct UnkGraph_lfb9cb0 {
    u8 pad_0x0[0x30];
    UnkGraphNode_lfb9cb0* nodes;  // 0x30
    u32 node_count;               // 0x38
    u8 pad_0x3c[0x16a8 - 0x3c];
    UnkPatrolMap_lfb9cb0 patrols;  // 0x16a8
};
static_assert(__builtin_offsetof(UnkGraph_lfb9cb0, patrols) == 0x16a8, "UnkGraph_lfb9cb0 layout");

static inline void* FindObject_lfb9cb0(UnkGameManager* manager, const CStrId& id, u32 flags_value) {
    u64 hash;
    alignas(8) u32 flags;
    u32 k = flags_value;
    u64 h = reinterpret_cast<UnkLuaStrData*>(id.data)->hash;
    hash = h;
    flags = k;
    return fn_7100deba8c(manager, &hash, &flags);
}

static inline bool Contains_lfb9cb0(UnkEntry* polygon, UnkGraphNode_lfb9cb0* node) {
    return fn_7100116de0(polygon, &node->pos, false, true, 1.0f);
}

int fn_7100fb9cb0(lua_State* L) {
    const char* name;
    const char* patrol_name;
    const char* shape_name;
    if (!fn_71010c0270(L, "sss", &name, &patrol_name, &shape_name) || !*name || !*patrol_name || !*shape_name)
        return 0;
    CStrId patrol_id(patrol_name, true);
    void* object;
    {
        UnkGameManager* manager = g_unk_7101d47310;
        CStrId id(name, true);
        object = FindObject_lfb9cb0(manager, id, g_unk_71727bebb8);
    }
    if (!object)
        return 0;
    UnkGraph_lfb9cb0* graph = reinterpret_cast<UnkGraph_lfb9cb0*>(fn_710055b104(object));
    if (!graph)
        return 0;
    UnkPatrol_lfb9cb0* created = static_cast<UnkPatrol_lfb9cb0*>(AllocateObject(sizeof(UnkPatrol_lfb9cb0), 5));
    fn_71006f8e40(created, graph, &patrol_id);
    graph->patrols.Add(patrol_id, *created);
    UnkPatrol_lfb9cb0& patrol = graph->patrols[patrol_id];

    CStrId shape_id(shape_name, true);
    auto* component = reinterpret_cast<UnkShapeComponent_lfb9cb0*>(fn_71009143d8(&shape_id));
    UnkShape_lfb9cb0* zone = AsPolygons_lfb9cb0(component ? component->shape : nullptr);
    if (!zone || zone->polygon_count != 1)
        return 0;

    // The patrol gets its zone, and the graph's nodes inside it are linked.
    patrol.zone = zone;
    if (AsPolygons_lfb9cb0(zone)) {
        f32 longest = 1.17549435e-38f;
        for (u64 i = 0; i < graph->node_count; ++i) {
            UnkGraphNode_lfb9cb0* node = &graph->nodes[i];
            UnkEntry* polygon = zone->polygons;
            if (!Contains_lfb9cb0(polygon, node))
                continue;
            CRntVector<UnkNodeId_lfb9cb0> names(0xf);
            CRntVector<s32> indices(0xf);
            for (UnkGraphNode_lfb9cb0* link : *node) {
                if (Contains_lfb9cb0(polygon, link)) {
                    indices.PushBackCopy(
                        CWorldGraph_GetNodeIndex(reinterpret_cast<const UnkWorldGraphNodes*>(graph),
                                                 reinterpret_cast<const UnkWorldGraphNode*>(link)));
                    names.PushBackCopy(link->name);
                    f32 length = base::math::Length(link->pos - node->pos);
                    longest = length > longest ? length : longest;
                }
            }
            fn_71006f9510(&patrol, &node->name, &names, i, &indices);
            indices.Free();
            names.Free();
        }
        patrol.longest_link = longest;
        patrol.inverse_longest_link = 1.0f / longest;
    }
    return 0;
}
