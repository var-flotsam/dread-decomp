// Unit 2566 (minimap manager): draws the map's magnet surfaces that reach into the view: the fixed ones, or hides
// the icon of one out of sight, then the moving ones with their paths, in the colours for whether they move now.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_aca57c/UnkBufferString.h"
#include "base/UnkFreedVectorPair.h"
#include "base/global/CRntString.h"
#include "base/global/CRntStringAssign.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/CVectorOps.h"
#include "base/math/UnkZeroVector3.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CBlackboard.h"
#include "game/CCharClassActivatableComponent.h"
#include "game/CMagnetSlidingBlockComponent.h"
#include "game/CMagnetSurfaceHuskComponent.h"
#include "game/CMinimapData.h"
#include "game/UnkBufferStringPool.h"
#include "game/UnkCooldownManager_ldf2b68.h"
#include "game/UnkGameManager.h"
#include "game/UnkMinimapManagerView.h"
#include "game/UnkMinimapStatics.h"
#include "game/UnkTU2564.h"
#include "game/UnkTU57.h"
#include "game/UnkTU782.h"
#include "game/minimap/CAnimatedValue/SAnimConfig.h"
#include "reflected/CMinimapManager/CTunableMinimapManager.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;
using base::math::CVector3D;
using base::math::Vector3;
using base::reflection::PropertyBlackboardIds;

// A string on 0x40 bytes of inline storage.
struct UnkString40_a5178 : UnkBufferString<0x40, g_inline_string_64_allocator_vtable> {
    explicit UnkString40_a5178(const char* str) : UnkBufferString(str) {}
    // The first `length` characters of `str`.
    UnkString40_a5178(const char* str, u32 length) { CRntString_AssignPrefix(Str(), str, length); }
    explicit UnkString40_a5178(const CRntString& str) { CRntString_Assign(Str(), &str); }
};

// A copy of the text with every `from` replaced by `to`.
UnkString40_a5178 fn_7100ea5178(const CRntString* text, const char* from, const char* to);

// A magnet surface that stays in place: its path and its shape.
struct UnkMagnetSurface_lea4740 {
    UnkFreedVector<u32> path;
    u8 pad_0x28[0x20];
    UnkFreedVectorPair shape;  // 0x48
};
static_assert(sizeof(UnkMagnetSurface_lea4740) == 0xa8, "layout");

// The map's magnet surfaces: the fixed ones by the name of their entity, and the moving ones.
struct UnkMagnetMap_lea4740 {
    u8 pad_0x0[0x6258];
    UnkMagnetSurface_lea4740* values;
    CStrId* keys;
    u32 count;
    u8 pad_0x626c[0x14];
    base::global::CRntVector<CMinimapData::SMovingMagnetSurfaceData> moving;  // 0x6280
};
static_assert(__builtin_offsetof(UnkMagnetMap_lea4740, moving) == 0x6280, "layout");

// An iterator over the fixed surfaces: it refers to a name and its surface (state 2) or holds a copy (state 1).
struct UnkMagnetSurfaceIter_lea4740 {
    struct Value {
        CStrId index;
        UnkMagnetSurface_lea4740 element;
    };
    union {
        Value value;
        struct {
            CStrId* index;
            UnkMagnetSurface_lea4740* element;
        } ref;
    };
    s32 state;

    UnkMagnetSurfaceIter_lea4740(CStrId* index, UnkMagnetSurface_lea4740* element) {
        state = 2;
        ref.index = index;
        ref.element = element;
    }
    ~UnkMagnetSurfaceIter_lea4740() {
        if (state == 1)
            value.~Value();
        else if (state != 2)
            return;
        state = 0;
    }
    CStrId& Index() { return state == 2 ? *ref.index : value.index; }
    UnkMagnetSurface_lea4740& Element() { return state == 2 ? *ref.element : value.element; }
    void operator++() {
        ++ref.index;
        ++ref.element;
    }
};

// A colour and its opacity; its copies are written member by member.
struct UnkMapColor_lea4740 {
    Vector3 rgb;
    f32 a;
    UnkMapColor_lea4740(const CVector3D& color, f32 a) : rgb(reinterpret_cast<const Vector3&>(color)), a(a) {}
    UnkMapColor_lea4740(const UnkMapColor_lea4740& o) {
        rgb.x = o.rgb.x;
        rgb.y = o.rgb.y;
        rgb.z = o.rgb.z;
        a = o.a;
    }
};

// The id an entity's property is kept under in its scenario's section.
struct UnkPropertyId_lea4740 {
    alignas(8) u8 storage[sizeof(PropertyBlackboardIds::Value)];

    UnkPropertyId_lea4740(UnkProperty& property, const CStrId& entity) {
        fn_71004f1748(reinterpret_cast<PropertyBlackboardIds::Value*>(storage),
                      reinterpret_cast<base::reflection::UnkReflRegistryItem*>(&property), entity);
    }
    ~UnkPropertyId_lea4740() { Id()->~CStrId(); }
    CStrId* Id() { return reinterpret_cast<CStrId*>(storage); }
};

