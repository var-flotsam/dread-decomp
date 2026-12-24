// CWaterTriggerChangeComponent's unit (unit 1579): steps a running water change. While its time lasts, both pools'
// surfaces, colliders and models follow the eased level, and the first pool's waves swell and settle; once it is
// over, empty pools are switched off and the levels become the next start. Names and layouts are placeholders.
#include "base/global/CStrId.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkReflStatics.h"
#include "base/spatial/UnkPolygon2D.h"
#include "game/CActorComponent.h"
#include "game/CCharClassLavaPoolComponent.h"
#include "game/CComponent.h"
#include "game/CWaterNozzleComponent.h"
#include "game/UnkResolvedLink.h"
#include "game/UnkTU108.h"
#include "game/UnkTU127.h"
#include "game/UnkTU53.h"
#include "game/UnkWaterPoolPlatform_b0086.h"
#include "game/UnkXformNode.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

#include <math.h>

using base::global::CStrId;
using base::math::Vector3;

struct UnkRefl_fn_7100a683a4;
template <>
base::reflection::ReflectedObject*
base::reflection::refl_FindTyped<UnkRefl_fn_7100a683a4>(void*);
struct UnkRefl_fn_710031cd8c;
template <>
base::reflection::ReflectedObject*
base::reflection::refl_FindTyped<UnkRefl_fn_710031cd8c>(void*);
struct UnkRefl_fn_71009c7480;
template <>
base::reflection::ReflectedObject*
base::reflection::refl_FindTyped<UnkRefl_fn_71009c7480>(void*);

struct UnkLiquidPoolSet_ovb0075;
void fn_7100a48de8(UnkLiquidPoolSet_ovb0075* self, const base::math::Vector3* size, const base::math::Vector3* center);
bool fn_71001a883c(void* target, const u64* name, const f32* value);
char* fn_71008c65e4(char* p0);
char* fn_71008e0e08(char* p0);

// What fn_71008a1ed0 finds on a link's target, as far as this function calls it.
struct UnkWaterPool_la677b4 {
    struct VTable {
        u8 pad_0x0[0x238];
        void (*vf_0x238)(UnkWaterPool_la677b4* self);
    };
    VTable* vtable;
};

struct UnkWaterMaterials_la677b4 {
    u8 pad_0x0[0x48];
    void** materials;  // two of them
};

struct UnkWaterModelData_la677b4 {
    u8 pad_0x0[0x78];
    UnkWaterMaterials_la677b4* field_0x78;
};

struct UnkWaterModel_la677b4 {
    u8 head[0x38];        // the start, which fn_71001435f0 takes the model by
    Transform transform;  // 0x38
    u8 pad_0x94[0x138 - 0x94];
    UnkWaterModelData_la677b4* data;  // 0x138
};
static_assert(__builtin_offsetof(UnkWaterModel_la677b4, data) == 0x138, "layout");

// The component that shows a pool's water.
struct UnkWaterModelComponent_la677b4 {
    u8 pad_0x0[0x50];
    UnkWaterModel_la677b4* model;
};

// The liquid simulation a pool drives.
struct UnkWaterSimulation_la677b4 {
    u8 pad_0x0[0x105c];
    f32 amplitude;
};

struct UnkWaterTriggerChange_la677b4 {
    u8 pad_0x0[0x30];
    void* owner;  // 0x30
    u8 pad_0x38[0x8];
    f32 elapsed;  // 0x40
    bool active;  // 0x44
    u8 pad_0x45[0x3];
    UnkPolygon2D* first_polygon;                      // 0x48
    UnkPolygon2D* second_polygon;                     // 0x50
    UnkWaterModelComponent_la677b4* first_component;   // 0x58
    UnkWaterModelComponent_la677b4* second_component;  // 0x60
    u8 pad_0x68[0xa0 - 0x68];
    UnkWaterTriggerChange_la677b4* partner;  // 0xa0
    UnkResolvedLink<void> first;             // 0xa8
    UnkResolvedLink<void> second;            // 0xe8
    UnkResolvedLink<void> chained;           // 0x128
    f32 duration;                            // 0x168
    f32 second_delay;                        // 0x16c
    f32 first_end;                           // 0x170
    f32 second_end;                          // 0x174
    f32 first_start;                         // 0x178
    f32 second_start;                        // 0x17c
    f32 first_top;                           // 0x180: the surface's height at level 1
    f32 second_top;                          // 0x184
    f32 first_depth;                         // 0x188
    f32 second_depth;                        // 0x18c
    u32 first_corners[2];                    // 0x190: the polygon's two vertices on the surface
    u32 second_corners[2];                   // 0x198
    bool stops_sound;                        // 0x1a0
    u8 pad_0x1a1[0x7];
    WeakHandle* first_simulation;   // 0x1a8
    WeakHandle* second_simulation;  // 0x1b0

