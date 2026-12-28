// GUI::CGlobalMapComposition's unit (tools/tu_map.py unit 1680): shows the transport between the selected
// area and the hovered scenario's map: plays their animations and sounds, watches both animations, labels
// the root with "<area>_<current>-<map>" and, for the sky base, centres the root. Then the open step once the
// timer runs out (the map shown, or the state machine's next state), the room's area timer, and the start of a
// travel between two transports: shows both, plays their animations and sound, draws the line between them. The four
// share the file with the map name's lookup, which their matches need to see.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/DeferredSet.h"
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CRntString.h"
#include "base/global/CRntStringAssign.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/CVectorOps.h"
#include "base/math/UnkOneVector3.h"
#include "base/math/UnkSegment2D.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/snd/SoundHandle.h"
#include "base/UnkCountedArray.h"
#include "game/GUI/CAmiiboComposition.h"
#include "game/GUI/CGlobalMapComposition.h"
#include "game/sound/SGUISoundEventsSelector.h"
#include "game/UnkGameManager.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiPos.h"
#include "game/UnkMapNameId.h"
#include "game/UnkRenderManager.h"
#include "game/UnkTU2564.h"
#include "game/UnkTU2566.h"
#include "game/UnkTU2567.h"
#include "game/UnkTU2747.h"
#include "game/UnkTU2755.h"
#include "game/UnkTU57.h"
#include "reflected/CMinimapManager/CTunableMinimapManager.h"
#include "types.h"

using base::global::CRntSmallDictionary;
using base::global::CRntString;
using base::global::CStrId;
using base::global::StringPoolEntry;
using base::math::CVector3D;

struct UnkStateKey;
struct UnkEnumType;
extern UnkEnumType g_unk_71729f0238;
extern UnkEnumType g_unk_71729f0250;  // the travel sound's event
__attribute__((visibility("hidden"))) extern const f32 g_unk_7172762e5c[2];

struct UnkGlobalMapComposition_b2b868;
void fn_7100e9867c(void* world, const CStrId& area);

UnkMapNameId CGlobalMapComposition_GetMapNameIdForId(const CStrId& scenario) {
    UnkMapNameId result;
    const char* name;
    if (scenario.data == g_unk_71727c7fe8.data)
        name = "MAP_CAV";
    else if (scenario.data == g_unk_71727c7ff0.data)
        name = "MAP_MAG";
    else if (scenario.data == g_unk_71727c7ff8.data)
        name = "MAP_LAB";
    else if (scenario.data == g_unk_71727c8000.data)
        name = "MAP_AQUA";
    else if (scenario.data == g_unk_71727c8008.data)
        name = "MAP_FOR";
    else if (scenario.data == g_unk_71727c8010.data)
        name = "MAP_QUAR";
    else if (scenario.data == g_unk_71727c8018.data)
        name = "MAP_SANC";
    else if (scenario.data == g_unk_71727c8020.data)
        name = "MAP_SHIP";
    else if (scenario.data == g_unk_71727c8028.data)
        name = "MAP_SKYB";
    else
        return result;
    result = CStrId(name, true);
    return result;
}

// An anchor point as the point fn_71011cf0a8 takes.
static inline const UnkVec2Result& AsPoint(const UnkGuiPos& pos) {
    return reinterpret_cast<const UnkVec2Result&>(pos);
}

// What a widget's animation getter returns: the listeners of the animation at +0x98.
struct UnkMapAnimation {
    u8 pad_0x0[0x98];
    base::DeferredSet<void> listeners;  // 0x98
};

