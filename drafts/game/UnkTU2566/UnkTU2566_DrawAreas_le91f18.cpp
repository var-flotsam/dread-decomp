// Unit 2566 (minimap manager): draws the areas of the scenario's map: the E.M.M.I. zones, the hot and cold
// rooms, the lava and water pools and the hint spots not used yet, each in the tunable's colour, and hands the
// lists to the pass's object.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCloneHelpers.h"
#include "base/UnkCollectionIter.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/CVector4D.h"
#include "base/math/CVectorOps.h"
#include "base/math/UnkZeroVector3.h"
#include "base/math/Vector3.h"
#include "base/reflection/CCollectionType.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflValue.h"
#include "game/CBlackboard.h"
#include "game/CBreakableHintComponent.h"
#include "game/CCharClassLavaPoolComponent.h"
#include "game/CCharClassLiquidPoolComponent.h"
#include "game/CCharClassSteamJetComponent.h"
#include "game/CCharClassWaterPoolComponent.h"
#include "game/CLogicShapeComponent.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkMinimapStatics.h"
#include "game/UnkMinimapVec3.h"
#include "game/UnkRoomNames.h"
#include "game/UnkSceneObject.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2564.h"
#include "game/UnkTU2566.h"
#include "game/UnkTU55.h"
#include "game/UnkTUProperty.h"
#include "game/minimap/CAnimatedValue/SAnimConfig.h"
#include "types.h"

using base::global::CRntVector;
using base::global::CStrId;
using base::math::CVector2D;
using base::math::Vector3;
using base::reflection::CType;

extern UnkPropertyEx<> g_unk_71727461c8;  // "HEAT_ROOMS"
extern UnkPropertyEx<> g_unk_7172745bc0;  // "FREEZE_ROOMS"

// The colour is a vector (its assignment is the vector's, fn_710007b518).
struct UnkMinimapColor : base::math::CVector4D {
    UnkMinimapColor() {
        x = 0.0f;
        y = 0.0f;
        z = 0.0f;
        w = 0.0f;
    }
    UnkMinimapColor(const UnkMinimapVec3& rgb, f32 a_) {
        x = rgb.x;
        y = rgb.y;
        z = rgb.z;
        w = a_;
    }
    UnkMinimapColor(const UnkMinimapColor& o) {
        ((a_u32*)this)[0] = ((const a_u32*)&o)[0];
        ((a_u32*)this)[1] = ((const a_u32*)&o)[1];
        ((a_u32*)this)[2] = ((const a_u32*)&o)[2];
        ((a_u32*)this)[3] = ((const a_u32*)&o)[3];
    }
};

void fn_7100eb8cf0(UnkMinimapDrawList* lists0, UnkMinimapDrawList* lists3, UnkMinimapDrawList* lists1,
                   const void* shape, UnkMinimapColor color, bool flag, f32 size);

struct UnkMinimapSpan : UnkSceneSpan {
    UnkMinimapSpan(const UnkMinimapDrawList& list) : UnkSceneSpan{list.data, list.count} {}
};

// A shape of the map (0x60 bytes): a triangle list and its box.
struct UnkMapGeo_le91f18 {
    CRntVector<Vector3> vertices;  // 0x0
    CRntVector<u16> indices;       // 0x28
    CVector2D min;
    CVector2D max;
};
static_assert(sizeof(UnkMapGeo_le91f18) == 0x60, "UnkMapGeo_le91f18 layout");

// The shapes of a kind by name.
struct UnkMapGeos_le91f18 {
    UnkMapGeo_le91f18* values;
    CStrId* keys;
    u32 count;
    u8 pad_0x14[0x14];

    UnkMapGeo_le91f18* begin() { return values; }
    UnkMapGeo_le91f18* end() { return values + count; }
    UnkMapGeo_le91f18* End() { return &values[count]; }
    UnkMapGeo_le91f18* Find(const CStrId& key) {
        for (u64 i = 0; i < count; ++i)
            if (keys[i].data == key.data)
                return &values[i];
        return End();
    }
};
static_assert(sizeof(UnkMapGeos_le91f18) == 0x28, "UnkMapGeos_le91f18 layout");

// The map's data (CMinimapData).
struct UnkMapData_le91f18 {
    u8 pad_0x0[0x6028];
    UnkMapGeos_le91f18 emmy_rooms;       // 0x6028
    UnkMapGeos_le91f18 vignettes;        // 0x6050
    UnkMapGeos_le91f18 heat_rooms;       // 0x6078
    UnkMapGeos_le91f18 freeze_rooms;     // 0x60a0
    UnkMapGeos_le91f18 no_freeze_rooms;  // 0x60c8
    UnkMapGeos_le91f18 water_pools;      // 0x60f0
    UnkMapGeos_le91f18 hints;            // 0x6118
};
static_assert(__builtin_offsetof(UnkMapData_le91f18, hints) == 0x6118, "layout");

