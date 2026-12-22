// GUI::CGlobalMapComposition's unit (tools/tu_map.py unit 1680): counts the composition's timer down and,
// when it runs out, opens the map (sound, show the area and map containers) or requests the next state of
// its state machine. Names and layouts are placeholders.
#include "base/UnkCountedArray.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/GUI/CAmiiboComposition.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkMapNameId.h"
#include "game/UnkRenderManager.h"
#include "game/sound/SGUISoundEventsSelector.h"
#include "types.h"

using base::global::CStrId;

struct UnkStateKey;
struct UnkEnumType;
extern UnkEnumType g_unk_71729f0238;
__attribute__((visibility("hidden"))) extern const f32 g_unk_7172762e5c[2];

UnkMapNameId CGlobalMapComposition_GetMapNameIdForId(const CStrId& scenario);

struct UnkMapState_b27e10 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void Enter(s32 previous);
    virtual void Leave(s32 next);
    u64 field_0x8;
    s32 id;  // 0x10
};

struct UnkMapStateMachine_b27e10 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void OnEntered(UnkMapState_b27e10* previous, UnkMapState_b27e10* next);
    virtual void OnLeft(UnkMapState_b27e10* current, UnkMapState_b27e10* next);

    u64 field_0x8;
    UnkMapState_b27e10* current;                            // 0x10
    UnkMapState_b27e10* previous;                           // 0x18
    base::UnkCountedArray<UnkMapState_b27e10*, 16> states;  // 0x20
    s32 pending;                                            // 0xa4
    bool busy;                                              // 0xa8

    // Moves to state `id` unless a switch is under way.
    void Request(s32 id) {
        pending = id;
        if (busy)
            return;
        if (!current || current->id != id) {
            UnkMapState_b27e10* next = base::FindState(states, id);
            if (next) {
                if (current) {
                    current->Leave(id);
                    OnLeft(current, next);
                }
                previous = current;
                current = next;
                next->Enter(previous ? previous->id : 0x7fffffff);
                OnEntered(previous, next);
            }
        }
        pending = 0x7fffffff;
    }
};

struct UnkGlobalMapView_b27e10 {
    u8 pad_0x0[0x238];
    UnkMapStateMachine_b27e10 machine;  // 0x238
    u8 pad_0x2e8[0x58c - 0x2e8];
    s32 state;  // 0x58c
    f32 timer;  // 0x590
    u8 pad_0x594[0x5e0 - 0x594];
    UnkGuiDisplayObjectContainer* root;  // 0x5e0
    u8 pad_0x5e8[0x6f8 - 0x5e8];
    CStrId area_name;  // 0x6f8
    CStrId scenario;   // 0x700
    u8 pad_0x708[0x790 - 0x708];
    CStrId next_scenario;  // 0x790
};
static_assert(__builtin_offsetof(UnkGlobalMapView_b27e10, state) == 0x58c, "layout");
static_assert(__builtin_offsetof(UnkGlobalMapView_b27e10, root) == 0x5e0, "layout");
static_assert(__builtin_offsetof(UnkGlobalMapView_b27e10, next_scenario) == 0x790, "layout");

// `object` if it is a display-object container, else null.
static inline UnkGuiDisplayObject* OpenContainer(UnkGuiDisplayObject* object) {
    if (!object)
        return nullptr;
    return fn_710009d50c(object->GetClass(), fn_71011d7b84()) ? object : nullptr;
}

// The container of a scenario's map.
static inline UnkGuiDisplayObject* OpenMapContainer(UnkGuiDisplayObjectContainer* root, const CStrId& scenario) {
    return OpenContainer(
        fn_71011d98ec(root, CGlobalMapComposition_GetMapNameIdForId(scenario).data->Key()));
}

void fn_7100b27e10(UnkGlobalMapView_b27e10* self, f32 dt) {
    bool elapsed = false;
    if (self->timer > 0.0f) {
        self->timer -= dt;
        elapsed = self->timer <= 0.0f;
    }
    switch (self->state) {
    case 1: {
        if (!elapsed)
            break;
        fn_7100219294(g_unk_7101d47300, 0xe936254db735c615ull, g_unk_7172762e5c, 2);
        fn_7100fc9d78(g_unk_717275c380, reinterpret_cast<UnkStateKey*>(&g_unk_71729f0238), self);
        UnkGuiDisplayObject* area = OpenContainer(fn_71011d98ec(self->root, self->area_name.data->Key()));
        UnkGuiDisplayObject* map;
        if (self->scenario.data != &g_string_pool->empty)
            map = OpenMapContainer(self->root, self->scenario);
        else
            map = OpenMapContainer(self->root, self->next_scenario);
        if (area)
            fn_71011cdc30(area, true);
        if (map)
            fn_71011cdc30(map, true);
        self->state = 2;
        self->timer = 1.5f;
        break;
    }
    case 2:
        if (elapsed)
            self->machine.Request(self->next_scenario.data != &g_string_pool->empty ? 3 : 2);
        break;
    }
}