// A display object as this file uses it: its animation calls and its name.
struct UnkMapWidget_lb28144 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60();
    virtual void vf_0x68();
    virtual void vf_0x70();
    virtual void vf_0x78();
    virtual void vf_0x80();
    virtual void vf_0x88();
    virtual void vf_0x90();
    virtual void vf_0x98();
    virtual void vf_0xa0();
    virtual void vf_0xa8();
    virtual void vf_0xb0();
    virtual void vf_0xb8();
    virtual void vf_0xc0();
    virtual void vf_0xc8();
    virtual void vf_0xd0();
    virtual void vf_0xd8();
    virtual void vf_0xe0();
    virtual void vf_0xe8();
    virtual void vf_0xf0();
    virtual void vf_0xf8();
    virtual void vf_0x100();
    virtual void vf_0x108();
    virtual void vf_0x110();
    virtual void vf_0x118();
    virtual void vf_0x120();
    virtual void vf_0x128();
    virtual void vf_0x130();
    virtual void vf_0x138();
    virtual void vf_0x140();
    virtual void vf_0x148();
    virtual void vf_0x150();
    virtual void vf_0x158();
    virtual void vf_0x160();
    virtual void vf_0x168();
    virtual void vf_0x170();
    virtual void vf_0x178();
    virtual void vf_0x180();
    virtual void vf_0x188();
    virtual void vf_0x190();
    virtual void vf_0x198();
    virtual void vf_0x1a0();
    virtual void vf_0x1a8();
    virtual void vf_0x1b0();
    virtual void vf_0x1b8();
    virtual void vf_0x1c0();
    virtual void vf_0x1c8();
    virtual void vf_0x1d0();
    virtual void vf_0x1d8();
    virtual void vf_0x1e0();
    virtual void PlayAnimation(const char* name, bool loop);  // vf_0x1e8
    virtual void vf_0x1f0();
    virtual UnkMapAnimation* Animation();  // vf_0x1f8

    u8 pad_0x8[0x70];
    u8 anchor[0x8];  // 0x78: the anchor state fn_71011f6240 reads
    u8 pad_0x80[0xb0];
    CStrId name;  // 0x130
};
static_assert(__builtin_offsetof(UnkMapWidget_lb28144, name) == 0x130, "UnkMapWidget_lb28144 layout");

static inline UnkMapWidget_lb28144* Widget(UnkGuiDisplayObject* object) {
    return reinterpret_cast<UnkMapWidget_lb28144*>(object);
}

static inline UnkGuiItemState* Anchor(UnkGuiDisplayObject* object) {
    return reinterpret_cast<UnkGuiItemState*>(Widget(object)->anchor);
}

// A registration in a deferred set: the set, removed from it by the entry's address.
struct UnkMapListener {
    base::DeferredSet<void>* set;
    u8 pad_0x8[0x10];

    // Moves the registration to the animation's listeners.
    void Listen(UnkMapAnimation* animation) {
        if (set) {
            fn_71004f3ea4(set, this);
            set = nullptr;
        }
        set = &animation->listeners;
        fn_71004f3cf0(set, this);
    }
};

// A string with 0x100 bytes of inline storage, built from part of an id's text.
struct UnkMapLabel {
    u8 str[0x30];
    void** storage_vtable;  // 0x30
    u8 buffer[0x100];
    u64 field_0x138;
    u32 field_0x140;

    CRntString* Str() { return reinterpret_cast<CRntString*>(str); }
    // The id's text past its first `skip` characters (a prefix such as "#" or "MAP_").
    UnkMapLabel(const CStrId& id, u32 skip) {
        ++id.data->reads;
        const CRntString& text = id.data->String();
        u32 length = text.length - skip;
        const char* start = text.data + skip;
        CRntString_InitWithAllocator(Str(), reinterpret_cast<base::IAllocator*>(&storage_vtable));
        storage_vtable = g_inline_string_256_allocator_vtable + 2;
        field_0x138 = 0;
        field_0x140 = 0;
        CRntString_AssignPrefix(Str(), start, length);
    }
    ~UnkMapLabel() {
        CRntString_Clear(Str());
        CRntString_Destroy(Str());
    }
};
static_assert(sizeof(UnkMapLabel) == 0x148, "UnkMapLabel layout");

struct UnkGlobalMapView_b28144 {
    u8 pad_0x0[0x594];
    s32 transport_state;  // 0x594
    f32 transport_timer;  // 0x598
    u8 pad_0x59c[0x5e0 - 0x59c];
    UnkGuiDisplayObjectContainer* root;  // 0x5e0
    UnkMapWidget_lb28144* current;         // 0x5e8
    u8 pad_0x5f0[0x8];
    UnkGuiDisplayObject* frame;    // 0x5f8
    u8 pad_0x600[0x6f8 - 0x600];
    CStrId selected_area;  // 0x6f8
    CStrId hovered;        // 0x700
    u8 pad_0x708[0x8];
    base::snd::SoundHandle open_sound;   // 0x710
    base::snd::SoundHandle close_sound;  // 0x720
    u8 pad_0x730[0x10];
    UnkMapListener listener_a;  // 0x740
    UnkMapListener listener_b;  // 0x758
};
static_assert(__builtin_offsetof(UnkGlobalMapView_b28144, root) == 0x5e0, "layout");
static_assert(__builtin_offsetof(UnkGlobalMapView_b28144, selected_area) == 0x6f8, "layout");
static_assert(__builtin_offsetof(UnkGlobalMapView_b28144, listener_b) == 0x758, "layout");

