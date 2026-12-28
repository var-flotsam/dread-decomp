// GUI::CGlobalMapComposition's unit (tools/tu_map.py unit 1680): the composition's event handler. When the map is
// shown (event kind 2) the Samus ship marker shows or hides by the profile's "ShowSamusShip" flag, the map is
// refreshed and the composition enters the state of its pending mode.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkUpdatedStateMachine.h"
#include "base/global/CStrId.h"
#include "game/CBlackboard.h"
#include "game/GUI/CDisplayObjectContainer.h"
#include "game/GUI/CGlobalMapComposition.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkItemProperties.h"
#include "game/UnkTU2747.h"
#include "types.h"

using base::global::CStrId;

extern UnkPropertyEx<> g_unk_7172759378;  // "ShowSamusShip"

void fn_7100b26ba8(UnkGlobalMapComposition_b2b868* self);
void fn_7100b27160(UnkGlobalMapComposition_b2b868* self);

// The event the handler is given: its kind and whether it was handled.
struct UnkMapEvent_lb266d4 {
    u8 pad_0x0[0x1a];
    bool handled;  // 0x1a
    u8 pad_0x1b[0x5];
    u64 kind;  // 0x20
};

// An area marker on the map.
struct UnkMapMarker_lb266d4 {
    u8 pad_0x0[0xb5];
    bool selectable;  // 0xb5
};

struct UnkMapArea_lb266d4 {
    u8 pad_0x0[0x50];
    UnkMapMarker_lb266d4* marker;  // 0x50
};

// The areas by name: parallel arrays of areas and their names.
struct UnkMapAreas_lb266d4 {
    UnkMapArea_lb266d4* values;
    CStrId* keys;
    u32 count;

    UnkMapArea_lb266d4* End() { return &values[count]; }
    // The area named `key`, or End().
    UnkMapArea_lb266d4* Find(const CStrId& key) {
        for (u32 i = 0; i < count; ++i)
            if (keys[i].data == key.data)
                return &values[i];
        return End();
    }
    bool Has(const CStrId& key) { return Find(key) != End(); }
    UnkMapArea_lb266d4& At(const CStrId& key) { return *Find(key); }
    // The area named `key`, or null.
    UnkMapArea_lb266d4* Get(CStrId key) { return Has(key) ? &At(key) : nullptr; }
};

static const u32 kLastMapState_lb266d4 = 6;
static const u32 kNoMapState_lb266d4 = 0x7fffffff;

struct UnkMapStates_lb266d4
    : base::UnkUpdatedStateMachine<base::UnkUpdatedState, kLastMapState_lb266d4, kNoMapState_lb266d4> {};

// Asks for state `id`; switches now unless the machine is busy.
static inline void RequestState_lb266d4(UnkMapStates_lb266d4* states, u32 id) {
    const bool idle = !states->busy;
    states->pending = id;
    if (id <= kLastMapState_lb266d4 && idle) {
        states->SwitchState(id);
        states->pending = kNoMapState_lb266d4;
    }
}

struct UnkGlobalMap_lb266d4 {
    UnkGuiDisplayObject base;
    u8 pad_0x198[0x238 - sizeof(UnkGuiDisplayObject)];
    UnkMapStates_lb266d4 states;  // 0x238
    u8 pad_0x2e8[0x588 - 0x238 - sizeof(UnkMapStates_lb266d4)];
    u32 mode;  // 0x588
    u8 pad_0x58c[0x5b0 - 0x58c];
    UnkMapAreas_lb266d4 areas;  // 0x5b0
    u8 pad_0x5c8[0x5d8 - 0x5c8];
    UnkGuiDisplayObject* samus_ship;  // 0x5d8
    u8 pad_0x5e0[0x700 - 0x5e0];
    CStrId transport_area;  // 0x700
    u8 pad_0x708[0x790 - 0x708];
    CStrId teleport_area;  // 0x790
};
static_assert(__builtin_offsetof(UnkGlobalMap_lb266d4, samus_ship) == 0x5d8, "layout");
static_assert(__builtin_offsetof(UnkGlobalMap_lb266d4, teleport_area) == 0x790, "layout");

// Plays an event of a display object's animation (vtable slot 0x1e8).
static inline void PlayEvent(UnkGuiDisplayObject* object, const char* event, bool flag) {
    (*reinterpret_cast<void (***)(UnkGuiDisplayObject*, const char*, bool)>(object))[0x1e8 / 8](object, event, flag);
}

// vtable slot 0x78.
static inline void SetDepth(UnkGuiDisplayObject* object, s32 depth, bool flag) {
    (*reinterpret_cast<void (***)(UnkGuiDisplayObject*, s32, bool)>(object))[0x78 / 8](object, depth, flag);
}

// Reads the flag `def` names in the blackboard section `section` into `out`, when the section exists.
static inline void ReadFlag_lb266d4(CBlackboard* blackboard, const CStrId& section, UnkPropertyEx<>& def, bool* out) {
    CGameBBPropID& qid = ItemQualifiedId(def);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(def), base::global::CStrId::Empty());
    if (CBlackboard::CSection* s = fn_7101047270(blackboard, section))
        fn_710006d11c(s, &qid.id, out);
}

void fn_7100b266d4(UnkGlobalMap_lb266d4* self, UnkMapEvent_lb266d4* event) {
    fn_71011d99e4(&self->base, reinterpret_cast<UnkGuiEvent_b49*>(event));
    if (event->kind != 2)
        return;

    CBlackboard* profile = &g_unk_7101d47310->field_0x968;
    bool show_ship = false;
    ReadFlag_lb266d4(profile, GameManagerIdTable().field_0x1150, g_unk_7172759378, &show_ship);
    if (self->samus_ship) {
        if (show_ship) {
            PlayEvent(self->samus_ship, "SamusShip_OnShow", false);
            SetDepth(self->samus_ship, -50, true);
        } else {
            PlayEvent(self->samus_ship, "SamusShip_OnHide", false);
        }
    }
    fn_7100b26ba8(reinterpret_cast<UnkGlobalMapComposition_b2b868*>(self));
    fn_7100b27160(reinterpret_cast<UnkGlobalMapComposition_b2b868*>(self));

    // Travelling from an area that cannot be selected shows the map in mode 6 instead.
    switch (self->mode) {
        case 3: {
            UnkMapArea_lb266d4* area = self->areas.Get(self->teleport_area);
            self->mode = area->marker->selectable ? 3 : 6;
            break;
        }
        case 2: {
            UnkMapArea_lb266d4* area = self->areas.Get(self->transport_area);
            self->mode = area->marker->selectable ? 2 : 6;
            break;
        }
    }
    RequestState_lb266d4(&self->states, self->mode);
    self->mode = 1;
    fn_71011cd5a0(&self->base);
    event->handled = true;
}
