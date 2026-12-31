// CAIGotoPointNavigationState::STarget's unit: the go-to-point state's update. Turns toward the AI's centre unless the
// request keeps the facing, follows a path to the target, and on arrival calls the request's callback or sends
// the entity a request to stay where it is.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflValue.h"
#include "game/NavigationCallback.h"
#include "game/UnkFollowPathRequest.h"
#include "game/UnkSluggerPos.h"
#include "game/UnkTU1124.h"
#include "game/UnkTU2702.h"
#include "game_s2/UnkParams.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;
using base::reflection::CType;
using base::reflection::UnkReflValue;

extern __attribute__((visibility("hidden"))) base::reflection::CClass g_unk_717270cde8;  // STarget's class

struct UnkSelf_np41;
void fn_710070699c(UnkSelf_np41* self, const CVector3D* target);
char* fn_710070710c(char* p0, char* p1);

// The path the state follows.
struct UnkGotoPath_l702298 {
    u8 pad_0x0[0x24];
    Vector3 facing;  // 0x24
    u8 pad_0x30[0x37fcc - 0x30];
    Vector3 position;  // 0x37fcc
    f32 speed;         // 0x37fd8
    bool arrived;      // 0x37fdc
    u8 pad_0x37fdd[3];
    NavigationCallback callback;  // 0x37fe0
    u8 pad_0x37ff0[0x38040 - 0x37ff0];
    bool entity_changed;  // 0x38040

    Vector3 Position() const { return position; }
    void SetCallback(void* context, void (*function)(void*, CEntity*)) {
        callback.context = context;
        callback.function = function;
    }
    void SetTarget(const UnkSluggerPos& point) {
        fn_710070699c(reinterpret_cast<UnkSelf_np41*>(this), reinterpret_cast<const CVector3D*>(&point));
    }
};
static_assert(__builtin_offsetof(UnkGotoPath_l702298, entity_changed) == 0x38040, "layout");

struct UnkFollower_l7077c8;
void fn_71007077c8(UnkFollower_l7077c8* self, f32 dt, f32 acceleration, f32 speed, bool keep_facing, bool flag);

// The target: its slot 0x18 gives the point to go to.
struct UnkGotoTarget_l702298 {
    virtual const base::reflection::CClass* refl_GetDynamicClass() const;
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual UnkSluggerPos Position() const;
};

struct UnkGotoMovement_l702298 {
    u8 pad_0x0[0x70];
    Vector3 position;  // 0x70
};

struct UnkGotoEntity_l702298 {
    u8 pad_0x0[0x218];
    UnkGotoMovement_l702298* movement;  // 0x218
    u8 pad_0x220[0x20];
    void* ai;  // 0x240
    u8 pad_0x248[0x50];
    void* navigation;  // 0x298
};

struct UnkGotoConfig_l702298 {
    u8 pad_0x0[0x78];
    f32 speed;  // 0x78
};

struct UnkGotoState_l702298 {
    void* vtable;
    u8 pad_0x8[0x28];
    UnkGotoEntity_l702298* entity;  // 0x30
    Vector3 position;               // 0x38
    Vector3 facing;                 // 0x44
    f32 current_speed;              // 0x50
    u8 pad_0x54[4];
    NavigationCallback callback;      // 0x58
    UnkGotoConfig_l702298* config;    // 0x68
    u8 pad_0x70[0x48];
    UnkRequestVector look;                // 0xb8
    UnkRequestValue<f32> acceleration;    // 0xc8
    u8 pad_0xd0[0x18];
    f32 speed;                            // 0xe8
    bool has_speed;                       // 0xec
    u8 flag;                              // 0xed
    bool has_flag;                        // 0xee
    u8 keep_facing;                       // 0xef
    bool has_keep_facing;                 // 0xf0
    u8 pad_0xf1[0x1f];
    char* target_entity;     // 0x110
    bool has_target_entity;  // 0x118
    u8 pad_0x119[7];
    UnkReflValue target;  // 0x120
    u8 pad_0x138[8];
    UnkGotoPath_l702298 path;  // 0x140
};
static_assert(__builtin_offsetof(UnkGotoState_l702298, flag) == 0xed, "layout");
static_assert(__builtin_offsetof(UnkGotoState_l702298, target) == 0x120, "layout");
static_assert(__builtin_offsetof(UnkGotoState_l702298, path) == 0x140, "layout");

