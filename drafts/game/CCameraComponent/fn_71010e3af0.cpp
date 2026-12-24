// CCameraComponent's unit (tools/tu_map.py unit 2691): the component's update. Counts down its
// lifetime, drops the cameras at the front of its queue that have finished (applying their final
// view), blends the field of view towards the current camera's, updates it and its modifiers and
// hands the resulting view to the scene object. Names and layouts are placeholders.
#include "base/UnkAtExit.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CActorComponent.h"
#include "game/CCameraComponent.h"
#include "game/CCameraCtrl.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU131.h"
#include "game/UnkTU39.h"
#include "reflected/CCameraComponent.h"
#include "reflected/CCameraCtrl.h"
#include "types.h"

using base::global::CStrId;

struct UnkUnit282Widget;
void fn_7100205f98(UnkUnit282Widget* self, f32 x, f32 y, f32 z, void* key);
void fn_7100145388(void* scene, void* value);

struct UnkCamVec3_l0e3af0 {
    u32 x, y, z;
};

// The camera's view: a placement, an orientation, a position and three settings.
struct UnkCamView_l0e3af0 {
    UnkCamVec3_l0e3af0 placement;    // +0x0, fn_7100145388 / fn_7100205f98
    UnkCamVec3_l0e3af0 orientation;  // +0xc, fn_71001453c4
    UnkCamVec3_l0e3af0 position;     // +0x18
    f32 fov;                         // +0x24
    u32 field_0x28;
    f32 field_0x2c;
};

struct UnkCamSceneSub_l0e3af0 {
    u8 pad_0x0[0x90];
    u32 field_0x90;
    u8 pad_0x94[0x88];
    UnkCamVec3_l0e3af0 position;  // +0x11c
    u8 pad_0x128[0x156];
    bool locked;  // +0x27e
};
static_assert(__builtin_offsetof(UnkCamSceneSub_l0e3af0, position) == 0x11c, "layout");
static_assert(__builtin_offsetof(UnkCamSceneSub_l0e3af0, locked) == 0x27e, "layout");

void fn_71001bab1c(UnkCamSceneSub_l0e3af0* sub, f32 value);

struct UnkCamScene_l0e3af0 {
    u8 pad_0x0[0x20];
    u8 xform[0xfb];
    bool dirty;  // +0x11b
    u8 pad_0x11c[0x14];
    UnkCamSceneSub_l0e3af0* sub;  // +0x130

    void SetField90(u32 v) {
        sub->field_0x90 = v;
        dirty = true;
    }
    void SetScale(f32 v) {
        fn_71001bab1c(sub, v);
        dirty = true;
    }
};
static_assert(__builtin_offsetof(UnkCamScene_l0e3af0, sub) == 0x130, "layout");

struct UnkCamera_l0e3af0 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void Finish();  // vf_0x38
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void Update(f32 dt);  // vf_0x58
    virtual bool IsDone();        // vf_0x60
    virtual void vf_0x68();
    virtual void vf_0x70();
    virtual void Remove();  // vf_0x78
    virtual void vf_0x80();
    virtual void vf_0x88();
    virtual void vf_0x90();
    virtual void vf_0x98();
    virtual void vf_0xa0();
    virtual void vf_0xa8();
    virtual void vf_0xb0();
    virtual f32 GetFov();  // vf_0xb8

    u8 pad_0x8[0x10];
    void* field_0x18;
    u8 pad_0x20[0x18];
    UnkCamView_l0e3af0 view;  // +0x38
    u8 pad_0x68[0x5c];
    f32 fov;  // +0xc4
};
static_assert(__builtin_offsetof(UnkCamera_l0e3af0, fov) == 0xc4, "layout");

struct UnkCamModifier_l0e3af0 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void Apply(f32 dt, UnkCamScene_l0e3af0* scene, UnkCamVec3_l0e3af0* placement,
                       UnkCamVec3_l0e3af0* orientation, f32* fov, u32* field_0x28);  // vf_0x30
    virtual bool IsDone();  // vf_0x38
    virtual void vf_0x40();
    virtual void Destroy();  // vf_0x48
};

template <class T>
struct UnkCamNode_l0e3af0 {
    T* value;
    UnkCamNode_l0e3af0* next;
};

template <class T>
struct UnkCamList_l0e3af0 {
    typedef UnkCamNode_l0e3af0<T> Node;
    void* vtable;
    u32 count;
    Node* head;
    Node* tail;
    base::IAllocator* allocator;

    // Unlinks and frees `node`; returns the node after it, or null when it is not in the list.
    Node* Erase(Node* node) {
        Node* prev = nullptr;
        for (Node* n = head; n;) {
            Node* next = n->next;
            if (n == node) {
                if (prev) {
                    prev->next = next;
                    if (tail == node)
                        tail = prev;
                } else {
                    head = next;
                }
                if (--count == 0) {
                    head = nullptr;
                    tail = nullptr;
                }
                allocator->Free(node);
                return next;
            }
            prev = n;
            n = next;
        }
        return nullptr;
    }
};

static inline UnkCamScene_l0e3af0* Scene(const CCameraComponent* self) {
    return static_cast<UnkCamScene_l0e3af0*>(self->field_0x40);
}

// The id table's slot at +0x1080 (the header has no member for it yet).
inline const CStrId& CameraStateId_l0e3af0() {
    static UnkGameManagerIdTable s_table asm("g_unk_7101d552d0");
    return *reinterpret_cast<const CStrId*>(reinterpret_cast<const u8*>(&s_table) + 0x1080);
}

// The game manager's time scale at +0x6a4 (the header has no member for it yet).
static inline f32 TimeScale_l0e3af0(const UnkGameManager* mgr) {
    return *reinterpret_cast<const f32*>(reinterpret_cast<const u8*>(mgr) + 0x6a4);
}