    // Stops this change and takes over the levels of the partner that is done.
    void Follow() {
        if (!partner)
            return;
        if (active) {
            active = false;
            first_end = partner->first_end;
            second_end = partner->second_end;
        }
        first_start = partner->first_start;
        second_start = partner->second_start;
    }
};
static_assert(__builtin_offsetof(UnkWaterTriggerChange_la677b4, duration) == 0x168, "layout");
static_assert(__builtin_offsetof(UnkWaterTriggerChange_la677b4, first_simulation) == 0x1a8, "layout");

// From `start` to `end` as `t` goes from 0 to 1.
static inline f32 Lerp(f32 start, f32 end, f32 t) {
    if (t >= 1.0f)
        return end;
    if (t < 0.0f)
        return start;
    return (1.0f - t) * start + t * end;
}

static inline UnkPolygonVertex& Vertex(UnkPolygon2D* polygon, u32 index) {
    return polygon->vertices[index];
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

static inline void Disable(void* component) {
    fn_710024fa0c(static_cast<UnkStruct_710024fa0c*>(component), false);
}

// Sets `value` under `name` on both of the water model's materials.
static inline void SetMaterialValue(UnkWaterModelComponent_la677b4* component, const CStrId& name, const f32& value) {
    void** materials = component->model->data->field_0x78->materials;
    void* surface = materials[0];
    void* volume = materials[1];
    fn_71001a883c(surface, reinterpret_cast<const u64*>(&name), &value);
    fn_71001a883c(volume, reinterpret_cast<const u64*>(&name), &value);
}

static inline bool IsAlive(const WeakHandle* handle) {
    return handle && handle->target;
}

static inline void SetAmplitude(WeakHandle* simulation, f32 amplitude) {
    if (IsAlive(simulation))
        reinterpret_cast<UnkWaterSimulation_la677b4*>(simulation->target)->amplitude = amplitude;
}

void fn_7100a677b4(UnkWaterTriggerChange_la677b4* self, f32 dt) {
    if (!self->active)
        return;

    if (self->elapsed > self->duration) {
        if (self->first.Target()) {
            if (auto* pool = static_cast<UnkWaterPool_la677b4*>(fn_71008a1ed0(self->first.Target()))) {
                pool->vtable->vf_0x238(pool);
                if (self->first_end < 1.1920929e-07f) {
                    Disable(pool);
                    if (self->first_component)
                        Disable(self->first_component);
                }
            }
        }
        if (self->second.Target()) {
            if (auto* pool = static_cast<UnkWaterPool_la677b4*>(fn_71008a1ed0(self->second.Target()))) {
                pool->vtable->vf_0x238(pool);
                if (self->second_end < 1.1920929e-07f) {
                    Disable(pool);
                    if (self->second_component)
                        Disable(self->second_component);
                }
            }
        }
        if (self->stops_sound) {
            using base::reflection::refl_FindTyped;
            if (refl_FindTyped<UnkRefl_fn_7100a683a4>(self->owner))
                fn_71008e0e08(reinterpret_cast<char*>(refl_FindTyped<UnkRefl_fn_7100a683a4>(self->owner)));
            else if (refl_FindTyped<UnkRefl_fn_710031cd8c>(self->owner))
                fn_71008c65e4(reinterpret_cast<char*>(refl_FindTyped<UnkRefl_fn_710031cd8c>(self->owner)));
        }

        self->first_start = self->first_end;
        self->second_start = self->second_end;
        self->active = false;
        if (self->partner)
            self->partner->Follow();
        return;
    }

    self->elapsed += dt;
    f32 t = self->elapsed / self->duration;

    if (self->first.Target()) {
        f32 eased = SmoothStepCubic(t);
        f32 level = Lerp(self->first_start, self->first_end, eased);
        f32 surface = self->first_top - fabsf(1.0f - level) * self->first_depth;
        Vertex(self->first_polygon, self->first_corners[1]).pos.y = surface;
        Vertex(self->first_polygon, self->first_corners[0]).pos.y = surface;
        fn_7100119b88(self->first_polygon);

        auto* collider = reinterpret_cast<UnkLiquidPoolSet_ovb0075*>(
            base::reflection::refl_FindTyped<UnkRefl_fn_71009c7480>(self->first.Target()));
        {
            Vector3 size = BoxSize(self->first_polygon);
            Vector3 center = BoxCenter(self->first_polygon);
            fn_7100a48de8(collider, &size, &center);
        }
        if (self->first_component) {
            const Vector3 current = self->first_component->model->transform.GetScale();
            UnkWaterModel_la677b4* model = self->first_component->model;
            Vector3 scale = current;
            scale.y = level;
            fn_71001435f0(model->head, &scale);
        }
    }

    if (self->second.Target()) {
        f32 delay = self->second_delay / self->duration;
        f32 late = (t - delay) / (1.0f - delay);
        f32 eased = SmoothStepCubic(!(late < 0.0f) ? late : 0.0f);
        f32 level = Lerp(self->second_start, self->second_end, eased);
        f32 surface = self->second_top - fabsf(1.0f - level) * self->second_depth;
        Vertex(self->second_polygon, self->second_corners[1]).pos.y = surface;
        Vertex(self->second_polygon, self->second_corners[0]).pos.y = surface;
        fn_7100119b88(self->second_polygon);

        auto* collider = reinterpret_cast<UnkLiquidPoolSet_ovb0075*>(
            base::reflection::refl_FindTyped<UnkRefl_fn_71009c7480>(self->second.Target()));
        {
            Vector3 size = BoxSize(self->second_polygon);
            Vector3 center = BoxCenter(self->second_polygon);
            fn_7100a48de8(collider, &size, &center);
        }
        if (self->second_component) {
            const Vector3 current = self->second_component->model->transform.GetScale();
            UnkWaterModel_la677b4* model = self->second_component->model;
            Vector3 scale = current;
            scale.y = level;
            fn_71001435f0(model->head, &scale);
            fn_71001436a0(reinterpret_cast<UnkModel*>(self->second_component->model), scale.y > 0.001f);
        }
    }

    // The first pool's waves swell and settle over the change; the second's settle from the start.
    f32 swell = sinf(t * 3.14159274f);
    swell = SmoothStepCubic(swell) * 0.4f;
    f32 settle = 1.0f - SmoothStepCubic(t);
    static CStrId s_movement("fMovementMult", true);
    if (self->first.Target()) {
        SetMaterialValue(self->first_component, s_movement, swell);
        if (!IsAlive(self->first_simulation)) {
            if (UnkWaterPoolPlatform_b0086* simulation = fn_71008fbfc0(self->first.Target()))
                AssignRef(&self->first_simulation, GetWeakHandle(simulation));
        }
    }
    if (self->second.Target()) {
        SetMaterialValue(self->second_component, s_movement, settle);
        if (!IsAlive(self->second_simulation)) {
            if (UnkWaterPoolPlatform_b0086* simulation = fn_71008fbfc0(self->second.Target()))
                AssignRef(&self->second_simulation, GetWeakHandle(simulation));
        }
    }

    f32 amplitude = settle > 0.01f ? 0.3f : 0.0f;
    SetAmplitude(self->first_simulation, amplitude);
    SetAmplitude(self->second_simulation, amplitude);

    // The base update takes the step too; include/game/CComponent.h declares it without one.
    using BaseUpdate = void (*)(char*, f32);
    reinterpret_cast<BaseUpdate>(fn_71010c4234)(reinterpret_cast<char*>(self), dt);
}