// The box a pool covers, and the boxes by the pool's name.
struct UnkPoolBounds_le91f18 {
    CVector2D min;
    CVector2D max;

    CVector2D Center() const { return (min + max) * 0.5f; }
    CVector2D Size() const { return max - min; }
};
struct UnkPools_le91f18 {
    UnkPoolBounds_le91f18* values;
    CStrId* keys;
    u32 count;
};
using UnkPoolIter_le91f18 = base::UnkIterValue<UnkPoolBounds_le91f18, CStrId>;

// Whether each hint has been used, by its name.
struct UnkHintFlags_le91f18 {
    bool* values;
    CStrId* keys;
    u32 count;
};

// The minimap's tunable: the colours of the areas (each second heat colour is for the other parameter set).
struct UnkMinimapTunable_le91f18 {
    u8 pad_0x0[0x24];
    UnkMinimapVec3 no_freeze_color;  // 0x24
    u8 pad_0x30[0xa8 - 0x30];
    UnkMinimapVec3 emmy_color;       // 0xa8
    UnkMinimapVec3 emmy_calm_color;  // 0xb4
    u8 pad_0xc0[0xc];
    UnkMinimapVec3 heat_color;        // 0xcc
    UnkMinimapVec3 heat_other_color;  // 0xd8
    UnkMinimapVec3 water_color;       // 0xe4
    UnkMinimapVec3 freeze_color;      // 0xf0
    UnkMinimapVec3 lava_color;        // 0xfc
};
static_assert(__builtin_offsetof(UnkMinimapTunable_le91f18, lava_color) == 0xfc, "layout");

// The object the minimap draws into and the layer it draws this time.
struct UnkMinimapPass_le91f18 {
    UnkSceneObject* object;
    u8 pad_0x8[0x28];
    u32 layer;  // 0x30
};

struct UnkMinimapManager_le91f18 {
    u8 pad_0x0[0x68];
    UnkMapData_le91f18* map;  // 0x68
    u8 pad_0x70[0xa0];
    CStrId scenario;  // 0x110
    u8 pad_0x118[0xd63d6a - 0x118];
    bool field_0xd63d6a;
    u8 pad_0xd63d6b[0x225];
    UnkMinimapPass_le91f18 pass;  // 0xd63f90
    u8 pad_0xd63fc8[0xd64540 - 0xd63fc8];
    f32 hint_alpha;  // 0xd64540
};
static_assert(__builtin_offsetof(UnkMinimapManager_le91f18, pass) == 0xd63f90, "layout");
static_assert(__builtin_offsetof(UnkMinimapManager_le91f18, hint_alpha) == 0xd64540, "layout");

// The reflected types of the values read.
struct UnkRoomListTag_le91f18;
struct UnkPoolsTag_le91f18;
struct UnkHintsTag_le91f18;
template <>
struct base::reflection::UnkFieldTraits<UnkRoomListTag_le91f18> {
    static const CType* type() { return &g_type_CRntVector_CStrId; }
};
template <>
struct base::reflection::UnkFieldTraits<UnkPoolsTag_le91f18> {
    static const CType* type() { return &g_unk_7172733a70; }
};
template <>
struct base::reflection::UnkFieldTraits<UnkHintsTag_le91f18> {
    static const CType* type() { return reinterpret_cast<const CType*>(&g_unk_7172735f58); }
};

// The value of the tag's type stored under `name` in the blackboard section `section`, or null.
template <class Tag, class T>
inline T* StoredValue_le91f18(CBlackboard* blackboard, const CStrId& section, const CGameBBPropID& name) {
    CBlackboard::CSection* s = fn_7101047270(blackboard, section);
    if (!s)
        return nullptr;
    auto* properties = reinterpret_cast<base::UnkKeyedValueLookup<Tag>*>(&s->data.properties);
    base::reflection::UnkReflValue* v = properties->Find(reinterpret_cast<const base::UnkStrIdMember&>(name.id));
    if (v == properties->End())
        return nullptr;
    const CType* type = v->type;
    if (!type)
        return nullptr;
    void* p = v->by_reference == 1 || type->m_size > 8 ? v->data : v;
    bool ok = fn_710009d50c(type, base::reflection::UnkFieldTraits<Tag>::type());
    return ok ? static_cast<T*>(p) : nullptr;
}

// Adds a shape to the minimap's draw lists, in a colour and moved by an offset.
static inline void AddGeo_le91f18(const void* shape, UnkMinimapColor color, Vector3 offset) {
    UnkMinimapDrawList* lists = g_unk_71729cdaa0.lists;
    fn_7100eb8a20(&lists[0], &lists[3], &lists[1], shape, reinterpret_cast<const UnkMinimapMarkerColor&>(color),
                  reinterpret_cast<const UnkMinimapMarkerArg&>(offset));
}