// `object` if it is a display-object container, else null.
static inline UnkGuiDisplayObjectContainer* TransportContainer(UnkGuiDisplayObject* object) {
    if (!object)
        return nullptr;
    return fn_710009d50c(object->GetClass(), fn_71011d7b84()) ? static_cast<UnkGuiDisplayObjectContainer*>(object)
                                                              : nullptr;
}

void fn_7100b28144(UnkGlobalMapView_b28144* self) {
    UnkGuiDisplayObjectContainer* area =
        TransportContainer(fn_71011d98ec(self->root, self->selected_area.data->Key()));
    UnkGuiDisplayObjectContainer* map =
        TransportContainer(fn_71011d98ec(self->root, CGlobalMapComposition_GetMapNameIdForId(self->hovered).data->Key()));
    if (!area || !map)
        return;

    fn_71011cdc30(area, true);
    fn_71011cdc30(map, true);
    Widget(map)->PlayAnimation("Transport_Destination", false);
    self->open_sound = fn_7100fc9d78(g_unk_717275c380, reinterpret_cast<UnkStateKey*>(&g_unk_71729f0248), self);
    UnkMapWidget_lb28144* destination = Widget(fn_71011d98ec(map, 0x14b4b26c34e9a94bull));
    self->listener_a.Listen(destination->Animation());

    UnkMapLabel label(self->selected_area, 2);
    CRntString_AppendCString(label.Str(), "_");
    {
        UnkMapLabel part(self->current->name, 4);
        CRntString_Append(label.Str(), part.Str());
    }
    CRntString_AppendCString(label.Str(), "-");
    {
        UnkMapLabel part(Widget(map)->name, 4);
        CRntString_Append(label.Str(), part.Str());
    }
    Widget(self->root)->PlayAnimation(label.Str()->data, false);
    self->close_sound = fn_7100fc9d78(g_unk_717275c380, reinterpret_cast<UnkStateKey*>(&g_unk_71729f0240), self);
    UnkMapWidget_lb28144* departure = Widget(fn_71011d98ec(area, 0x395e044e2bfbf935ull));
    self->listener_b.Listen(departure->Animation());

    UnkMapWidget_lb28144* sky_base = nullptr;
    if (self->current->name == CStrId("MAP_SKYB", true))
        sky_base = self->current;
    else if (Widget(map)->name == CStrId("MAP_SKYB", true))
        sky_base = Widget(map);
    if (sky_base) {
        UnkVec2Result size = fn_71011cf0a8(self->root, AsPoint(fn_71011f6240(Anchor(self->frame), 1, 1)));
        f32 dx = 0.5f - size.x;
        f32 dy = 0.5f - size.y;
        UnkGuiDisplayObject* root = self->root;
        base::math::CVector2D position;
        UnkGuiPos origin = fn_71011f6240(Anchor(root), 0, 0);
        position.x = dx + origin.x;
        position.y = dy + origin.y;
        fn_71011cde64(root, &position, 0, 0);
        fn_71011cd5a0(self->root);
    }
    self->transport_state = 1;
    self->transport_timer = 2.0f;
}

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
        UnkGuiDisplayObjectContainer* area = TransportContainer(fn_71011d98ec(self->root, self->area_name.data->Key()));
        UnkGuiDisplayObjectContainer* map =
            self->scenario.data != &g_string_pool->empty
                ? TransportContainer(fn_71011d98ec(
                      self->root, CGlobalMapComposition_GetMapNameIdForId(self->scenario).data->Key()))
                : TransportContainer(fn_71011d98ec(
                      self->root, CGlobalMapComposition_GetMapNameIdForId(self->next_scenario).data->Key()));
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

