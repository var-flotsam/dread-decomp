// Sets the camera component up: creates its camera, then its 18 controllers, each named by a key from
// the id table, and adds them to its controllers by id.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s7/UnkHandleS7.h"
#include "../../game_s7/UnkPropS7.h"
#include "base/global/CStrId.h"
#include "game/CCameraComponent.h"
#include "game/UnkRenderManager.h"
#include "game/UnkTU131.h"
#include "game/UnkTU2557.h"
#include "game/UnkTU315.h"
#include "game/UnkTU39.h"
#include "game/UnkXformNode.h"
#include "reflected/CCameraComponent.h"

#include <new>

using namespace unk_handle;
using namespace unk_prop;

struct UnkArg1_71010e2278;
struct UnkArg2_71010e2278;

struct UnkCtrl_71010e2278 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual UnkRefPtr* GetHandleSlot();
    u8 unk_0x8[0x18];
    CStrId name;

    void Init(CCameraComponent* owner, const CStrId* key, UnkArg1_71010e2278* a1,
              UnkArg2_71010e2278* a2, f32 f0, f32 f1, f32 f2);  // fn_71010ed5d4
};

// The controllers, one type per constructor; the sizes are what the setup allocates.
#define CTRL(ctor, size, extra)                                     \
    struct UnkCtrl_##ctor : UnkCtrl_71010e2278 {                    \
        u8 unk_0x28[size - 0x28];                                   \
        UnkCtrl_##ctor(); /* fn_##ctor */                           \
        extra                                                       \
    };
CTRL(7100934724, 0x3c8, void SetField26c(f32 v) { *reinterpret_cast<f32*>(&unk_0x28[0x244]) = v; })
CTRL(71010f06bc, 0x2a0, )
CTRL(71010ef0ec, 0xc18, )
CTRL(71009ca94c, 0xbe8, )
CTRL(71010e81e8, 0x660, )
CTRL(7100a20b10, 0x330, )
CTRL(71009278cc, 0x338, )
CTRL(71007d324c, 0x200, )
CTRL(710074ef00, 0x358, )
CTRL(71007af56c, 0x1d8, )
CTRL(7100722124, 0x248, UnkRefPtr& Field228() { return *reinterpret_cast<UnkRefPtr*>(&unk_0x28[0x200]); })
CTRL(71009d63bc, 0x2f8, )
CTRL(71007e5dc0, 0x1d8, )
CTRL(71007977dc, 0x1e0, void SetField1d8(u8 v) { unk_0x28[0x1b0] = v; })
CTRL(710086e7c8, 0x208, )
CTRL(7100797cac, 0x300, )
#undef CTRL

struct UnkSceneBase_71010e2278 {
    virtual void vf_0x0();
};
struct UnkSceneXform_71010e2278 {
    u8 unk_0x0[0x10];
    // fn_7100205f98. Declared with the floats first: with the pointer first, the argument
    // copies come out in the other order. The real parameter order is unknown.
    void Set(f32 x, f32 y, f32 z, UnkArg1_71010e2278* a1);
};

// The camera the component drives.
struct UnkSceneObj_71010e2278 : UnkSceneBase_71010e2278, UnkSceneNode {
    UnkSceneXform_71010e2278 xform;
};

template <class T>
static inline T* Create(CCameraComponent* self, CStrId UnkGameManagerIdTable::*name, UnkArg1_71010e2278* a1,
                        UnkArg2_71010e2278* a2) {
    T* s = new (AllocateObject(sizeof(T), 5)) T;
    if (s)
        s->vf_0x18();
    s->Init(self, &(GameManagerIdTable().*name), a1, a2, self->default_fov, self->default_roll, self->depth);
    return s;
}

static inline void Add(CCameraComponent* self, UnkCtrl_71010e2278* s) {
    auto& controllers = self->ctrls;
    if (controllers.count == controllers.capacity)
        fn_71010e7a04(&controllers, controllers.count + controllers.step);
    // The name is copied as raw bytes, then retained: the original reloads the count after
    // the copy on both paths.
    CStrId* k = &controllers.keys[controllers.count];
    __builtin_memcpy(k, &s->name, sizeof(*k));
    if (&g_string_pool->empty != k->data)
        ++k->data->ref_count;
    controllers.values[controllers.count] = reinterpret_cast<CCameraCtrl*>(s);
    ++controllers.count;
}