inline const UnkMinimapRect& BoxOf(const UnkFreedVectorPair& shape) {
    return reinterpret_cast<const UnkMinimapRect&>(shape.field_0x50);
}

inline bool Overlaps(const UnkMinimapRect& view, const UnkMinimapRect& box) {
    return box.max_x >= view.min_x && box.min_x <= view.max_x && box.max_y >= view.min_y && box.min_y <= view.max_y;
}

// Adds a shape to the map's draw lists.
static inline void AddShape(const UnkFreedVectorPair& shape, UnkMapColor_lea4740 color, Vector3 offset) {
    UnkMinimapDrawList* lists = g_unk_71729cdaa0.lists;
    fn_7100eb8a20(&lists[0], &lists[3], &lists[1], &shape, reinterpret_cast<const UnkMinimapMarkerColor&>(color),
                  reinterpret_cast<const UnkMinimapMarkerArg&>(offset));
}

// The id's string, counting the read.
inline const CRntString& TextOf_lea4740(const CStrId& id) {
    ++id.data->reads;
    return id.data->string;
}

// Whether the magnets that need power work in a scenario: not in the first ones while the cooldown lasts.
inline bool MagnetsPowered(const CStrId& scenario) {
    if (!reinterpret_cast<const UnkCooldownManager_ldf2b68*>(g_unk_7101d47310)->cooldown)
        return true;
    return scenario.data != g_unk_71727c7fe8.data && scenario.data != g_unk_71727c7ff0.data &&
           scenario.data != g_unk_71727c8000.data;
}

// NON_MATCHING(minor): two registers swapped in the first loop, and one argument is computed before the others.
void fn_7100ea4740(UnkMinimapManager_e9336c* self, CBlackboard* blackboard, CBlackboard::CSection* section) {
    const auto& tunable = reinterpret_cast<const CMinimapManager::CTunableMinimapManager&>(g_tunable_minimap_manager);
    const UnkMapColor_lea4740 moving_color(tunable.vLavaColor, 1.0f);
    const UnkMapColor_lea4740 still_color(tunable.vDefaultColor * 0.7f, 1.0f);
    const bool powered = MagnetsPowered(self->scenario);

    {
        UnkMagnetMap_lea4740* map = static_cast<UnkMagnetMap_lea4740*>(self->map);
        for (UnkMagnetSurfaceIter_lea4740 it(map->keys, map->values); it.ref.index != map->keys + map->count; ++it) {
            const UnkMagnetSurface_lea4740& surface = it.Element();
            if (!Overlaps(self->view, BoxOf(surface.shape))) {
                if (UnkMinimapNodeItem* icon = FindItem(&self->records, &it.Index(), 0))
                    fn_7100eb7700(icon, false, true, false);
                continue;
            }
            bool shown = true;
            if (section) {
                const CRntString& entity = TextOf_lea4740(it.Index());
                if (&entity != &g_string_pool->empty.string && CRntString_Contains(&entity, "Scorpius")) {
                    const CStrId name(*fn_7100ea5178(&TextOf_lea4740(it.Index()), ":0", g_empty_text).Str(), true);
                    fn_710006d11c(section, UnkPropertyId_lea4740(g_unk_7172737e70, name).Id(), &shown);
                }
            }
            if (shown)
                AddShape(surface.shape, UnkMapColor_lea4740(tunable.vMagnetSurfaceColor, 1.0f),
                         reinterpret_cast<const Vector3&>(g_unk_710164779c));
        }
    }

    for (CMinimapData::SMovingMagnetSurfaceData& surface : static_cast<UnkMagnetMap_lea4740*>(self->map)->moving) {
        if (!Overlaps(self->view, BoxOf(surface.field_0x78)) && !Overlaps(self->view, BoxOf(surface.field_0xd8)))
            continue;
        const CStrId& entity = reinterpret_cast<const CStrId&>(surface.sMoveEntityID);
        bool finished = false;
        bool moving = false;
        bool has_path = true;
        switch (surface.iEntityType) {
            case 1:
                if (section)
                    fn_710006d11c(section, UnkPropertyId_lea4740(g_unk_717272a3f0, entity).Id(), &moving);
                moving = moving & powered;
                break;
            case 0:
                moving = powered;
                break;
            case 2:
                if (section)
                    fn_710006d11c(section, UnkPropertyId_lea4740(g_unk_7172737530, entity).Id(), &finished);
                has_path = false;
                break;
        }
        if (finished)
            continue;
        if (has_path)
            AddShape(surface.field_0x78, moving ? moving_color : still_color, reinterpret_cast<const Vector3&>(g_unk_710164779c));
        AddShape(surface.field_0xd8, UnkMapColor_lea4740(tunable.vMagnetSurfaceColor, 1.0f),
                 reinterpret_cast<const Vector3&>(g_unk_710164779c));
    }
}