// What the attached object is told: a value and a zero word (as CGlobalMapComposition_TravelLine_lb2788c.cpp has it).
struct UnkTravelPair_lb2788c {
    u32 first;
    u32 second;
};
void fn_71011f9254(UnkGuiDisplayObject* self, const UnkTravelPair_lb2788c& value);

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
        fn_71011f9254(self->object, UnkTravelPair_lb2788c{self->object_value, 0});
        fn_71011cd5a0(self->object);
    }
}

// The start of a travel between two transports: shows both on the map and plays their animations and the open sound,
// then draws the travel line between them in the colour their kind has and restarts both markers.
struct UnkGlobalMapTravel_lb2788c;
void fn_7100b2788c(UnkGlobalMapTravel_lb2788c* self, const UnkVec2Result& from, const UnkVec2Result& to,
                   const CVector3D* color);  // Draws the travel line.
UnkMapNameId fn_7100b23090(const CStrId& transport);  // The teleporter actor of a transport.
void fn_7100b2b538(char* p0, u32 p1);                 // Reserves an area list.
s32 fn_7100e68e38(const CStrId* id);                  // The kind of a teleporter.
f32 fn_71011cdf7c(char* p0);                          // The y of a display object's centre.

// The transport colours, by the kind of their teleporters (CMinimapManager's vColor* tunables).
enum UnkTransportColor_lb28b44 : u32 {
    kBlue,
    kDarkBlue,
    kGreen,
    kOrange,
    kPink,
    kPurple,
    kRed,
    kYellow,
};

// What a widget's animation getter returns: the listeners of the animation at +0x98.
struct UnkMapAnimation_lb28b44 {
    u8 pad_0x0[0x98];
    base::DeferredSet<void> listeners;  // 0x98
};

// Calls of a display object that its placeholder class does not list, by vtable slot.
static inline void PlayAnimation(UnkGuiDisplayObject* object, const char* name, bool loop) {
    (*reinterpret_cast<void (***)(UnkGuiDisplayObject*, const char*, bool)>(object))[0x1e8 / 8](object, name, loop);
}
static inline UnkMapAnimation_lb28b44* AnimationOf(UnkGuiDisplayObject* object) {
    return (*reinterpret_cast<UnkMapAnimation_lb28b44* (***)(UnkGuiDisplayObject*)>(object))[0x1f8 / 8](object);
}
static inline void Restart(UnkGuiDisplayObject* object, f32 time, bool flag) {
    (*reinterpret_cast<void (***)(UnkGuiDisplayObject*, f32, bool)>(object))[0x70 / 8](object, time, flag);
}

// A transport on the map: its id and the two objects that show it.
struct UnkMapTransport_lb28b44 {
    CStrId id;
    UnkGuiDisplayObject* view;
    UnkGuiDisplayObject* field_0x10;

    UnkMapTransport_lb28b44() : id("", true), view(nullptr), field_0x10(nullptr) {}
};
static_assert(sizeof(UnkMapTransport_lb28b44) == 0x18, "UnkMapTransport_lb28b44 size");

// An array of transports laid out as base::global::CRntVector, its reserve out of line.
struct UnkMapTransports_lb28b44 {
    UnkMapTransport_lb28b44* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool grow_on_access;
    u32 flags;
    base::IAllocator* allocator;

    void Reserve(u32 n) { fn_7100b2b538(reinterpret_cast<char*>(this), n); }

    // The transport at `index`, growing the list to hold it (CRntVector::GrowAt).
    UnkMapTransport_lb28b44& GrowAt(u32 index) {
        if (grow_on_access && count <= index) {
            u32 grown = capacity;
            if (grown <= index && step != 0)
                grown = (index / step + 1) * step;
            Reserve(grown);
            u32 n = index + 1;
            Reserve(n);
            for (u32 i = count; i < n; ++i)
                new (&data[i]) UnkMapTransport_lb28b44();
            count = n;
        }
        return data[index];
    }
};
static_assert(sizeof(UnkMapTransports_lb28b44) == 0x28, "UnkMapTransports_lb28b44 size");

