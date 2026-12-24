// CShotManager::CTunableShotManager's unit: sets the shot lights for the frame. Each live shot of the first four
// types gets the light of its number, at the shot's place with the type's settings; the lights left over go off.
// While the player's gun charges, one more light glows at the gun's muzzle in the gun's colour, the brighter the
// further the charge is. Inferred names, layouts and comments are unchecked unless marked.
#include "base/global/CRntVector.h"
#include "base/math/CVector4D.h"
#include "base/math/CVectorOps.h"
#include "base/math/UnkZeroVector3.h"
#include "base/math/Vector3.h"
#include "game/CGunComponent.h"
#include "game/CLightManager.h"
#include "game/CModelUpdaterComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkGrappleAnswer_b50.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU290.h"
#include "types.h"

using base::global::CRntVector;
using base::math::CVector4D;
using base::math::UnkVector4D;
using base::math::Vector3;

struct UnkShot;
struct UnkShotManager;
struct UnkStruct_0x180;
UnkShot** fn_7100ed4b68(base::global::CRntVector<UnkShot*>* self, u32 i);
char* fn_7100144458(char* p0, char* p1);
f32 fn_710083ecf8(const UnkStruct_0x180* self);

struct UnkShot_led7270 {
    u8 pad_0x0[0x8];
    s32 type;  // 0x8
    u8 pad_0xc[0xc4];
    Vector3 position;  // 0xd0
};

static inline f32 Positive_led7270(f32 v) {
    return v <= 0.0f ? 0.0f : v;
}

static inline UnkVector4D Positive_led7270(const CVector4D& v) {
    return UnkVector4D(Positive_led7270(v.x), Positive_led7270(v.y), Positive_led7270(v.z), Positive_led7270(v.w));
}

// How a light looks.
struct UnkLightLook_led7270 {
    CVector4D color;
    f32 field_0x10;
    f32 radius;  // 0x14
    f32 field_0x18;
    f32 field_0x1c;
};

struct UnkLightState_led7270 {
    u8 pad_0x0[0x3c];
    CVector4D color;  // 0x3c
    u8 pad_0x4c[0x30];
    f32 field_0x7c;
    u8 pad_0x80[0x68];
    f32 field_0xe8;
    u8 pad_0xec[0x8];
    f32 field_0xf4;
};

struct UnkLightNode_led7270 {
    u8 pad_0x0[0x78];
    UnkLightState_led7270* state;  // 0x78
    u8 pad_0x80[0x14];
    f32 field_0x94;
};

struct UnkLight_led7270 {
    u8 pad_0x0[0x28];
    u8 toggle[0x118];            // 0x28
    UnkLightNode_led7270* node;  // 0x140

    void Show(bool value) { fn_710020c8ac(toggle, value); }
    void SetPosition(Vector3& position) {
        fn_7100144458(reinterpret_cast<char*>(this), reinterpret_cast<char*>(&position));
    }
    void SetColor(const CVector4D& color) { base::math::Assign(node->state->color, Positive_led7270(color)); }
    void SetField7c(f32 value) { node->state->field_0x7c = value; }
    void SetRadius(f32 value) { fn_710020c9ac(toggle, value); }
    void SetField94(f32 value) {
        UnkLightNode_led7270* light_node = node;
        light_node->field_0x94 = value;
        light_node->state->field_0xe8 = value;
    }
    void SetFieldF4(f32 value) { node->state->field_0xf4 = value; }
};
static_assert(__builtin_offsetof(UnkLight_led7270, node) == 0x140, "layout");

struct UnkShotLights_led7270 {
    u8 pad_0x0[0x58];
    CRntVector<UnkShot*> shots;  // 0x58, the live ones first
    u32 shot_count;              // 0x80, how many are live
    u8 pad_0x84[0x11b4];
    CRntVector<UnkListedObj*> lights;  // 0x1238
    u32 lights_on;                     // 0x1260

    const UnkShot_led7270* Shot(u32 i) {
        return reinterpret_cast<const UnkShot_led7270*>(*fn_7100ed4b68(&shots, i));
    }
    // Where live shot `i` is, or the origin.
    const Vector3& ShotPosition(u32 i) const {
        if (i >= shot_count)
            return reinterpret_cast<const Vector3&>(g_unk_710164779c);
        const UnkShot_led7270* shot = reinterpret_cast<const UnkShot_led7270*>(shots.data[i]);
        return shot ? shot->position : reinterpret_cast<const Vector3&>(g_unk_710164779c);
    }
};
static_assert(__builtin_offsetof(UnkShotLights_led7270, lights_on) == 0x1260, "layout");

