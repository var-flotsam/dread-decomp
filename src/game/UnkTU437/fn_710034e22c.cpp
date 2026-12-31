// Unit 437 (CAimComponent): turns the aim light on or off. On, it takes a light from the light manager
// when it has none, sets its colour, points it along the aim segment and places it at the segment's end;
// off, it switches the light off and hands it back.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/color/CColor4F.h"
#include "base/global/CRntVector.h"
#include "base/math/CVectorOps.h"
#include "game/UnkTU251.h"
#include "game/UnkTU290.h"
#include "game/UnkTU437.h"
#include "game/UnkVec3fOps.h"
#include "game/UnkXformNode.h"
#include "types.h"

struct UnkListedObj;
struct UnkToggle;
struct UnkMatrixNode;
UnkListedObj* fn_7100e0b9a0(char* self);
void fn_7100e0bf48(char* self, UnkListedObj* obj);

using base::math::CVector4D;
using base::math::UnkVector4D;
using base::math::Vector3;

static inline f32 Positive_l34e22c(f32 v) {
    return v <= 0.0f ? 0.0f : v;
}

static inline UnkVector4D Positive_l34e22c(const CVector4D& v) {
    return UnkVector4D(Positive_l34e22c(v.x), Positive_l34e22c(v.y), Positive_l34e22c(v.z), Positive_l34e22c(v.w));
}

struct UnkAimLightData_l34e22c {
    u8 pad_0x0[0x30];
    Vector3 direction;               // 0x30
    base::math::CVector4D color;    // 0x3c
    u8 pad_0x4c[0x30];
    u32 field_0x7c;                 // 0x7c
    u8 pad_0x80[0x68];
    f32 field_0xe8;                 // 0xe8
    u8 pad_0xec[0xcc];
    u8 flags[6];                    // 0x1b8: [0] dirty
};
static_assert(__builtin_offsetof(UnkAimLightData_l34e22c, field_0xe8) == 0xe8, "layout");
static_assert(__builtin_offsetof(UnkAimLightData_l34e22c, flags) == 0x1b8, "layout");

struct UnkAimLightHolder_l34e22c {
    u8 pad_0x0[0x78];
    UnkAimLightData_l34e22c* data;  // 0x78
    u8 pad_0x80[0x14];
    f32 field_0x94;                 // 0x94
};

struct UnkAimLight_l34e22c {
    u8 pad_0x0[0x20];
    u8 node[0x118];                     // 0x20
    UnkAimLightHolder_l34e22c* holder;  // 0x138

    void Show(bool value) { fn_710020c8ac(node, value); }
    void SetColor(const CVector4D& color) { base::math::Assign(holder->data->color, Positive_l34e22c(color)); }
    void SetDirection(const Vector3& direction) {
        UnkAimLightHolder_l34e22c* light_holder = holder;
        UnkAimLightData_l34e22c* data = light_holder->data;
        data->direction = direction;
        data->flags[0] = 1;
        fn_71001bdc3c(light_holder);
    }
    void SetPosition(const Vector3& position) {
        fn_710020ca64(reinterpret_cast<UnkMatrixNode*>(node), &position);
    }
    void SetField94(f32 value) {
        UnkAimLightHolder_l34e22c* light_holder = holder;
        light_holder->field_0x94 = value;
        light_holder->data->field_0xe8 = value;
    }
    void SetRadius(f32 value) { fn_710020c9ac(node, value); }
    void SetField7c(u32 value) { holder->data->field_0x7c = value; }
};

struct UnkAimLightSelf_l34e22c {
    u8 pad_0x0[0x4f8];
    base::math::Vector3 from;  // 0x4f8
    base::math::Vector3 to;    // 0x504
    u8 pad_0x510[0x18];
    bool enabled;   // 0x528
    u8 pad_0x529[0x427];
    UnkAimLight_l34e22c* light;      // 0x950
    base::color::CColor4F color;     // 0x958
};
static_assert(__builtin_offsetof(UnkAimLightSelf_l34e22c, light) == 0x950, "layout");

static inline char* LightManager() {
    if (!g_unk_71726b1688) {
        void* p = AllocateObject(0x198, 0x3f);
        fn_7100359118(p);
        g_unk_71726b1688 = p;
    }
    return static_cast<char*>(g_unk_71726b1688);
}

void fn_710034e22c(UnkAimLightSelf_l34e22c* self) {
    bool enabled = self->enabled;
    UnkAimLight_l34e22c* light = self->light;
    if (enabled) {
        if (!light) {
            self->light = reinterpret_cast<UnkAimLight_l34e22c*>(fn_7100e0b9a0(LightManager()));
            fn_710020c4b8(reinterpret_cast<UnkToggle*>(self->light->node), false);
            self->light->holder->data->flags[5] = 0;
            light = self->light;
        }
        light->SetColor(fn_7100030878(&self->color));
        self->light->Show(true);
        const Vector3 direction = Normalized((self->to - self->from) * 0.5f);
        Vector3 position = self->to;
        self->light->SetDirection(direction * 50.0f);
        self->light->SetPosition(position);
        self->light->SetField94(10.0f);
        self->light->SetRadius(22.0f);
        self->light->SetField7c(0);
    } else if (light) {
        light->Show(false);
        fn_7100e0bf48(LightManager(), reinterpret_cast<UnkListedObj*>(self->light));
        self->light = nullptr;
    }
}