// A region: its transports, its connections and its marker on the map.
struct UnkMapRegion_lb28b44 {
    UnkMapTransports_lb28b44 transports;  // 0x0
    u8 connections[0x28];                 // 0x28
    UnkGuiDisplayObjectContainer* marker; // 0x50
};
static_assert(sizeof(UnkMapRegion_lb28b44) == 0x58, "UnkMapRegion_lb28b44 size");

// A registration in a deferred set: the set, removed from it by the entry's address.
struct UnkMapListener_lb28b44 {
    base::DeferredSet<void>* set;
    u8 pad_0x8[0x10];

    // Moves the registration to the animation's listeners.
    void Listen(UnkMapAnimation_lb28b44* animation) {
        if (set) {
            fn_71004f3ea4(set, this);
            set = nullptr;
        }
        set = &animation->listeners;
        fn_71004f3cf0(set, this);
    }
};

using UnkMapRegions_lb28b44 = CRntSmallDictionary<CStrId, UnkMapRegion_lb28b44>;

// Whether the regions have this key.
static inline bool Contains(UnkMapRegions_lb28b44& regions, const CStrId& key) {
    return regions.Find(key) != regions.End();
}

struct UnkMapComposition_lb28b44 {
    u8 pad_0x0[0x5b0];
    UnkMapRegions_lb28b44 regions;  // 0x5b0
    u8 pad_0x5d8[0x8];
    UnkGuiDisplayObjectContainer* root;  // 0x5e0
    u8 pad_0x5e8[0x618 - 0x5e8];
    s32 from_index;  // 0x618
    s32 to_index;    // 0x61c
    u8 pad_0x620[0x710 - 0x620];
    base::snd::SoundHandle open_sound;    // 0x710
    base::snd::SoundHandle close_sound;   // 0x720
    base::snd::SoundHandle travel_sound;  // 0x730
    UnkMapListener_lb28b44 listener_a;    // 0x740
    u8 pad_0x758[0x780 - 0x758];
    CStrId from_scenario;    // 0x780
    CStrId from_teleporter;  // 0x788
    CStrId to_scenario;      // 0x790
    CStrId to_teleporter;    // 0x798
    f32 travel_timer;        // 0x7a0

    // The region with this key, or null.
    UnkMapRegion_lb28b44* Region(CStrId key) {
        if (!Contains(regions, key))
            return nullptr;
        return regions.Find(key);
    }
};
static_assert(__builtin_offsetof(UnkMapComposition_lb28b44, root) == 0x5e0, "UnkMapComposition_lb28b44 layout");
static_assert(__builtin_offsetof(UnkMapComposition_lb28b44, listener_a) == 0x740, "UnkMapComposition_lb28b44 layout");
static_assert(__builtin_offsetof(UnkMapComposition_lb28b44, travel_timer) == 0x7a0, "UnkMapComposition_lb28b44 layout");

// The text of a string id, as a string of its own.
struct UnkMapIdText_lb28b44 {
    u64 field_0x0[6];

    explicit UnkMapIdText_lb28b44(const CStrId& id) {
        CRntString_ConstructFromStrId(Str(), reinterpret_cast<const UnkPooledStrId*>(&id));
    }
    ~UnkMapIdText_lb28b44() { CRntString_Destroy(Str()); }

    CRntString* Str() { return reinterpret_cast<CRntString*>(this); }
    const char* Text() { return Str()->data ? Str()->data : g_empty_text; }
};
static_assert(sizeof(UnkMapIdText_lb28b44) == sizeof(CRntString), "UnkMapIdText_lb28b44 size");

// The x of a display object's centre.
static inline f32 CenterX(UnkGuiDisplayObject* object) {
    return fn_71011f6240(&object->field_0x78, 1, object->field_0x78.anchor.vertical).x;
}

// Where the transport's centre is on the screen.
static inline UnkVec2Result CenterOf(const UnkMapTransport_lb28b44& transport) {
    f32 x = CenterX(transport.view);
    UnkVec2Result center(x, fn_71011cdf7c(reinterpret_cast<char*>(transport.view)));
    return fn_71011cf0a8(transport.view->field_0x120, center);
}

