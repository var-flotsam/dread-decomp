// CWaterTriggerChangeComponent's unit (unit 1579): resolves the two pools of a water change (their components,
// collision polygons and current levels) and restores each surface's depth, height and corner vertices from the
// scenario's blackboard, or works them out from the polygon and stores them.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/Vector3.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/spatial/CPolygonCollection2D.h"
#include "base/spatial/UnkPolygon2D.h"
#include "game/CAbilityShinespark.h"
#include "game/CBlackboard.h"
#include "game/CCharClassWaterPoolComponent.h"
#include "game/CScenario.h"
#include "game/CWaterNozzleComponent.h"
#include "game/CWaterTriggerChangeComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkResolvedLink.h"
#include "game/UnkTU108.h"
#include "game/UnkTU341.h"
#include "game/UnkTU365.h"
#include "game/UnkTU500.h"
#include "game/UnkTUProperty.h"
#include "game/UnkTypedValue.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector2D;
using base::math::Vector3;

struct UnkPool_0x48;
struct UnkStruct_0x48;

// A shape in the collision tree; type 0x10 is a set of polygons.
struct UnkWaterShape_la669ac {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual u32 GetType();
    u8 pad_0x8[0xa0];
    u8 polygons[0x8];  // 0xa8
};

struct UnkWaterTracker_la669ac {
    u8 pad_0x0[0x30];
    UnkWaterShape_la669ac* shape;
};

struct UnkWaterValue_la669ac {
    UnkPropertyName name;
    u64 field_0x8;
};

// A table of the blackboard names, keyed by property name.
struct UnkWaterNames_la669ac {
    UnkWaterValue_la669ac* values;
    u64* keys;
    u32 count;

    // The value stored under `property`'s name (one past the end when there is none).
    UnkWaterValue_la669ac* Find(const UnkProperty& property) {
        u64 index = 0;
        u32 n = count;
        if (n) {
            u64* k = keys;
            u64 key = (u64)property.name.data;
            for (; index != n; ++index) {
                if (k[index] == key)
                    break;
            }
        }
        return &values[index];
    }
};

struct UnkWaterTriggerChange_la669ac {
    u8 pad_0x0[0x48];
    UnkPolygon2D* first_polygon;                        // 0x48
    UnkPolygon2D* second_polygon;                       // 0x50
    base::reflection::ReflectedObject* first_component;   // 0x58
    base::reflection::ReflectedObject* second_component;  // 0x60
    u8 pad_0x68[0x78 - 0x68];
    UnkWaterNames_la669ac names;  // 0x78
    u8 pad_0x90[0xa8 - 0x90];
    UnkResolvedLink<void> first;   // 0xa8
    UnkResolvedLink<void> second;  // 0xe8
    u8 pad_0x128[0x170 - 0x128];
    f32 first_end;           // 0x170
    f32 second_end;          // 0x174
    f32 first_start;         // 0x178
    f32 second_start;        // 0x17c
    f32 first_top;           // 0x180
    f32 second_top;          // 0x184
    f32 first_depth;         // 0x188
    f32 second_depth;        // 0x18c
    u32 first_corners[2];    // 0x190: the left and the right vertex of the surface
    u32 second_corners[2];   // 0x198
};
static_assert(__builtin_offsetof(UnkWaterTriggerChange_la669ac, second) == 0xe8, "layout");
static_assert(__builtin_offsetof(UnkWaterTriggerChange_la669ac, first_end) == 0x170, "layout");

// The collision polygon of a link's target.
static inline UnkPolygon2D* TargetPolygon(void* target) {
    UnkWaterShape_la669ac* shape = reinterpret_cast<UnkWaterTracker_la669ac*>(fn_710028aca8(target))->shape;
    UnkWaterShape_la669ac* polygons = shape->GetType() == 0x10 ? shape : nullptr;
    return reinterpret_cast<UnkPolygon2D*>(fn_7100124344(reinterpret_cast<UnkPool_0x48*>(polygons->polygons), 0));
}

// The points that start an edge: all but the last one, unless the polygon is closed.
static inline u32 EdgeCount(const UnkPolygon2D& polygon) {
    bool open = polygon.closed == 0;
    return polygon.count - ((polygon.count != 0) & open);
}

static inline Vector3 BoxSize(UnkPolygon2D* polygon) {
    if (polygon->box_dirty)
        fn_7100119b88(polygon);
    return Vector3(polygon->box_max.x - polygon->box_min.x, polygon->box_max.y - polygon->box_min.y, 0.0f);
}

static inline Vector3 BoxCenter(UnkPolygon2D* polygon) {
    if (polygon->box_dirty)
        fn_7100119b88(polygon);
    return Vector3((polygon->box_min.x + polygon->box_max.x) * 0.5f, (polygon->box_min.y + polygon->box_max.y) * 0.5f,
                   0.0f);
}