void CCameraComponent_CreateSceneObjectAndControllers(CCameraComponent* self, UnkArg1_71010e2278* a1,
                                                      UnkArg2_71010e2278* a2, f32 x, f32 y, f32 z) {
    UnkRenderManager* mgr = g_unk_7101d47300;
    UnkSceneObj_71010e2278* scene = nullptr;
    fn_7100e13928(mgr->field_0x218, nullptr, &scene, &base::global::CStrId::Empty());
    fn_7100219ae0(mgr, scene, 0);
    self->camera = scene;
    scene->xform.Set(x, y, z, a1);
    fn_71001453c4(static_cast<UnkSceneObj_71010e2278*>(self->camera), a2);
    self->default_fov = x;
    self->default_roll = 0.0f;
    fn_7100030fc0(&self->near_values, g_unk_7172a045f0, y);
    fn_7100030fc0(&self->far_values, g_unk_7172a045f0 + 8, z);
    self->setup_fov = x;
    self->setup_near = y;
    self->setup_far = z;
    fn_7100219bb4(g_unk_7101d47300, static_cast<UnkSceneObj_71010e2278*>(self->camera), 0);

    auto* first = Create<UnkCtrl_7100934724>(self, &UnkGameManagerIdTable::field_0x17e0, a1, a2);
    first->SetField26c(85.0f);
    Add(self, first);
    Add(self, Create<UnkCtrl_71010f06bc>(self, &UnkGameManagerIdTable::field_0x1cf0, a1, a2));
    Add(self, Create<UnkCtrl_71010ef0ec>(self, &UnkGameManagerIdTable::field_0x1080, a1, a2));
    Add(self, Create<UnkCtrl_71009ca94c>(self, &UnkGameManagerIdTable::field_0x1c08, a1, a2));
    Add(self, Create<UnkCtrl_71010e81e8>(self, &UnkGameManagerIdTable::field_0x7c8, a1, a2));
    Add(self, Create<UnkCtrl_7100a20b10>(self, &UnkGameManagerIdTable::field_0x22a8, a1, a2));
    Add(self, Create<UnkCtrl_71009278cc>(self, &UnkGameManagerIdTable::field_0x1780, a1, a2));
    Add(self, Create<UnkCtrl_71007d324c>(self, &UnkGameManagerIdTable::field_0xee8, a1, a2));
    Add(self, Create<UnkCtrl_710074ef00>(self, &UnkGameManagerIdTable::field_0x998, a1, a2));
    Add(self, Create<UnkCtrl_71007af56c>(self, &UnkGameManagerIdTable::field_0xd78, a1, a2));
    {
        auto* s = Create<UnkCtrl_7100722124>(self, &UnkGameManagerIdTable::field_0x868, a1, a2);
        // Shares the first controller's handle, creating it if needed.
        SetRef(s->Field228(), Handle(first));
        Add(self, s);
    }
    Add(self, Create<UnkCtrl_71009d63bc>(self, &UnkGameManagerIdTable::field_0x1d30, a1, a2));
    Add(self, Create<UnkCtrl_71007e5dc0>(self, &UnkGameManagerIdTable::field_0x17e8, a1, a2));
    {
        auto* s = Create<UnkCtrl_71007977dc>(self, &UnkGameManagerIdTable::field_0x17f0, a1, a2);
        s->SetField1d8(3);
        Add(self, s);
    }
    {
        auto* s = Create<UnkCtrl_71007977dc>(self, &UnkGameManagerIdTable::field_0x17f8, a1, a2);
        s->SetField1d8(1);
        Add(self, s);
    }
    {
        auto* s = Create<UnkCtrl_71007977dc>(self, &UnkGameManagerIdTable::field_0x1800, a1, a2);
        s->SetField1d8(2);
        Add(self, s);
    }
    Add(self, Create<UnkCtrl_710086e7c8>(self, &UnkGameManagerIdTable::field_0x1380, a1, a2));
    Add(self, Create<UnkCtrl_7100797cac>(self, &UnkGameManagerIdTable::field_0xc10, a1, a2));
}