struct UnkPlayerView_led7270 {
    u8 pad_0x0[0x228];
    void* model;  // 0x228
    u8 pad_0x230[0x78];
    UnkComponent_710035131c* gun;  // 0x2a8
};

// The gun's beam: its colour at +0x1854.
struct UnkGunBeam_led7270 {
    u8 pad_0x0[0x1854];
    f32 r;
    f32 g;
    f32 b;
};

// How long the gun has glowed, and the looks of the lights: one per shot type, then the gun's.
struct UnkShotLightStatics_led7270 {
    f32 glow_time;
    u8 pad_0x4[0x38];
    UnkLightLook_led7270 shots[5];  // 0x3c
    UnkLightLook_led7270 gun;       // 0xdc
};
extern UnkShotLightStatics_led7270 g_unk_71729da44c __attribute__((visibility("hidden")));

// Light `i` of the list, which grows to hold it.
static inline UnkLight_led7270* Light_led7270(CRntVector<UnkListedObj*>& lights, u32 i) {
    return reinterpret_cast<UnkLight_led7270*>(*fn_7100e0a5ec(reinterpret_cast<UnkPtrList_e0babc*>(&lights), i));
}

static inline f32 Max_led7270(f32 a, f32 b) {
    return a > b ? a : b;
}

// The look of a shot type's light, or null for a type that has none.
static inline const UnkLightLook_led7270* ShotLook_led7270(s32 type) {
    switch (type) {
        case 0:
            return &g_unk_71729da44c.shots[0];
        case 1:
            return &g_unk_71729da44c.shots[1];
        case 2:
            return &g_unk_71729da44c.shots[2];
        case 3:
            return &g_unk_71729da44c.shots[3];
        default:
            return nullptr;
    }
}

void fn_7100ed7270(UnkShotManager* manager, f32 dt) {
    UnkShotLights_led7270* self = reinterpret_cast<UnkShotLights_led7270*>(manager);
    CRntVector<UnkListedObj*>& lights = self->lights;
    u32 light_count = lights.capacity;
    u32 shot_count = self->shot_count;
    if (shot_count != 0 || self->lights_on != 0) {
        self->lights_on = shot_count;
        for (u32 i = 0; i < shot_count; ++i) {
            UnkLight_led7270* light = Light_led7270(lights, i);
            if (const UnkLightLook_led7270* look = ShotLook_led7270(self->Shot(i)->type)) {
                light->Show(true);
                Vector3 position = self->ShotPosition(i);
                position.z = 0.0f;
                light->SetPosition(position);
                light->SetColor(look->color);
                light->SetField7c(look->field_0x10);
                light->SetRadius(look->radius);
                light->SetField94(look->field_0x18);
                light->SetFieldF4(look->field_0x1c);
            } else {
                light->Show(false);
            }
        }
        for (u32 i = shot_count; i < light_count; ++i)
            Light_led7270(lights, i)->Show(false);
    }

    if (shot_count >= light_count)
        return;
    UnkPlayerView_led7270* player = reinterpret_cast<UnkPlayerView_led7270*>(fn_7100dec788(g_unk_7101d47310));
    if (player) {
        f32 charge = fn_710083ecf8(reinterpret_cast<const UnkStruct_0x180*>(player->gun));
        if (charge > 0.0f) {
            ++self->lights_on;
            Vector3 muzzle(0.0f, 0.0f, 0.0f);
            u64 muzzle_id = 0x05f1df839c61dfa9;
            if (fn_710117364c(player->model, &muzzle_id, reinterpret_cast<UnkGrappleAnswer_b50*>(&muzzle))) {
                g_unk_71729da44c.glow_time += dt;
                UnkLight_led7270* light = Light_led7270(lights, shot_count);
                const UnkGunBeam_led7270* beam = static_cast<const UnkGunBeam_led7270*>(fn_710083cd30(player->gun));
                f32 b = beam->b;
                f32 r = beam->r;
                f32 g = beam->g;
                f32 scale = 1.0f / Max_led7270(Max_led7270(b, r), g);
                CVector4D color = {r * scale, g * scale, b * scale, 1.0f};
                light->Show(true);
                muzzle.z = 0.0f;
                light->SetPosition(muzzle);
                const UnkLightLook_led7270& look = g_unk_71729da44c.gun;
                light->SetColor(color * 0.5f + look.color * 0.5f);
                light->SetField7c(charge * look.field_0x10);
                light->SetRadius(charge * look.radius);
                light->SetField94(charge * look.field_0x18);
                light->SetFieldF4(look.field_0x1c);
            }
            return;
        }
    }
    g_unk_71729da44c.glow_time = 0.0f;
}
