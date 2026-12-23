// Unit 2566 (minimap manager): restarts the minimap's draw state, records the current scenario in the
// visit history, redraws every layer, hands the lists to the camera and saves the history to the
// blackboard. Names and layouts are placeholders.
#include <new>

#include "base/global/CRntSmallDictionary.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CBlackboard.h"
#include "game/CAbilityShinespark.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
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

// A string id whose destructor decrements and tests in two steps (the original reloads the id
// after the decrement).
struct UnkReleasedStrId_eb1824 {
    StringPoolEntry* data;

    UnkReleasedStrId_eb1824(const UnkReleasedStrId_eb1824& other) : data(other.data) {
        if (&g_string_pool->empty != data)
            ++data->ref_count;
    }
    UnkReleasedStrId_eb1824(UnkReleasedStrId_eb1824&& other) : data(other.data) { other.data = &g_string_pool->empty; }

    ~UnkReleasedStrId_eb1824() {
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

struct UnkIdValues_eb1824 {
    UnkReleasedStrId_eb1824 id;
    u32 field_0x8;
    u32 field_0xc;
};

using UnkMovedIdValuesVector = base::global::CRntVector<UnkIdValues_eb1824>;

using UnkIdValuesArrays = base::global::CRntSmallDictionary<UnkReleasedStrId_eb1824, base::global::CRntVector<UnkIdValues_eb1824>>;

struct UnkMinimapCamera;

struct UnkMinimapSpan : UnkSceneSpan {
    UnkMinimapSpan(const UnkMinimapDrawList& list) : UnkSceneSpan{list.data, list.count} {}
};

void fn_7100148160(UnkMinimapCamera* object, u32 layer, const UnkMinimapSpan& a, const UnkMinimapSpan& b,
                   const UnkMinimapSpan& c);
void fn_7100b48944(UnkIdValuesArrays* self, u32 n);

extern UnkPropertyEx<> g_unk_71727ca1d0;
extern CType g_unk_71727cb7f0;

// The object the minimap draws into and the layer it draws this time.
struct UnkMinimapPass_e9336c {
    UnkSceneObject* object;
    u8 pad_0x8[0x2c];
    u32 layer;  // 0x34
};

struct UnkMinimapLayers_e9336c {
    u8 pad_0x0[0x6168];
    u8 field_0x6168[0x28];
    u8 field_0x6190[0x28];
    u8 field_0x61b8[0x28];
    u8 field_0x61e0[0x28];
    u8 field_0x6208[0x28];
    u8 field_0x6230[0x28];
};

struct UnkMinimapManager_e9336c {
    u8 pad_0x0[0x68];
    UnkMinimapLayers_e9336c* map;  // 0x68
    u8 pad_0x70[0x4c];
    f32 zoom;  // 0xbc
    u8 pad_0xc0[0x50];
    CStrId scenario;  // 0x110
    u8 pad_0x118[0xd63d28];
    u8 timer[0x158];                 // 0xd63e40
    UnkMinimapPass_e9336c pass;      // 0xd63f98
    u8 pad_0xd63fd0[0x2d0];
    UnkIdValuesArrays history;       // 0xd642a0
    u8 pad_0xd642c8[0x50];
    CRntVector<void*> pass_items[2];  // 0xd64318
    u8 pad_0xd64368[0x7c];
    f32 alpha;   // 0xd643e4
    f32 scale;   // 0xd643e8
};
static_assert(__builtin_offsetof(UnkMinimapManager_e9336c, timer) == 0xd63e40, "layout");
static_assert(__builtin_offsetof(UnkMinimapManager_e9336c, pass) == 0xd63f98, "layout");
static_assert(__builtin_offsetof(UnkMinimapManager_e9336c, history) == 0xd642a0, "layout");
static_assert(__builtin_offsetof(UnkMinimapManager_e9336c, pass_items) == 0xd64318, "layout");
static_assert(__builtin_offsetof(UnkMinimapManager_e9336c, alpha) == 0xd643e4, "layout");

void fn_7100e9e164(UnkMinimapManager_e9336c* self, void* layer, u32 kind);
void fn_7100ea1d78(UnkMinimapManager_e9336c* self);
void fn_7100ea10f0(UnkMinimapManager_e9336c* self);
void fn_7100ea03d0(UnkMinimapManager_e9336c* self);
void fn_7100e95f60(UnkMinimapManager_e9336c* self);
void fn_7100e95904(UnkMinimapManager_e9336c* self);

static inline UnkMovedIdValuesVector* FindHistory_le9336c(UnkIdValuesArrays& history, const CStrId& key) {
    for (u64 i = 0; i < history.count; ++i) {
        if (history.keys[i].data == key.data)
            return &history.values[i];
    }
    return &history.values[history.count];
}

static inline void AddHistory_le9336c(UnkIdValuesArrays& history, const CStrId& key, UnkMovedIdValuesVector&& value) {
    if (history.count == history.capacity)
        fn_7100b48944(&history, history.step + history.count);
    new (&history.keys[history.count])
        UnkReleasedStrId_eb1824(reinterpret_cast<const UnkReleasedStrId_eb1824&>(key));
    new (&history.values[history.count]) UnkMovedIdValuesVector(static_cast<UnkMovedIdValuesVector&&>(value));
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

    UnkMovedIdValuesVector* visits = FindHistory_le9336c(self->history, self->scenario);
    if (visits != &self->history.values[self->history.count])
        visits->Clear();
    else
        AddHistory_le9336c(self->history, self->scenario, UnkMovedIdValuesVector(0xf));

    const f32 zoom = self->zoom;
    self->alpha = zoom * (fn_710002fb70(self->timer) ? 0.8f : 0.3f);
    if (self->alpha < 1.0f)
        self->alpha = EaseInOut_le9336c(self->alpha * 0.5f) + 0.5f;
    const f32 alpha = self->alpha;
    self->scale = alpha;
    self->alpha = !(alpha <= 0.5f) ? (!(alpha >= 3.3f) ? alpha : 3.3f) : 0.5f;

    fn_7100e9e164(self, self->map->field_0x61e0, 8);
    fn_7100ea1d78(self);
    fn_7100e9e164(self, self->map->field_0x6168, 5);
    fn_7100e9e164(self, self->map->field_0x6190, 6);
    fn_7100e9e164(self, self->map->field_0x61b8, 7);
    fn_7100e9e164(self, self->map->field_0x6208, 2);
    fn_7100e9e164(self, self->map->field_0x6230, 3);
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