// A request to stay at a point (kind 5).
struct UnkStayRequest_l702298 {
    void** vtable;
    UnkRequestVector point;       // 0x8
    UnkRequestValue<f32> speed;   // 0x18
    UnkRequestCallback callback;  // 0x20
    bool has_callback;            // 0x30
    u32 kind;                     // 0x34
    UnkRequestValue<bool> field_0x38;
    UnkRequestValue<bool> field_0x3a;
    UnkRequestValue<bool> field_0x3c;

    UnkStayRequest_l702298() {
        point.Clear();
        speed.has = false;
        callback.Clear();
        has_callback = false;
        vtable = g_unk_7101a25b10 + 2;
        field_0x38.has = false;
        field_0x3a.has = false;
        field_0x3c.has = false;
        kind = 5;
    }
};
static_assert(__builtin_offsetof(UnkStayRequest_l702298, field_0x3c) == 0x3c, "layout");

static inline bool IsTarget(UnkReflValue* v) {
    const CType* type = v->type;
    if (!type)
        return false;
    fn_71007019f0();
    return fn_710009d50c(type, reinterpret_cast<const CType*>(&g_unk_717270cde8));
}

static inline const UnkGotoTarget_l702298* GetTarget(UnkReflValue* v) {
    if (!v->type)
        return nullptr;
    return base::reflection::refl_ArgValue<UnkGotoTarget_l702298>(v);
}

// An optional setting's value, or `fallback` when it is unset.
static inline const f32& OrDefault(const f32& fallback, bool has, const f32& value) {
    return has ? value : fallback;
}

void fn_7100702298(UnkGotoState_l702298* self, f32 dt) {
    fn_71007038c0(reinterpret_cast<UnkTU1123_b257c*>(self));
    const UnkGotoTarget_l702298* target = IsTarget(&self->target) ? GetTarget(&self->target) : nullptr;
    if (!target)
        return;
    f32 speed = OrDefault(self->config->speed, self->has_speed, self->speed);
    u8 keep_facing = self->has_keep_facing ? self->keep_facing : 0;
    f32 acceleration = self->acceleration.has ? self->acceleration.value : 1.0f;
    u8 flag = self->has_flag ? self->flag : 0;
    if (!keep_facing) {
        UnkSluggerPos centre = fn_71011008a8(self->entity->ai, 0);
        CVector2D flat;
        fn_710007b430(&flat, reinterpret_cast<const CVector3D*>(&centre));
        if (self->position.x > flat.x)
            self->facing = Vector3(1.0f, 0.0f, 0.0f);
        else if (self->position.x < flat.x)
            self->facing = Vector3(-1.0f, 0.0f, 0.0f);
    }
    if (self->has_target_entity && self->target_entity) {
        if (self->path.entity_changed) {
            fn_710070710c(reinterpret_cast<char*>(&self->path), self->target_entity);
            self->path.entity_changed = false;
        }
    } else {
        self->path.SetTarget(target->Position());
    }
    if (self->look.has)
        self->facing = self->look.value;
    self->path.facing = self->facing;
    self->path.SetCallback(self->callback.context, self->callback.function);
    fn_71007077c8(reinterpret_cast<UnkFollower_l7077c8*>(&self->path), dt, acceleration, speed, keep_facing != 0,
                  flag != 0);
    self->position = self->path.Position();
    self->current_speed = self->path.speed;
    if (self->path.arrived) {
        if (self->callback.function) {
            CEntity* entity = reinterpret_cast<CEntity*>(self->entity);
            self->callback.function(self->callback.context, entity);
        } else {
            UnkStayRequest_l702298 request;
            request.point.Set(self->entity->movement->position);
            fn_71006f4b0c(self->entity->navigation, &request, 0);
        }
    }
}
