// Unit 2557: the loading screen's set-up: it creates its scene object (at +8) and aims it, creates the white
// fade texture (at +0x20) and puts it on layer 3, then builds the tips' labels. Names and layouts are placeholders.
#include "base/UnkDefaultAllocator.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "base/global/StrIdInline.h"
#include "game/UnkFadeTarget.h"
#include "game/UnkRenderManager.h"
#include "game/UnkTU2557.h"
#include "types.h"

struct UnkToggle;
struct UnkLoadingTips;

struct UnkAimPos {
    f32 x, y, z;
};

struct UnkAimSub {
    u8 pad_0x0[0x27e];
    bool field_0x27e;
};

struct UnkAimScene {
    u8 pad_0x0[0x11b];
    bool field_0x11b;
    u8 pad_0x11c[0x14];
    UnkAimSub* field_0x130;
};
static_assert(__builtin_offsetof(UnkAimScene, field_0x130) == 0x130, "UnkAimScene placeholder layout");

struct UnkLoadingScreen_e0f984 {
    u8 pad_0x0[0x8];
    UnkAimScene* scene;
    u8 pad_0x10[0x10];
    UnkFadeTarget* fade;
    u8 pad_0x28[0x1a0];
    u8 field_0x1c8[0x20];
};
static_assert(__builtin_offsetof(UnkLoadingScreen_e0f984, field_0x1c8) == 0x1c8, "UnkLoadingScreen placeholder layout");

void fn_7100145388(void* scene, void* value);
void fn_7100145400(void* scene, void* value);
void fn_71001bab1c(void* sub, f32 scale);
void fn_710014543c(void* scene, bool enabled);
void fn_710020a094(void* node, u32 layer);
void fn_7100209f60(UnkToggle* node, bool on);
void fn_7100218a04(UnkRenderManager* render, void (*creator)());
void fn_7100e0f660();
void fn_7100e0fc00(UnkLoadingTips* self);

void fn_7100e0f984(UnkLoadingScreen_e0f984* self) {
    {
        UnkRenderManager* first = g_unk_7101d47300;
        UnkSceneObj_71010e2278* obj = nullptr;
        fn_7100e13928(first->field_0x218, nullptr, &obj, &g_empty_str_id);
        fn_7100219ae0(first, reinterpret_cast<UnkSceneNode*>(obj ? reinterpret_cast<u8*>(obj) + 8 : nullptr), 3);
        self->scene = reinterpret_cast<UnkAimScene*>(obj);
    }

    {
        UnkAimPos pos;
        pos.x = 0.0f;
        pos.y = 0.0f;
        pos.z = 1000.0f;
        fn_7100145388(self->scene, &pos);
    }
    {
        UnkAimPos pos;
        pos.x = 0.0f;
        pos.y = 0.0f;
        pos.z = 0.0f;
        fn_7100145400(self->scene, &pos);
    }
    UnkAimScene* scene = self->scene;
    fn_71001bab1c(scene->field_0x130, 600.0f);
    scene->field_0x11b = true;
    self->scene->field_0x130->field_0x27e = true;
    self->scene->field_0x11b = true;
    fn_710014543c(self->scene, false);

    UnkRenderManager* render = g_unk_7101d47300;
    {
        base::global::CFilePathStrId path(base::global::StrIdInline(), "gui/textures/white.bctex", true);
        UnkFadeTarget* node = nullptr;
        fn_7100e13abc(render->field_0x218, &path, &node, &g_empty_str_id);
        fn_7100219ae0(render, reinterpret_cast<UnkSceneNode*>(node), 3);
        self->fade = node;
    }
    fn_710020a094(self->fade->node, static_cast<u32>(-50000));
    fn_7100209f60(reinterpret_cast<UnkToggle*>(self->fade->node), true);

    fn_7100218a04(g_unk_7101d47300, fn_7100e0f660);
    fn_7100e0fc00(reinterpret_cast<UnkLoadingTips*>(self));
    fn_71000668f8(reinterpret_cast<nn::os::MutexType*>(self->field_0x1c8));
}
