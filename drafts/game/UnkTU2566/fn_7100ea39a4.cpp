// Unit 2566 (CMinimapManager): draws the map's vignettes the blackboard section has not revealed and
// collects the occluders of the current area's vignette components. Names and layouts are
// placeholders.
#include "base/UnkCollectionIter.h"
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/UnkZeroVector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CActorComponent.h"
#include "game/CBlackboard.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkItemProperties.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2566.h"
#include "game/UnkMinimapStatics.h"
#include "types.h"

namespace unk_static_init {
struct UnkEnumType;
}
using base::global::CRntSmallDictionary;
using base::global::CRntVector;
using base::global::CStrId;
using base::reflection::ReflectedObject;
using unk_static_init::UnkEnumType;

extern UnkPropertyEx<> g_unk_71727133c0;  // OCCLUDER_VIGNETTES
extern UnkEnumType g_unk_7172735f58;      // its value type

struct UnkMinimapMarkerColor;
struct UnkMinimapMarkerArg;
void fn_7100eb8a20(UnkMinimapDrawList* lists0, UnkMinimapDrawList* lists3, UnkMinimapDrawList* lists1,
                   const void* shape, const UnkMinimapMarkerColor& color, const UnkMinimapMarkerArg& arg);
ReflectedObject* CBreakableVignetteComponent_FindByKey(void* key);
char* fn_7100762b74();

// A vignette's shape (0x60 bytes).
struct UnkVignetteGeo_ea39a4 {
    u8 unk_0x0[0x60];
};

struct UnkMinimapData_ea39a4 {
    u8 unk_0x0[0x6050];
    CRntSmallDictionary<CStrId, UnkVignetteGeo_ea39a4> vignette_geos;
};

struct UnkMinimapOwner_ea39a4 {
    u8 unk_0x0[0x68];
    UnkMinimapData_ea39a4* map;
    u8 unk_0x70[0xa0];
    CStrId area;  // 0x110
    u8 unk_0x118[0xd63d08 - 0x118];
    CRntVector<void*> occluders;
    u8 unk_0xd63d30[0xd64448 - 0xd63d30];
    CRntVector<void*> found_occluders;
};
static_assert(__builtin_offsetof(UnkMinimapOwner_ea39a4, occluders) == 0xd63d08, "layout");
static_assert(__builtin_offsetof(UnkMinimapOwner_ea39a4, found_occluders) == 0xd64448, "layout");

// A vignette component: its occluder and whether it is active.
struct UnkVignetteComponent_ea39a4 {
    u8 unk_0x0[0x30];
    void* occluder;
    u8 unk_0x38[0x3];
    bool field_0x3b;
};

// A weak handle in the game manager's list.
struct UnkHandle_ea39a4 {
    u8 unk_0x0[0x10];
    ReflectedObject* object;
};

// Which vignettes are revealed, keyed by their id.
struct UnkVignetteFlags_ea39a4 {
    bool* values;
    CStrId* keys;
    u32 count;
};

struct UnkSectionValues_ea39a4 {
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

struct UnkGeoColor_ea39a4 {
    f32 r, g, b, a;
};

static inline const UnkQualifiedId& VignettesQualifiedId() {
    UnkQualifiedId& qid = ItemQualifiedId(g_unk_71727133c0);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(g_unk_71727133c0), base::global::CStrId::Empty());
    return qid;
}

void fn_7100ea39a4(UnkMinimapOwner* owner, CBlackboard* blackboard, CBlackboard::CSection* section) {
    UnkMinimapOwner_ea39a4* self = reinterpret_cast<UnkMinimapOwner_ea39a4*>(owner);
    bool in_current_area = self->area == *fn_7100de9bf8(g_unk_7101d47310);
    self->found_occluders.Clear();
    if (section) {
        const UnkQualifiedId& qid = VignettesQualifiedId();
        UnkSectionValues_ea39a4* values = reinterpret_cast<UnkSectionValues_ea39a4*>(&section->data.properties);
        base::reflection::UnkReflValue* v = values->Find(*reinterpret_cast<const u64*>(&qid.id));
        if (v != &values->values[values->count] && v->type) {
            void* p = v->by_reference == 1 || *reinterpret_cast<const u64*>(v->type + 0x18) > 8 ? v->data : v;
            bool ok = fn_710009d50c(reinterpret_cast<const base::reflection::CType*>(v->type),
                                    reinterpret_cast<const base::reflection::CType*>(&g_unk_7172735f58));
            if (UnkVignetteFlags_ea39a4* flags = ok ? static_cast<UnkVignetteFlags_ea39a4*>(p) : nullptr) {
                bool* revealed = flags->values;
                CStrId* ids = flags->keys;
                base::UnkIterValue<bool, CStrId> it;
                it.SetRef(ids, revealed);
                for (; it.ref.index != flags->keys + flags->count; ++it.ref.index, ++it.ref.element) {
                    if (it.Element())
                        continue;
                    CRntSmallDictionary<CStrId, UnkVignetteGeo_ea39a4>& geos = self->map->vignette_geos;
                    UnkVignetteGeo_ea39a4* geo = geos.Find(it.Index());
                    if (geo == geos.End())
                        continue;
                    UnkGeoColor_ea39a4 color = {};
                    base::math::CVector3D offset = g_unk_710164779c;
                    UnkMinimapDrawList* lists = g_unk_71729cdaa0.lists;
                    fn_7100eb8a20(&lists[0], &lists[3], &lists[1], geo,
                                  reinterpret_cast<const UnkMinimapMarkerColor&>(color),
                                  reinterpret_cast<const UnkMinimapMarkerArg&>(offset));
                    ReflectedObject* component = CBreakableVignetteComponent_FindByKey(&it.Index());
                    if (in_current_area && component) {
                        void* occluder = reinterpret_cast<UnkVignetteComponent_ea39a4*>(component)->occluder;
                        self->found_occluders.PushBack(occluder);
                    }
                }
            }
        }
    }
    if (in_current_area) {
        UnkGameManagerIdList* list = reinterpret_cast<UnkGameManagerIdList*>(fn_7100762b74());
        for (void** entry = list->data, **end = list->data + list->count; entry != end; ++entry) {
            UnkHandle_ea39a4* handle = static_cast<UnkHandle_ea39a4*>(*entry);
            if (!handle)
                continue;
            ReflectedObject* object = handle->object;
            if (!object)
                continue;
            if (!fn_710009d50c(object->refl_GetDynamicClass(), fn_710076238c()))
                continue;
            if (!fn_710024fbc8(object))
                continue;
            UnkVignetteComponent_ea39a4* component = reinterpret_cast<UnkVignetteComponent_ea39a4*>(object);
            if (!component->field_0x3b)
                continue;
            void* occluder = component->occluder;
            self->found_occluders.PushBack(occluder);
        }
    }
    self->occluders.Assign(self->found_occluders);
}
