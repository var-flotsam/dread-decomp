// Unit 2566 (CMinimapManager): draws the map's vignettes the blackboard section has not revealed and
// collects the occluders of the current area's vignette components.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include "base/global/CRntSmallDictionary.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/UnkZeroVector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CActorComponent.h"
#include "game/CBlackboard.h"
#include "game/CBreakableVignetteComponent.h"
#include "game/CLogicShapeComponent.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkItemProperties.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2566.h"
#include "game/UnkMinimapStatics.h"
#include "game/minimap/CAnimatedValue/SAnimConfig.h"
#include "types.h"

using base::global::CRntSmallDictionary;
using base::global::CRntVector;
using base::global::CStrId;
using base::reflection::ReflectedObject;


struct UnkMinimapMarkerColor;
struct UnkMinimapMarkerArg;
ReflectedObject* CBreakableVignetteComponent_FindByKey(void* key);

// A vignette's shape (0x60 bytes).
struct UnkVignetteGeo_lea39a4 {
    u8 unk_0x0[0x60];
};

struct UnkMinimapData_lea39a4 {
    u8 unk_0x0[0x6050];
    CRntSmallDictionary<CStrId, UnkVignetteGeo_lea39a4> vignette_geos;
};

// This function's own view of the owner.
struct UnkMinimapOwner_lea39a4 {
    u8 unk_0x0[0x68];
    UnkMinimapData_lea39a4* map;
    u8 unk_0x70[0xa0];
    CStrId area;  // 0x110
    u8 unk_0x118[0xd63d08 - 0x118];
    CRntVector<void*> occluders;
    u8 unk_0xd63d30[0xd64448 - 0xd63d30];
    CRntVector<void*> found_occluders;
};
static_assert(__builtin_offsetof(UnkMinimapOwner_lea39a4, occluders) == 0xd63d08, "layout");
static_assert(__builtin_offsetof(UnkMinimapOwner_lea39a4, found_occluders) == 0xd64448, "layout");

// A vignette component: its occluder and whether it is active.
struct UnkVignetteComponent_lea39a4 {
    u8 unk_0x0[0x30];
    void* occluder;
    u8 unk_0x38[0x3];
    bool field_0x3b;
};

// A weak handle in the game manager's list.
struct UnkHandle_lea39a4 {
    u8 unk_0x0[0x10];
    ReflectedObject* object;
};

// Which vignettes are revealed, keyed by their id.
struct UnkVignetteFlags_lea39a4 {
    bool* values;
    CStrId* keys;
    u32 count;
};

// An iterator over the flags: it refers to an id and its flag (state 2) or holds a copy (state 1).
struct UnkVignetteFlagIter_lea39a4 {
    struct Value {
        CStrId index;
        bool element;
    };
    union {
        Value value;
        struct {
            CStrId* index;
            bool* element;
        } ref;
    };
    s32 state;

    UnkVignetteFlagIter_lea39a4(CStrId* index, bool* element) {
        state = 2;
        ref.index = index;
        ref.element = element;
    }
    ~UnkVignetteFlagIter_lea39a4() {
        if (state == 2) {
        } else if (state == 1) {
            value.~Value();
        } else {
            return;
        }
        state = 0;
    }
    CStrId& Index() { return state == 2 ? *ref.index : value.index; }
    bool& Element() { return state == 2 ? *ref.element : value.element; }
    void operator++() {
        ++ref.index;
        ++ref.element;
    }
};

struct UnkSectionValues_lea39a4 {
    base::reflection::UnkReflValue* values;
    u64* ids;
    u32 count;

    base::reflection::UnkReflValue* Find(const u64& id) {
        for (u64 i = 0; i < count; ++i)
            if (ids[i] == id)
                return &values[i];
        return &values[count];
    }
};

struct UnkGeoColor_lea39a4 {
    f32 r, g, b, a;
};

// Adds a shape to the map's draw lists.
static inline void AddShape(const UnkVignetteGeo_lea39a4* geo, const UnkGeoColor_lea39a4& color,
                            const base::math::CVector3D& offset) {
    UnkMinimapDrawList* lists = g_unk_71729cdaa0.lists;
    fn_7100eb8a20(&lists[0], &lists[3], &lists[1], geo, reinterpret_cast<const UnkMinimapMarkerColor&>(color),
                  reinterpret_cast<const UnkMinimapMarkerArg&>(offset));
}

static inline const CGameBBPropID& VignettesQualifiedId() {
    CGameBBPropID& qid = ItemQualifiedId(g_unk_71727133c0);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(g_unk_71727133c0), base::global::CStrId::Empty());
    return qid;
}

void fn_7100ea39a4(UnkMinimapOwner_lea39a4* self, CBlackboard* blackboard, CBlackboard::CSection* section) {
    CRntVector<void*>& found = self->found_occluders;
    bool in_current_area = self->area == *fn_7100de9bf8(g_unk_7101d47310);
    found.Clear();
    if (section) {
        const CGameBBPropID& qid = VignettesQualifiedId();
        UnkSectionValues_lea39a4* values = reinterpret_cast<UnkSectionValues_lea39a4*>(&section->data.properties);
        base::reflection::UnkReflValue* v = values->Find(*reinterpret_cast<const u64*>(&qid.id));
        if (v != &values->values[values->count] && v->type) {
            void* p = v->by_reference == 1 || v->type->m_size > 8 ? v->data : v;
            bool ok = fn_710009d50c(reinterpret_cast<const base::reflection::CType*>(v->type),
                                    reinterpret_cast<const base::reflection::CType*>(&g_unk_7172735f58));
            if (UnkVignetteFlags_lea39a4* flags = ok ? static_cast<UnkVignetteFlags_lea39a4*>(p) : nullptr) {
                UnkVignetteFlagIter_lea39a4 it(flags->keys, flags->values);
                UnkGeoColor_lea39a4 color;
                base::math::CVector3D offset;
                for (; it.ref.index != flags->keys + flags->count; ++it) {
                    if (it.Element())
                        continue;
                    CRntSmallDictionary<CStrId, UnkVignetteGeo_lea39a4>& geos = self->map->vignette_geos;
                    UnkVignetteGeo_lea39a4* geo = geos.Find(it.Index());
                    if (geo == geos.End())
                        continue;
                    color = {};
                    offset = g_unk_710164779c;
                    AddShape(geo, color, offset);
                    ReflectedObject* component = CBreakableVignetteComponent_FindByKey(&it.Index());
                    if (in_current_area && component) {
                        void* occluder = reinterpret_cast<UnkVignetteComponent_lea39a4*>(component)->occluder;
                        found.PushBackCopy(occluder);
                    }
                }
            }
        }
    }
    if (in_current_area) {
        UnkGameManagerIdList* list = reinterpret_cast<UnkGameManagerIdList*>(fn_7100762b74());
        for (void** entry = list->data, **end = list->data + list->count; entry != end; ++entry) {
            UnkHandle_lea39a4* handle = static_cast<UnkHandle_lea39a4*>(*entry);
            if (!handle)
                continue;
            ReflectedObject* object = handle->object;
            if (!object)
                continue;
            if (!fn_710009d50c(object->refl_GetDynamicClass(), fn_710076238c()))
                continue;
            if (!fn_710024fbc8(object))
                continue;
            UnkVignetteComponent_lea39a4* component = reinterpret_cast<UnkVignetteComponent_lea39a4*>(object);
            if (!component->field_0x3b)
                continue;
            void* occluder = component->occluder;
            found.PushBackCopy(occluder);
        }
    }
    self->occluders.Assign(found);
}