static inline CVector3D TransportColor(u32 kind) {
    const auto& tunable = reinterpret_cast<const CMinimapManager::CTunableMinimapManager&>(g_tunable_minimap_manager);
    switch (kind) {
    case kBlue:
        return tunable.vColorBLUE;
    case kDarkBlue:
        return tunable.vColorDARKBLUE;
    case kGreen:
        return tunable.vColorGREEN;
    case kOrange:
        return tunable.vColorORANGE;
    case kPink:
        return tunable.vColorPINK;
    case kPurple:
        return tunable.vColorPURPLE;
    case kRed:
        return tunable.vColorRED;
    case kYellow:
        return tunable.vColorYELLOW;
    default:
        return CVector3D{1.0f, 1.0f, 1.0f};
    }
}

void fn_7100b28b44(UnkMapComposition_lb28b44* self) {
    UnkGuiDisplayObject* from_map =
        fn_71011d98ec(self->root, CGlobalMapComposition_GetMapNameIdForId(self->from_scenario).data->Key());
    UnkGuiDisplayObject* to_map =
        fn_71011d98ec(self->root, CGlobalMapComposition_GetMapNameIdForId(self->to_scenario).data->Key());
    if (!from_map || !to_map)
        return;
    self->travel_timer = 3.7f;

    UnkVec2Result from(0.0f, 0.0f);
    UnkVec2Result to(0.0f, 0.0f);
    s32 from_kind = 0x7fffffff;
    s32 to_kind = 0x7fffffff;

    UnkMapRegion_lb28b44* from_region = self->Region(self->from_scenario);
    for (u64 i = 0; i < from_region->transports.count; ++i) {
        UnkMapTransport_lb28b44& transport = from_region->transports.data[i];
        UnkMapNameId teleporter = fn_7100b23090(transport.id);
        if (teleporter.data == self->from_teleporter.data) {
            fn_71011cdc30(transport.view, true);
            fn_71011cdc30(transport.field_0x10, true);
            fn_71011cdc30(from_map, true);
            UnkMapIdText_lb28b44 name(transport.id);
            CRntString_AppendCString(name.Str(), "_Current");
            PlayAnimation(from_map, name.Text(), false);
            self->from_index = (s32)i;
            const UnkVec2Result& center = CenterOf(transport);
            from.x = center.x;
            from.y = center.y;
            from_kind = fn_7100e68e38(reinterpret_cast<const CStrId*>(&teleporter));
            break;
        }
    }

    UnkMapRegion_lb28b44* to_region = self->Region(self->to_scenario);
    for (u64 i = 0; i < to_region->transports.count; ++i) {
        UnkMapTransport_lb28b44& transport = to_region->transports.data[i];
        UnkMapNameId teleporter = fn_7100b23090(transport.id);
        if (teleporter.data == self->to_teleporter.data) {
            fn_71011cdc30(transport.view, true);
            fn_71011cdc30(transport.field_0x10, true);
            fn_71011cdc30(to_map, true);
            PlayAnimation(to_map, "Transport_Destination", false);
            UnkMapIdText_lb28b44 name(transport.id);
            CRntString_AppendCString(name.Str(), "_Selected");
            PlayAnimation(to_map, name.Text(), false);
            self->open_sound =
                fn_7100fc9d78(g_unk_717275c380, reinterpret_cast<UnkStateKey*>(&g_unk_71729f0248), self);
            self->listener_a.Listen(AnimationOf(fn_71011d98ec(to_region->marker, 0x14b4b26c34e9a94bull)));
            self->to_index = (s32)i;
            const UnkVec2Result& center = CenterOf(transport);
            to.x = center.x;
            to.y = center.y;
            to_kind = fn_7100e68e38(reinterpret_cast<const CStrId*>(&teleporter));
            break;
        }
    }
    if (self->from_index == -1 || self->to_index == -1)
        return;

    CVector3D color = from_kind == to_kind ? TransportColor(from_kind) : CVector3D{1.0f, 1.0f, 1.0f};
    color = color * 0.9f + g_vector3d_one * 0.1f;
    fn_7100b2788c(reinterpret_cast<UnkGlobalMapTravel_lb2788c*>(self), from, to, &color);
    self->travel_sound = fn_7100fc9d78(g_unk_717275c380, reinterpret_cast<UnkStateKey*>(&g_unk_71729f0250), self);
    Restart(from_region->transports.GrowAt(self->from_index).view, -1000.0f, true);
    Restart(to_region->transports.GrowAt(self->to_index).view, -1000.0f, true);
}
