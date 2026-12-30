// Unit 2566 (minimap manager): restarts the minimap's draw state, records the current scenario in the
// visit history, redraws every layer, hands the lists to the camera and saves the history to the
// blackboard.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntSmallDictionary.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CBlackboard.h"
#include "game/CAbilityShinespark.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkMinimapManagerView.h"
#include "game/UnkMinimapStatics.h"
#include "game/UnkSceneObject.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2566.h"
#include "game/UnkTU39.h"
#include "game/UnkTUProperty.h"
#include "game/UnkTypedValue.h"
#include "types.h"

using namespace base::global;
using base::reflection::CType;

struct UnkMinimapCamera;

struct UnkMinimapSpan : UnkSceneSpan {
    UnkMinimapSpan(const UnkMinimapDrawList& list) : UnkSceneSpan{list.data, list.count} {}
};

void fn_7100148160(UnkMinimapCamera* object, u32 layer, const UnkMinimapSpan& a, const UnkMinimapSpan& b,
                   const UnkMinimapSpan& c);
struct UnkIdValuesArrays;
void fn_7100b48944(UnkIdValuesArrays* self, u32 n);

extern UnkPropertyEx<> g_unk_71727ca1d0;
extern CType g_unk_71727cb7f0;

struct UnkMinimapLayers_e9336c {
    u8 pad_0x0[0x6168];
    u8 field_0x6168[0x28];
    u8 field_0x6190[0x28];
    u8 field_0x61b8[0x28];
    u8 field_0x61e0[0x28];
    u8 field_0x6208[0x28];
    u8 field_0x6230[0x28];
};

struct UnkMinimapManager_le9e164;
struct UnkMinimapManager_lea1d78;
void fn_7100e9e164(UnkMinimapManager_le9e164* self, void* layer, u32 kind);
void fn_7100ea1d78(UnkMinimapManager_lea1d78* self);
void fn_7100ea10f0(UnkMinimapManager_e9336c* self);
void fn_7100ea03d0(UnkMinimapManager_e9336c* self);
void fn_7100e95f60(UnkMinimapManager_e9336c* self);
void fn_7100e95904(UnkMinimapManager_e9336c* self);

static inline UnkMinimapLayers_e9336c* Layers(UnkMinimapManager_e9336c* self) {
    return static_cast<UnkMinimapLayers_e9336c*>(self->map);
}

using UnkMinimapVisitVector = CRntVector<UnkMinimapVisit>;

static inline void AddHistory_le9336c(UnkMinimapHistory& history, const CStrId& key, UnkMinimapVisitVector&& value) {
    if (history.count == history.capacity)
        fn_7100b48944(reinterpret_cast<UnkIdValuesArrays*>(&history), history.step + history.count);
    new (&history.keys[history.count]) UnkMinimapVisitId(key);
    new (&history.values[history.count]) UnkMinimapVisitVector(static_cast<UnkMinimapVisitVector&&>(value));
    ++history.count;
}

// Eases in and out over [0, 1].
static inline f32 EaseInOut_le9336c(f32 t) {
    if (t < 0.5f)
        return (t + t) * t;
    return t * 4.0f + t * -2.0f * t + -1.0f;
}

static inline CGameBBPropID& BuiltPropertyId(UnkPropertyEx<>& property) {
    CGameBBPropID& id = reinterpret_cast<CGameBBPropID&>(property.field_0x10);
    if (id.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&id, reinterpret_cast<GameBBPropDef*>(&property), CStrId::Empty());
    return id;
}

void fn_7100e9336c(UnkMinimapManager_e9336c* self) {
    if (!self->pass.object || !self->map)
        return;
    fn_71001be430(self->pass.object->field_0x130, 0, false);
    fn_71001be430(self->pass.object->field_0x130, 1, false);
    self->pass.layer = self->pass.layer == 0;

    self->pass_items[1].count = 0;
    self->pass_items[0].count = 0;
    UnkMinimapDrawList* lists = g_unk_71729cdaa0.lists;
    lists[0].count = 0;
    lists[1].count = 0;
    lists[2].count = 0;
    lists[3].count = 0;

    UnkMinimapVisits* visits = self->history.Find(self->scenario);
    if (visits != self->history.End())
        visits->Clear();
    else
        AddHistory_le9336c(self->history, self->scenario, UnkMinimapVisitVector(0xf));

    const f32 zoom = self->zoom;
    self->alpha = zoom * (fn_710002fb70(self->timer) ? 0.8f : 0.3f);
    if (self->alpha < 1.0f)
        self->alpha = EaseInOut_le9336c(self->alpha * 0.5f) + 0.5f;
    const f32 alpha = self->alpha;
    self->scale = alpha;
    self->alpha = !(alpha <= 0.5f) ? (!(alpha >= 3.3f) ? alpha : 3.3f) : 0.5f;

    fn_7100e9e164(reinterpret_cast<UnkMinimapManager_le9e164*>(self), Layers(self)->field_0x61e0, 8);
    fn_7100ea1d78(reinterpret_cast<UnkMinimapManager_lea1d78*>(self));
    fn_7100e9e164(reinterpret_cast<UnkMinimapManager_le9e164*>(self), Layers(self)->field_0x6168, 5);
    fn_7100e9e164(reinterpret_cast<UnkMinimapManager_le9e164*>(self), Layers(self)->field_0x6190, 6);
    fn_7100e9e164(reinterpret_cast<UnkMinimapManager_le9e164*>(self), Layers(self)->field_0x61b8, 7);
    fn_7100e9e164(reinterpret_cast<UnkMinimapManager_le9e164*>(self), Layers(self)->field_0x6208, 2);
    fn_7100e9e164(reinterpret_cast<UnkMinimapManager_le9e164*>(self), Layers(self)->field_0x6230, 3);
    fn_7100ea10f0(self);
    fn_7100ea03d0(self);

    if (self->scenario == *fn_7100de9bf8(g_unk_7101d47310)) {
        fn_7100e95f60(self);
        fn_7100e95904(self);
    }

    fn_7100148160(reinterpret_cast<UnkMinimapCamera*>(self->pass.object), self->pass.layer, lists[0], lists[1],
                  lists[2]);
    fn_7100148178(self->pass.object, self->pass.layer, UnkMinimapSpan(lists[3]), true);
    fn_71001be430(self->pass.object->field_0x130, self->pass.layer, true);
    fn_7100149490(self->pass.object, true);

    UnkGameManager* manager = g_unk_7101d47310;
    if (manager->field_0x968.field_0xe8)
        return;
    CGameBBPropID& property = BuiltPropertyId(g_unk_71727ca1d0);
    CBlackboard::CSection* section = fn_71010472e0(&manager->field_0x968, g_unk_71727cc990);
    if (section && !manager->field_0x968.field_0xe8) {
        const UnkTypedValue value = {&g_unk_71727cb7f0, &self->history};
        fn_7100332c80(section, reinterpret_cast<UnkPropertyName*>(&property), &value);
    }
}
