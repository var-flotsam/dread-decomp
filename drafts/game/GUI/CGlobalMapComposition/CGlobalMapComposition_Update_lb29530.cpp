// GUI::CGlobalMapComposition's unit (tools/tu_map.py unit 1680): counts the map's area timer down, marks the
// room's map area once the current area differs, hands the current area to the world when the timer runs
// out, and steps the transition of the attached object. Names and layouts are placeholders.
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/GUI/CGlobalMapComposition.h"
#include "game/UnkGameManager.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkMapNameId.h"
#include "game/UnkTU2567.h"
#include "game/UnkTU2747.h"
#include "types.h"

using base::global::CStrId;

struct UnkGlobalMapComposition_b2b868;

UnkMapNameId CGlobalMapComposition_GetMapNameIdForId(const CStrId& scenario);
void fn_7100e9867c(void* world, const CStrId& area);

// What the attached object is told: a value and a zero word.
struct UnkMapObjectState_lb29530 {
    u32 value;
    u32 field_0x4;
};
void fn_71011f9254(UnkGuiDisplayObject* object, const UnkMapObjectState_lb29530* state);

struct UnkMapArea_lb29530 {
    u8 pad_0x0[0x290];
    CStrId name;  // 0x290
};

struct UnkMapTransition_lb29530 {
    u8 pad_0x0[0xd0];
};

struct UnkMapComposition_lb29530 {
    UnkGuiDisplayObject base;
    u8 pad_0x198[0x5e0 - sizeof(UnkGuiDisplayObject)];
    UnkGuiDisplayObject* areas;  // 0x5e0
    UnkMapArea_lb29530* area;    // 0x5e8
    u8 pad_0x5f0[0x20];
    UnkGuiDisplayObject* object;          // 0x610
    u8 pad_0x618[0x8];
    UnkMapTransition_lb29530 transition;  // 0x620
    u32 object_value;                     // 0x6f0
    u8 pad_0x6f4[0x9c];
    CStrId room;  // 0x790
    u8 pad_0x798[0x8];
    f32 timer;  // 0x7a0
};
static_assert(__builtin_offsetof(UnkMapComposition_lb29530, object) == 0x610, "layout");
static_assert(__builtin_offsetof(UnkMapComposition_lb29530, object_value) == 0x6f0, "layout");
static_assert(__builtin_offsetof(UnkMapComposition_lb29530, timer) == 0x7a0, "layout");

// `object` if its class derives from the one `GetClass` returns, else null.
template <const base::reflection::CClass* (*GetClass)()>
static inline UnkGuiDisplayObject* CastTo(UnkGuiDisplayObject* object) {
    if (!object)
        return nullptr;
    const base::reflection::CClass* type = object->GetClass();
    return fn_710009d50c(type, GetClass()) ? object : nullptr;
}

// `object` if it is a map area, else null.
static inline UnkGuiDisplayObject* AsMapArea(UnkGuiDisplayObject* object) {
    return CastTo<fn_7100b21170>(object);
}

static inline CStrId AreaName(UnkMapComposition_lb29530* self) {
    if (self->area)
        return self->area->name;
    return CStrId::Empty();
}

void fn_7100b29530(UnkMapComposition_lb29530* self, f32 dt) {
    self->timer -= dt;
    if (self->timer <= 3.0f && !(self->room == CStrId(self->area->name))) {
        UnkGuiDisplayObject* areas = self->areas;
        UnkMapNameId map = CGlobalMapComposition_GetMapNameIdForId(self->room);
        fn_7100b26470(reinterpret_cast<UnkGlobalMapComposition_b2b868*>(self),
                      AsMapArea(fn_71011d98ec(static_cast<UnkGuiDisplayObjectContainer*>(areas), map.data->Key())), false);
    } else if (self->timer <= 0.0f) {
        fn_7100e9867c(g_unk_7101d47310->field_0x2228, AreaName(self));
        fn_71011cdce8(&self->base, false);
    }
    if (self->object) {
        fn_7100eb7470(&self->transition, dt);
        UnkMapObjectState_lb29530 state = {self->object_value, 0};
        fn_71011f9254(self->object, &state);
        fn_71011cd5a0(self->object);
    }
}