// Copies the vector word by word, as base::math::Vector3's assignment does.
static inline void Copy(CVector2D& to, const CVector2D& from) {
    reinterpret_cast<a_u32&>(to.x) = reinterpret_cast<const a_u32&>(from.x);
    reinterpret_cast<a_u32&>(to.y) = reinterpret_cast<const a_u32&>(from.y);
}

// Stores `value` under the name of `entry` in the blackboard section `section` names (unless the blackboard is locked).
template <class T>
static inline void Store(CBlackboard* blackboard, const CStrId& section, UnkWaterValue_la669ac* entry, T* value) {
    if (CBlackboard::CSection* s = fn_71010472e0(blackboard, section)) {
        if (!blackboard->field_0xe8) {
            UnkPropertyName* name = &entry->name;
            UnkTypedValue v;
            v.type = base::reflection::ValueType<T>();
            v.value = value;
            fn_7100332c80(s, name, &v);
        }
    }
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_7100a669ac(UnkWaterTriggerChange_la669ac* self, CBlackboard* blackboard) {
    if (self->first.Target()) {
        self->first_component = fn_7100233684(static_cast<UnkStruct_7100233684*>(self->first.Target()));
        self->first_polygon = TargetPolygon(self->first.Target());
        if (auto* pool = static_cast<UnkWaterPool1396*>(fn_71008a1ed0(self->first.Target()))) {
            self->first_end = self->first_start = fn_7100909ca4(pool);
            fn_710090a194(pool);
        }
    }
    if (self->second.Target()) {
        self->second_component = fn_7100233684(static_cast<UnkStruct_7100233684*>(self->second.Target()));
        self->second_polygon = TargetPolygon(self->second.Target());
        if (auto* pool = static_cast<UnkWaterPool1396*>(fn_71008a1ed0(self->second.Target()))) {
            self->second_end = self->second_start = fn_7100909ca4(pool);
            fn_710090a194(pool);
        }
    }

    CStrId scenario = fn_71011a2fbc(g_unk_7101d47310->field_0x608);
    CBlackboard::CSection* section = fn_71010472e0(blackboard, scenario);
    if (!section)
        return;

    if (self->first.Target()) {
        if (!fn_7100395b34(section, &self->names.Find(g_unk_717274e778)->name, &self->first_depth)) {
            self->first_depth = BoxSize(self->first_polygon).y;
            Store(blackboard, scenario, self->names.Find(g_unk_717274e778), &self->first_depth);
        }
        if (fn_7100395b34(section, &self->names.Find(g_unk_717274e7a0)->name, &self->first_top)) {
            fn_7100a68fb0(section, &self->names.Find(g_unk_717274e7c8)->name, &self->first_corners[1]);
            fn_7100a68fb0(section, &self->names.Find(g_unk_717274e7f0)->name, &self->first_corners[0]);
        } else {
            for (u32 i = 0; i < EdgeCount(*self->first_polygon); ++i) {
                CVector2D corner;
                Copy(corner, self->first_polygon->vertices[i].pos);
                f32 height = corner.y;
                if (BoxCenter(self->first_polygon).y < height) {
                    self->first_top = corner.y;
                    if (corner.x > BoxCenter(self->first_polygon).x)
                        self->first_corners[1] = i;
                    else
                        self->first_corners[0] = i;
                }
            }
            Store(blackboard, scenario, self->names.Find(g_unk_717274e7a0), &self->first_top);
            Store(blackboard, scenario, self->names.Find(g_unk_717274e7c8), &self->first_corners[1]);
            Store(blackboard, scenario, self->names.Find(g_unk_717274e7f0), &self->first_corners[0]);
        }
    }
    if (self->second.Target()) {
        if (!fn_7100395b34(section, &self->names.Find(g_unk_717274e818)->name, &self->second_depth)) {
            self->second_depth = BoxSize(self->second_polygon).y;
            Store(blackboard, scenario, self->names.Find(g_unk_717274e818), &self->second_depth);
        }
        if (fn_7100395b34(section, &self->names.Find(g_unk_717274e840)->name, &self->second_top)) {
            fn_7100a68fb0(section, &self->names.Find(g_unk_717274e868)->name, &self->second_corners[1]);
            fn_7100a68fb0(section, &self->names.Find(g_unk_717274e890)->name, &self->second_corners[0]);
        } else {
            // Counted over the first pool's polygon, as the original does.
            for (u32 i = 0; i < EdgeCount(*self->first_polygon); ++i) {
                CVector2D corner;
                Copy(corner, self->second_polygon->vertices[i].pos);
                f32 height = corner.y;
                if (BoxCenter(self->second_polygon).y < height) {
                    self->second_top = corner.y;
                    if (corner.x > BoxCenter(self->second_polygon).x)
                        self->second_corners[1] = i;
                    else
                        self->second_corners[0] = i;
                }
            }
            Store(blackboard, scenario, self->names.Find(g_unk_717274e840), &self->second_top);
            Store(blackboard, scenario, self->names.Find(g_unk_717274e868), &self->second_corners[1]);
            Store(blackboard, scenario, self->names.Find(g_unk_717274e890), &self->second_corners[0]);
        }
    }
}
