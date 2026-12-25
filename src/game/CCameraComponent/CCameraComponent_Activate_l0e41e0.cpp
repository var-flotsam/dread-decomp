// CCameraComponent's unit (tools/tu_map.py unit 2691): makes a camera controller the active one.
// +0x98 is set on every registered controller; a controller not on top yet has it cleared when the
// change is immediate, and is (re)inserted into the
// component's stack by priority, the one it displaces is suspended (and dropped when it asks to
// be), and when the change is immediate the scene camera takes the new top's settings.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CCameraComponent.h"
#include "game/CCameraCtrl.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU131.h"
#include "game/UnkTU244.h"
#include "game/UnkTU2656.h"
#include "reflected/CCameraComponent.h"
#include "types.h"

struct UnkCam_b0258i;
struct UnkScreenFadeState_b48a3;
void fn_71001b7d80(UnkCam_b0258i* self, f32 fov);

// A camera controller as the stack sees it.
struct UnkCamCtrl_l0e41e0 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();  // activated
    virtual void vf_0x38();  // suspended
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60();
    virtual void vf_0x68();
    virtual void vf_0x70();
    virtual void vf_0x78();  // removed
    virtual void vf_0x80();
    virtual void vf_0x88();  // resumed

    u8 pad_0x8[0x20];
    s32 priority;  // 0x28
    u8 pad_0x2c[0x9];
    bool drop_when_covered;  // 0x35
    u8 pad_0x36[0x2];
    u8 field_0x38[0xc];
    u8 field_0x44[0xc];
    u32 field_0x50[3];
    f32 fov;  // 0x5c
    u32 field_0x60;
    f32 field_0x64;
    u8 pad_0x68[0x30];
    bool field_0x98;
};
static_assert(__builtin_offsetof(UnkCamCtrl_l0e41e0, field_0x98) == 0x98, "layout");

void fn_71010ee048(UnkCamCtrl_l0e41e0* ctrl);

// The render camera the scene camera drives.
struct UnkRenderCam_l0e41e0 {
    u8 pad_0x0[0x90];
    u32 field_0x90;
    u8 pad_0x94[0x88];
    u32 field_0x11c[3];
};

// The scene camera: setting a value marks it changed.
struct UnkSceneCam_l0e41e0 {
    u8 pad_0x0[0x11b];
    bool changed;  // 0x11b
    u8 pad_0x11c[0x14];
    UnkRenderCam_l0e41e0* render;  // 0x130

    UnkCam_b0258i* Render() { return reinterpret_cast<UnkCam_b0258i*>(render); }
    void SetFov(f32 fov) {
        fn_71001b7d80(Render(), fov);
        changed = true;
    }
    void SetField0x90(u32 value) {
        render->field_0x90 = value;
        changed = true;
    }
    void SetValue(f32 value) {
        fn_71001bab1c(Render(), value);
        changed = true;
    }
};

using CtrlList = base::LinkedList<CCameraCtrl*>;

// Inserts `ctrl` before `pos` (UnkSList::InsertBefore, out of line).
void fn_71010e7c0c(CtrlList* stack, UnkCamCtrl_l0e41e0* const* ctrl, CtrlList::Node* pos);

static inline UnkCamCtrl_l0e41e0* Ctrl(const CtrlList::Node* node) {
    return reinterpret_cast<UnkCamCtrl_l0e41e0*>(node->value);
}

void fn_71010e41e0(CCameraComponent* self, CCameraCtrl* entry, bool flag) {
    UnkCamCtrl_l0e41e0*& ctrl = reinterpret_cast<UnkCamCtrl_l0e41e0*&>(entry);
    bool now = flag || fn_7101053a0c(g_unk_7101d47310->field_0x1040) ||
               fn_7101053a1c(reinterpret_cast<UnkScreenFadeState_b48a3*>(g_unk_7101d47310->field_0x1040), 0.0f);
    for (CCameraCtrl** it = self->ctrls.values; it != self->ctrls.values + self->ctrls.count; ++it)
        reinterpret_cast<UnkCamCtrl_l0e41e0*>(*it)->field_0x98 = true;

    CtrlList& stack = self->ctrls_by_priority;
    UnkSceneCam_l0e41e0*& scene = reinterpret_cast<UnkSceneCam_l0e41e0*&>(self->camera);
    if (stack.first && Ctrl(stack.first) == ctrl) {
        if (!now) {
            fn_71010ee048(ctrl);
            return;
        }
        if (ctrl) {
            ctrl->vf_0x88();
            fn_7100145388(scene, ctrl->field_0x38);
            fn_71001453c4(reinterpret_cast<UnkSceneObj_71010e2278*>(scene),
                          reinterpret_cast<UnkArg2_71010e2278*>(ctrl->field_0x44));
            scene->SetValue(ctrl->field_0x64);
        }
    } else {
        ctrl->field_0x98 = !now;
        CtrlList::Node* node = stack.first;
        for (; node; node = node->next)
            if (Ctrl(node) == ctrl)
                break;
        if (node) {
            if (ctrl)
                ctrl->vf_0x78();
            stack.Remove(node);
        }
        if (stack.count == 0) {
            stack.PushFront(entry);
            ctrl->vf_0x30();
            fn_71010ed948(reinterpret_cast<UnkCam_l450950*>(ctrl), scene, true);
            ctrl->vf_0x70();
        } else {
            CtrlList::Node* pos = stack.first;
            UnkCamCtrl_l0e41e0* below = nullptr;
            for (; pos; pos = pos->next) {
                below = Ctrl(pos);
                if (below && below->priority <= ctrl->priority)
                    break;
            }
            if (!pos) {
                ctrl->vf_0x70();
                stack.PushBack(entry);
            } else {
                ctrl->vf_0x30();
                if (pos == stack.first) {
                    below->vf_0x38();
                    ctrl->vf_0x70();
                    fn_71010e7c0c(&stack, &ctrl, pos);
                    fn_71010ed948(reinterpret_cast<UnkCam_l450950*>(ctrl), scene, true);
                    if (below->drop_when_covered) {
                        below->vf_0x78();
                        stack.Remove(pos);
                    }
                } else {
                    ctrl->vf_0x70();
                    fn_71010e7c0c(&stack, &ctrl, pos);
                }
            }
        }
    }

    if (now && scene && stack.count != 0 && Ctrl(stack.first) == ctrl) {
        fn_7100145388(scene, ctrl->field_0x38);
        fn_71001453c4(reinterpret_cast<UnkSceneObj_71010e2278*>(scene),
                      reinterpret_cast<UnkArg2_71010e2278*>(ctrl->field_0x44));
        UnkRenderCam_l0e41e0* render = scene->render;
        render->field_0x11c[0] = ctrl->field_0x50[0];
        render->field_0x11c[1] = ctrl->field_0x50[1];
        render->field_0x11c[2] = ctrl->field_0x50[2];
        scene->SetFov(ctrl->fov);
        scene->SetField0x90(ctrl->field_0x60);
        scene->SetValue(ctrl->field_0x64);
    }
}
