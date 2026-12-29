// Unit 2566 (CMinimapManager::CTunableMinimapManager): for each marker of the map that the blackboard
// section of the current map has no entry for yet, stores whether the area around it is in view.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CAbilityShinespark.h"
#include "game/CBlackboard.h"
#include "game/CUsableComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkMinimapRect.h"
#include "game/UnkTU1689.h"
#include "game/UnkTU782.h"
#include "game/UnkTypedValue.h"
#include "types.h"

using base::global::CStrId;

struct UnkMinimapOwner;

// The view the markers are tested against.
struct UnkMinimapView_le98768;
struct UnkArea_le98768;
bool fn_7100e79c64(UnkMinimapView_le98768* self, const UnkArea_le98768* area, void* arg, f32 scale);

// A marker record (0x80 bytes), its position first.
struct UnkMapMarker_le98768 {
    base::math::CVector2D pos;
    u8 pad_0x8[0x78];
};

// The markers of a map: the records and their keys.
struct UnkMapMarkers_le98768 {
    u8 pad_0x0[0x62a8];
    UnkMapMarker_le98768* values;
    CStrId* keys;
    u32 count;
};

// A key and its record, destroyed out of line (src/game_aca57c/fn_7100e4ed10.cpp).
struct UnkIdsArraysRecord;
struct UnkMapMarkerEntry_le98768 {
    CStrId key;
    UnkMapMarker_le98768 marker;
};

// An iterator over the markers: it refers to a key and its record (state 2) or holds a copy (state 1).
struct UnkMapMarkerIter_le98768 {
    union {
        UnkMapMarkerEntry_le98768 value;
        struct {
            CStrId* index;
            UnkMapMarker_le98768* element;
        } ref;
    };
    s32 state;

    UnkMapMarkerIter_le98768(CStrId* index, UnkMapMarker_le98768* element) {
        state = 2;
        ref.index = index;
        ref.element = element;
    }
    ~UnkMapMarkerIter_le98768() {
        if (state == 1) {
            fn_7100b47fb0(reinterpret_cast<UnkIdsArraysRecord*>(&value));
        } else if (state != 2) {
            return;
        }
        state = 0;
    }
    CStrId& Index() { return state == 2 ? *ref.index : value.key; }
    UnkMapMarker_le98768& Element() { return state == 2 ? *ref.element : value.marker; }
    void operator++() {
        ++ref.index;
        ++ref.element;
    }
};

struct UnkMarkersOwner_le98768 {
    u8 pad_0x0[0x68];
    UnkMapMarkers_le98768* markers;
    u8 pad_0x70[0xa0];
    CStrId field_0x110;
    UnkMinimapView_le98768* view() { return reinterpret_cast<UnkMinimapView_le98768*>(this + 1); }
};
static_assert(sizeof(UnkMarkersOwner_le98768) == 0x118, "UnkMarkersOwner_le98768 layout");

static inline base::math::CVector2D Min(const base::math::CVector2D& a, const base::math::CVector2D& b) {
    return {!(a.x >= b.x) ? a.x : b.x, !(a.y >= b.y) ? a.y : b.y};
}

static inline base::math::CVector2D Max(const base::math::CVector2D& a, const base::math::CVector2D& b) {
    return {!(a.x <= b.x) ? a.x : b.x, !(a.y <= b.y) ? a.y : b.y};
}

// A bounding area: empty (inverted) until points are added to it.
struct UnkArea_le98768 {
    base::math::CVector2D min;
    base::math::CVector2D max;

    UnkArea_le98768() : min{__FLT_MAX__, __FLT_MAX__}, max{-__FLT_MAX__, -__FLT_MAX__} {}
    void Add(const base::math::CVector2D& p) {
        min = Min(p, min);
        max = Max(p, max);
    }
    void Grow(f32 margin) {
        min.x -= margin;
        min.y -= margin;
        max.x += margin;
        max.y += margin;
    }
};

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_7100e98768(UnkMinimapOwner* owner) {
    UnkMarkersOwner_le98768* self = reinterpret_cast<UnkMarkersOwner_le98768*>(owner);
    UnkGameManager* gm = g_unk_7101d47310;
    CStrId sectionName = fn_7100dfbda4(gm, self->field_0x110);
    UnkTypedValue v;
    UnkMapMarkers_le98768* markers = self->markers;
    for (UnkMapMarkerIter_le98768 it(markers->keys, markers->values); it.ref.index != markers->keys + markers->count;
         ++it) {
        UnkMapMarker_le98768* marker = &it.Element();
        alignas(8) u8 property[sizeof(base::reflection::PropertyBlackboardIds::Value)];
        fn_71004f1748(reinterpret_cast<base::reflection::PropertyBlackboardIds::Value*>(property),
                      reinterpret_cast<base::reflection::UnkReflRegistryItem*>(g_unk_7172753148), it.Index());
        CStrId* name = reinterpret_cast<CStrId*>(property);
        if (!fn_71010474f4(&gm->field_0x968, sectionName, *name)) {
            UnkArea_le98768 area;
            area.Add(marker->pos);
            area.Grow(100.0f);
            bool visible = fn_7100e79c64(self->view(), &area, nullptr, 1.0f);
            alignas(8) u8 property2[sizeof(base::reflection::PropertyBlackboardIds::Value)];
            fn_71004f1748(reinterpret_cast<base::reflection::PropertyBlackboardIds::Value*>(property2),
                          reinterpret_cast<base::reflection::UnkReflRegistryItem*>(g_unk_7172753148), it.Index());
            CStrId* name2 = reinterpret_cast<CStrId*>(property2);
            if (CBlackboard::CSection* section = fn_71010472e0(&gm->field_0x968, sectionName)) {
                if (!gm->field_0x968.field_0xe8) {
                    v.type = base::reflection::ValueType<bool>();
                    v.value = &visible;
                    fn_7100332c80(section, reinterpret_cast<UnkPropertyName*>(name2), &v);
                }
            }
            name2->~CStrId();
        }
        name->~CStrId();
    }
}
