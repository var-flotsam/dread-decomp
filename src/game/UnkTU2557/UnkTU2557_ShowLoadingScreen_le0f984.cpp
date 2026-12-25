// Unit 2557: the loading screen's set-up: its camera (+8), the white fade texture (+0x20) on layer 3 and the
// tips' labels.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDefaultAllocator.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "base/global/StrIdInline.h"
#include "game/UnkFadeTarget.h"
#include "game/UnkRenderManager.h"
#include "game/UnkTU131.h"
#include "game/UnkTU244.h"
#include "game/UnkTU2557.h"
#include "game/UnkTU286.h"
#include "game/UnkMinimapVec3.h"
#include "types.h"

using base::global::CFilePathStrId;

struct UnkToggle;
struct UnkLoadingTips;
struct UnkMinimapCamera;

void fn_7100145400(UnkMinimapCamera* camera, const UnkMinimapVec3* target);
void fn_7100209f60(UnkToggle* self, bool on);
void fn_7100218a04(UnkRenderManager* render, void (*creator)());
void fn_7100e0f660();
void fn_7100e0fc00(UnkLoadingTips* self);

struct UnkCameraSub_le0f984 {
    u8 pad_0x0[0x27e];
    bool field_0x27e;
};

struct UnkCameraBase_le0f984 {
    virtual void vf_0x0();
};

// A scene object: its node at +8.
struct UnkCamera_le0f984 : UnkCameraBase_le0f984, UnkSceneNode {
    u8 pad_0x20[0xfb];
    bool field_0x11b;
    u8 pad_0x11c[0x14];
    UnkCameraSub_le0f984* sub;  // 0x130

    void SetPosition(f32 x, f32 y, f32 z) {
        UnkMinimapVec3 position;
        position.x = x;
        position.y = y;
        position.z = z;
        fn_7100145388(this, &position);
    }
    void SetTarget(f32 x, f32 y, f32 z) {
        UnkMinimapVec3 target;
        target.x = x;
        target.y = y;
        target.z = z;
        fn_7100145400(reinterpret_cast<UnkMinimapCamera*>(this), &target);
    }
    void SetDistance(f32 distance) {
        fn_71001bab1c(sub, distance);
        field_0x11b = true;
    }
    void SetFlag() {
        sub->field_0x27e = true;
        field_0x11b = true;
    }
};
static_assert(__builtin_offsetof(UnkCamera_le0f984, sub) == 0x130, "UnkCamera_le0f984 layout");

struct UnkLoadingScreen_le0f984 {
    u8 pad_0x0[0x8];
    UnkCamera_le0f984* camera;
    u8 pad_0x10[0x10];
    UnkFadeTarget* fade;  // 0x20
    u8 pad_0x28[0x1a0];
    nn::os::MutexType mutex;  // 0x1c8
};
static_assert(__builtin_offsetof(UnkLoadingScreen_le0f984, mutex) == 0x1c8, "UnkLoadingScreen_le0f984 layout");

// CLEANUP(steering): inlining: the StrIdInline path constructor is inlined here (always_inline)
void fn_7100e0f984(UnkLoadingScreen* screen) {
    UnkLoadingScreen_le0f984* self = reinterpret_cast<UnkLoadingScreen_le0f984*>(screen);
    {
        UnkRenderManager* manager = g_unk_7101d47300;
        UnkCamera_le0f984* camera = nullptr;
        fn_7100e13928(manager->field_0x218, nullptr, reinterpret_cast<UnkSceneObj_71010e2278**>(&camera),
                      &g_empty_str_id);
        fn_7100219ae0(manager, camera, 3);
        self->camera = camera;
    }
    self->camera->SetPosition(0.0f, 0.0f, 1000.0f);
    self->camera->SetTarget(0.0f, 0.0f, 0.0f);
    self->camera->SetDistance(600.0f);
    self->camera->SetFlag();
    fn_710014543c(self->camera, false);

    {
        UnkRenderManager* render = g_unk_7101d47300;
        UnkFadeTarget* node;
        CFilePathStrId path(base::global::StrIdInline(), "gui/textures/white.bctex", true);
        node = nullptr;
        fn_7100e13abc(render->field_0x218, &path, &node, &g_empty_str_id);
        fn_7100219ae0(render, reinterpret_cast<UnkSceneNode*>(node), 3);
        self->fade = node;
    }
    fn_710020a094(self->fade->node, static_cast<u32>(-50000));
    fn_7100209f60(reinterpret_cast<UnkToggle*>(self->fade->node), true);

    fn_7100218a04(g_unk_7101d47300, fn_7100e0f660);
    fn_7100e0fc00(reinterpret_cast<UnkLoadingTips*>(self));
    fn_71000668f8(&self->mutex);
}
