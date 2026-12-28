// Unit 1102 (CXParasiteAIComponent hint): the component's initialisation. After the behaviour-tree step it
// keeps its character class (+0x10) at +0x146c8 when it is a CCharClassXParasiteAIComponent, clears the table
// of bindings and fills it with one per colour: touch and absorb ids, an effect path and two colours.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/color/CColor4F.h"
#include "base/global/CFilePathStrId.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkBehaviorTree.h"
#include "game/UnkXParasiteAI.h"
#include "reflected/CCharClassXParasiteAIComponent.h"
#include "types.h"

using base::color::CColor4F;
using base::global::CFilePathStrId;
using base::reflection::ReflectedObject;

// What one colour shows.
struct UnkBindingIds_e640c {
    u64 touch_id;
    u64 absorb_id;
};

struct UnkColorBinding_e640c {
    UnkBindingIds_e640c ids;
    CFilePathStrId effect = CFilePathStrId(g_empty_file_path_id);
    CColor4F first{1.0f, 1.0f, 1.0f, 1.0f};
    CColor4F second{1.0f, 1.0f, 1.0f, 1.0f};

    UnkColorBinding_e640c() : ids{u64(-1), u64(-1)} {}
    UnkColorBinding_e640c(const UnkColorBinding_e640c& o)
        : ids(o.ids), effect(o.effect), first(o.first), second(o.second) {}
};

// The table of bindings: values and their keys, grown by `step` entries when full.
struct UnkColorBindings_e640c {
    UnkColorBinding_e640c* values;
    u32* keys;
    u32 count;
    u32 capacity;
    u32 step;
    u8 pad_0x1c[4];
    base::IAllocator* allocator;  // 0x20
};
static_assert(sizeof(UnkColorBindings_e640c) == 0x28, "placeholder layout");

void fn_71006ebca4(UnkColorBindings_e640c* bindings, u32 capacity);

// The parts of the component this function reads.
struct UnkXParasiteInit_e640c {
    u8 pad_0x0[0x10];
    ReflectedObject* char_class;  // 0x10
    u8 pad_0x18[0x146c8 - 0x18];
    ReflectedObject* parasite_class;  // 0x146c8
    u8 pad_0x146d0[0x14768 - 0x146d0];
    UnkColorBindings_e640c bindings;  // 0x14768
};

static void AddBinding(UnkColorBindings_e640c& table, u32 key, const UnkColorBinding_e640c& entry) {
    if (table.count == table.capacity)
        fn_71006ebca4(&table, table.count + table.step);
    table.keys[table.count] = key;
    new (table.values + table.count) UnkColorBinding_e640c(entry);
    ++table.count;
}

bool fn_71006e640c(UnkXParasiteInit_e640c* self, void* arg) {
    u32 result = fn_7100369490(reinterpret_cast<char*>(self), arg);
    ReflectedObject* obj = self->char_class;
    self->parasite_class = obj && fn_710009d50c(obj->refl_GetDynamicClass(), CCharClassXParasiteAIComponent::refl_GetClass())
                               ? obj
                               : nullptr;

    UnkColorBindings_e640c& table = self->bindings;
    if (table.values && table.count) {
        for (u32 i = 0; i < table.count; ++i)
            table.values[i].effect.~CFilePathStrId();
    }
    table.count = 0;

    UnkColorBinding_e640c entry;
    entry.ids.touch_id = StringCrc64("ontouchsamus_green", 18);
    entry.ids.absorb_id = StringCrc64("onabsorbxparasite_green", 23);
    entry.effect = CFilePathStrId("actors/characters/xparasite/fx/xparasite_trail_green.bcptl", true);
    entry.first = CColor4F(0.03f, 0.3f, 0.01f, 1.0f);
    entry.second = CColor4F(0.05f, 0.08f, 0.02f, 1.0f);
    AddBinding(table, 1, entry);

    entry.ids.touch_id = StringCrc64("ontouchsamus_yellow", 19);
    entry.ids.absorb_id = StringCrc64("onabsorbxparasite_yellow", 24);
    entry.effect = CFilePathStrId("actors/characters/xparasite/fx/xparasite_trail_yellow.bcptl", true);
    entry.first = CColor4F(0.5f, 0.5f, 0.005f, 1.0f);
    entry.second = CColor4F(0.07f, 0.05f, 0.0f, 1.0f);
    AddBinding(table, 0, entry);

    entry.ids.touch_id = StringCrc64("ontouchsamus_orange", 19);
    entry.ids.absorb_id = StringCrc64("onabsorbxparasite_orange", 24);
    entry.effect = CFilePathStrId("actors/characters/xparasite/fx/xparasite_trail_orange.bcptl", true);
    entry.first = CColor4F(1.0f, 0.1f, 0.01f, 1.0f);
    entry.second = CColor4F(0.05f, 0.01f, 0.0f, 1.0f);
    AddBinding(table, 3, entry);

    entry.ids.touch_id = StringCrc64("ontouchsamus_red", 16);
    entry.ids.absorb_id = StringCrc64("onabsorbxparasite_red", 21);
    entry.effect = CFilePathStrId("actors/characters/xparasite/fx/xparasite_trail_red.bcptl", true);
    entry.first = CColor4F(1.0f, 0.01f, 0.005f, 1.0f);
    entry.second = CColor4F(0.1f, 0.01f, 0.01f, 1.0f);
    AddBinding(table, 2, entry);

    entry.ids.touch_id = StringCrc64("ontouchsamus_green", 18);
    entry.ids.absorb_id = StringCrc64("onabsorbbigx_green", 18);
    AddBinding(table, 4, entry);

    return result & 1;
}