static inline f32 Clamp_le91f18(f32 v, f32 lo, f32 hi) {
    return !(v <= lo) ? (v >= hi ? hi : v) : lo;
}

// Adds a pool's shape to the draw lists, its vertices kept inside the box around `center`.
static inline void AddPool_le91f18(const UnkMapGeo_le91f18* geo, CVector2D size, CVector2D center,
                                   const UnkMinimapColor& color) {
    UnkMinimapDrawList* lists = g_unk_71729cdaa0.lists;
    CRntVector<Vector3>* vertices = reinterpret_cast<CRntVector<Vector3>*>(&lists[0]);
    CRntVector<UnkMinimapColor>* colors = reinterpret_cast<CRntVector<UnkMinimapColor>*>(&lists[1]);
    CRntVector<u16>* indices = reinterpret_cast<CRntVector<u16>*>(&lists[3]);

    const u16* index_end = geo->indices.data + geo->indices.count;
    u32 first = vertices->count;
    for (const u16* index = geo->indices.data; index != index_end; ++index)
        indices->PushBack(*index + first);

    const CVector2D half = size * 0.5f;
    const CVector2D min = center - half;
    const CVector2D max = center + half;
    const Vector3* vertex_end = geo->vertices.data + geo->vertices.count;
    for (const Vector3* vertex = geo->vertices.data; vertex != vertex_end; ++vertex) {
        CVector2D p;
        fn_710007b430(&p, reinterpret_cast<const base::math::CVector3D*>(vertex));
        vertices->PushBackCopy(
            Vector3(Clamp_le91f18(p.x, min.x, max.x), Clamp_le91f18(p.y, min.y, max.y), 250.0f));
        colors->PushBackCopy(color);
    }
}

static inline void* FindActor_le91f18(UnkGameManager* manager, const CStrId& name) {
    const u64 id = name.data->string.key;
    alignas(8) const u32 flags = g_unk_71727bebb8;
    return fn_7100deba8c(manager, &id, &flags);
}

// A pool's component as the game runs it: its box's centre and size now.
struct UnkLivePoolVtbl_le91f18 {
    void* slots[0x178 / 8];
    Vector3 (*vf_0x178)(void* self);  // the size
    Vector3 (*vf_0x180)(void* self);  // the centre
};
struct UnkLivePool_le91f18 {
    UnkLivePoolVtbl_le91f18* vtable;
};

// Whether the scenario is one of the three whose rooms change when the manager's flag is set.
static inline bool RoomsChanged_le91f18(UnkGameManager* manager, const CStrId& scenario) {
    return reinterpret_cast<UnkRoomGameManagerView*>(manager)->field_0x2441 &&
           (scenario.data == g_unk_71727c7fe8.data || scenario.data == g_unk_71727c7ff0.data ||
            scenario.data == g_unk_71727c8000.data);
}