void fn_71010e3af0(CCameraComponent* self, f32 dt) {
    auto& cameras = reinterpret_cast<UnkCamList_l0e3af0<UnkCamera_l0e3af0>&>(self->field_0x50);
    auto& modifiers = reinterpret_cast<UnkCamList_l0e3af0<UnkCamModifier_l0e3af0>&>(self->field_0xa8);
    if (!fn_710024fbc8(self))
        return;
    if (self->field_0xc24 > 0.0f) {
        self->field_0xc24 -= dt;
        if (self->field_0xc24 <= 0.0f) {
            fn_710024fa0c(reinterpret_cast<UnkStruct_710024fa0c*>(self), false);
            return;
        }
    }
    if (self->bIgnoreSlomo)
        dt /= TimeScale_l0e3af0(g_unk_7101d47310);
    if (!self->field_0x40)
        return;

    if (self->field_0x270) {
        CCameraCtrl** it = self->field_0x80.Find(CameraStateId_l0e3af0());
        if (it != self->field_0x80.End() && (*it)->bEnabled)
            fn_71010e41e0(self, *it, false);
    }

    // Drop the finished cameras at the front of the queue, applying the view of each.
    typedef UnkCamList_l0e3af0<UnkCamera_l0e3af0>::Node CamNode;
    CamNode* node = cameras.head;
    if (!node)
        return;
    UnkCamera_l0e3af0* camera;
    bool dropped = false;
    for (;;) {
        camera = node->value;
        if (camera) {
            if (!camera->IsDone()) {
                if (dropped)
                    fn_71010ed948(reinterpret_cast<UnkCam_l450950*>(camera), self->field_0x40, false);
                break;
            }
            if (camera->field_0x18) {
                UnkCamVec3_l0e3af0 placement = camera->view.placement;
                UnkCamVec3_l0e3af0 orientation = camera->view.orientation;
                UnkCamScene_l0e3af0* scene = Scene(self);
                if (!scene->sub->locked) {
                    UnkCamVec3_l0e3af0 position = camera->view.position;
                    u32 field_0x28 = camera->view.field_0x28;
                    f32 scale = camera->view.field_0x2c;
                    fn_7100145388(scene, &placement);
                    fn_71001453c4(static_cast<UnkSceneObj_71010e2278*>(self->field_0x40),
                                  reinterpret_cast<UnkArg2_71010e2278*>(&orientation));
                    scale = scale > 1.0f ? scale : 1.0f;
                    Scene(self)->sub->position = position;
                    Scene(self)->SetField90(field_0x28);
                    Scene(self)->SetScale(scale);
                }
                camera->Finish();
            }
            node->value->Remove();
            node = cameras.Erase(node);
            dropped = true;
        } else {
            node = cameras.Erase(node);
        }
        if (!node) {
            if (!camera)
                return;
            break;
        }
    }

    // Blend the field of view towards the camera's.
    self->field_0x26c -= dt;
    f32 target;
    if (camera->fov > 0.0f) {
        target = camera->fov;
    } else if (self->field_0x26c > 0.0f) {
        target = self->field_0x268;
    } else if (camera->GetFov() > 0.0f) {
        target = camera->GetFov();
    } else {
        target = self->fDefaultInterp;
        self->field_0x26c = 0.0f;
    }
    if (self->fCurrentInterpChangeSpeed >= 0.0f) {
        f32 t = dt * self->fCurrentInterpChangeSpeed;
        f32 k = t > 0.0f ? (!(t >= 1.0f) ? t : 1.0f) : 0.0f;
        target = self->fCurrentInterp + k * (target - self->fCurrentInterp);
    }
    self->fCurrentInterp = target;

    // Update the front camera until it stays at the front.
    for (;;) {
        camera->Update(dt);
        CamNode* head = cameras.head;
        UnkCamera_l0e3af0* front = head ? head->value : nullptr;
        if (camera == front)
            break;
        camera = head->value;
    }

    UnkCamVec3_l0e3af0 placement = camera->view.placement;
    UnkCamVec3_l0e3af0 orientation = camera->view.orientation;
    UnkCamVec3_l0e3af0 position = camera->view.position;
    f32 fov = camera->view.fov;
    u32 field_0x28 = camera->view.field_0x28;
    f32 scale = camera->view.field_0x2c;
    if (modifiers.count != 0) {
        typedef UnkCamList_l0e3af0<UnkCamModifier_l0e3af0>::Node ModNode;
        for (ModNode* m = modifiers.head; m;) {
            UnkCamModifier_l0e3af0* modifier = m->value;
            modifier->Apply(dt, Scene(self), &placement, &orientation, &fov, &field_0x28);
            if (modifier->IsDone()) {
                m = modifiers.Erase(m);
                modifier->Destroy();
            } else {
                m = m->next;
            }
        }
    }

    UnkCamScene_l0e3af0* scene = Scene(self);
    if (scene->sub->locked)
        return;
    f32 y = fn_7100030dec(reinterpret_cast<UnkFloatList_b46a1*>(&self->field_0xf0));
    f32 z = fn_7100030dec(reinterpret_cast<UnkFloatList_b46a1*>(&self->field_0x1a8));
    fn_7100205f98(reinterpret_cast<UnkUnit282Widget*>(scene->xform), fov, y, z, &placement);
    fn_71001453c4(static_cast<UnkSceneObj_71010e2278*>(self->field_0x40),
                  reinterpret_cast<UnkArg2_71010e2278*>(&orientation));
    scale = scale > 1.0f ? scale : 1.0f;
    Scene(self)->sub->position = position;
    Scene(self)->SetField90(field_0x28);
    Scene(self)->SetScale(scale);
}