void fn_7100e91f18(UnkMinimapManager_le91f18* self) {
    if (!self->pass.object || !self->map)
        return;
    fn_71001be430(self->pass.object->field_0x130, 0, false);
    fn_71001be430(self->pass.object->field_0x130, 1, false);
    self->pass.layer = self->pass.layer == 0;
    UnkMinimapDrawList* lists = g_unk_71729cdaa0.lists;
    lists[0].count = 0;
    lists[1].count = 0;
    lists[3].count = 0;

    UnkGameManager* manager = g_unk_7101d47310;
    CStrId section = fn_7100dfbda4(manager, self->scenario);
    bool changed = RoomsChanged_le91f18(g_unk_7101d47310, self->scenario);
    CBlackboard* blackboard = &manager->field_0x968;
    const UnkMinimapTunable_le91f18& tunable = reinterpret_cast<const UnkMinimapTunable_le91f18&>(g_tunable_minimap_manager);
    const Vector3& zero = reinterpret_cast<const Vector3&>(g_unk_710164779c);

    const UnkMinimapVec3 emmy_color = self->field_0xd63d6a ? tunable.emmy_calm_color : tunable.emmy_color;
    for (UnkMapGeo_le91f18& geo : self->map->emmy_rooms)
        AddGeo_le91f18(&geo, UnkMinimapColor(emmy_color, 1.0f), zero);

    const UnkMinimapVec3 heat_color = changed ? tunable.heat_other_color : tunable.heat_color;
    if (auto* rooms = StoredValue_le91f18<UnkRoomListTag_le91f18, CRntVector<CStrId>>(blackboard, section,
                                                                                  RoomNamesId(g_unk_71727461c8))) {
        for (const CStrId& room : *rooms) {
            UnkMapGeos_le91f18& geos = self->map->heat_rooms;
            UnkMapGeo_le91f18* geo = geos.Find(room);
            if (geo != geos.End())
                AddGeo_le91f18(geo, UnkMinimapColor(heat_color, 1.0f), zero);
        }
    }

    const UnkMinimapVec3 freeze_color = tunable.freeze_color;
    if (auto* rooms = StoredValue_le91f18<UnkRoomListTag_le91f18, CRntVector<CStrId>>(blackboard, section,
                                                                                  RoomNamesId(g_unk_7172745bc0))) {
        for (const CStrId& room : *rooms) {
            UnkMapGeos_le91f18& geos = self->map->freeze_rooms;
            UnkMapGeo_le91f18* geo = geos.Find(room);
            if (geo != geos.End())
                AddGeo_le91f18(geo, UnkMinimapColor(freeze_color, 1.0f), zero);
        }
    }

    if (changed) {
        const UnkMinimapVec3 no_freeze_color = tunable.no_freeze_color;
        for (UnkMapGeo_le91f18& geo : self->map->no_freeze_rooms)
            AddGeo_le91f18(&geo, UnkMinimapColor(no_freeze_color, 1.0f), zero);
    }

    UnkPools_le91f18* pools[2] = {
        StoredValue_le91f18<UnkPoolsTag_le91f18, UnkPools_le91f18>(blackboard, section, RoomNamesId(g_unk_7172733360)),
        StoredValue_le91f18<UnkPoolsTag_le91f18, UnkPools_le91f18>(blackboard, section, RoomNamesId(g_unk_7172734660))};
    UnkMinimapColor colors[2] = {UnkMinimapColor(tunable.lava_color, 1.0f), UnkMinimapColor(tunable.water_color, 1.0f)};
    UnkMapGeos_le91f18* pool_geos[2] = {nullptr, &self->map->water_pools};
    const CStrId* current_id = fn_7100de9bf8(g_unk_7101d47310);
    const auto* scenario = self->scenario.data;
    const auto* current = current_id->data;
    for (u32 i = 0; i < 2; ++i) {
        UnkPools_le91f18* pool = pools[i];
        if (!pool)
            continue;
        const CStrId* names = pool->keys;
        UnkPoolBounds_le91f18* values = pool->values;
        UnkPoolIter_le91f18 it;
        it.SetRef(names, values);
        for (; it.ref.index != pool->keys + pool->count; ++it.ref.index, ++it.ref.element) {
            CVector2D center = it.Element().Center();
            CVector2D size = it.Element().Size();
            if (scenario == current) {
                if (void* actor = FindActor_le91f18(g_unk_7101d47310, it.Index())) {
                    if (auto* live = reinterpret_cast<UnkLivePool_le91f18*>(fn_7100899610(actor))) {
                        {
                            Vector3 v = live->vtable->vf_0x180(live);
                            fn_710007b444(&center, reinterpret_cast<const UnkVec3*>(&v));
                        }
                        {
                            Vector3 v = live->vtable->vf_0x178(live);
                            fn_710007b444(&size, reinterpret_cast<const UnkVec3*>(&v));
                        }
                    }
                }
            }
            UnkMapGeo_le91f18* geo = nullptr;
            UnkMapGeo_le91f18* end = nullptr;
            if (UnkMapGeos_le91f18* geos = pool_geos[i]) {
                geo = geos->Find(it.Index());
                end = geos->End();
            }
            if (geo && geo != end)
                AddPool_le91f18(geo, size, center, colors[i]);
            else
                fn_7100eb8cf0(&lists[0], &lists[3], &lists[1], &it.Element(), colors[i], true, 250.0f);
        }
    }

    const f32 hint_alpha = self->hint_alpha;
    if (auto* hints = StoredValue_le91f18<UnkHintsTag_le91f18, UnkHintFlags_le91f18>(blackboard, section,
                                                                                RoomNamesId(g_unk_7172711390))) {
        const bool* used = hints->values;
        for (const CStrId* name = hints->keys; name != hints->keys + hints->count; ++name, ++used) {
            if (!*used) {
                UnkMapGeos_le91f18& geos = self->map->hints;
                UnkMapGeo_le91f18* geo = geos.Find(*name);
                if (geo != geos.End())
                    AddGeo_le91f18(geo, UnkMinimapColor(UnkMinimapVec3(1.0f, 1.0f, 1.0f), hint_alpha), zero);
            }
        }
    }

    fn_7100148148(self->pass.object, self->pass.layer, UnkMinimapSpan(lists[0]), UnkMinimapSpan(lists[1]));
    fn_7100148178(self->pass.object, self->pass.layer, UnkMinimapSpan(lists[3]), true);
    fn_71001be430(self->pass.object->field_0x130, self->pass.layer, true);
    fn_7100149490(self->pass.object, true);
}
