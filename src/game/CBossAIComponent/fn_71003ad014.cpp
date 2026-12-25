// Sets a camera-control flag held in an object's tail state. Clearing it runs the pending
// step; if the flag changed, the object is notified (vf_0x830) and a boss camera control found
// through the id table is told the new state.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkClassGetters.h"
#include "game/CBossAIComponent.h"
#include "game/CCameraComponent.h"
#include "game/UnkCameraCtrl.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "types.h"

struct UnkCameraTarget {
    u8 pad_0x0[0x513];
    u8 field_0x513;
};

struct UnkCameraState {
    u8 field_0x0;
    u8 pad_0x1[7];
    u8 field_0x8;
    u8 pad_0x9[0x27];
    UnkCameraTarget* field_0x30;
};

struct UnkCameraOwner {
    void** vtable;
    u8 pad_0x8[0x28];
    void* field_0x30;
    u8 pad_0x38[0x148d8 - 0x38];
    UnkCameraState field_0x148d8;

    void vf_0x830() { reinterpret_cast<void (*)(UnkCameraOwner*)>(vtable[0x830 / 8])(this); }
    UnkCameraState* state() { return &field_0x148d8; }
};

void CBossCameraCtrl_AddTarget(UnkCameraCtrl* ctrl, void* arg);
void fn_7100750948(UnkCameraCtrl* ctrl, void* arg);

void fn_71003ad014(UnkCameraOwner* self, bool flag) {
    UnkCameraState* st = self->state();
    u8 want = flag;
    if (!flag && st->field_0x8) {
        UnkCameraTarget* target = st->field_0x30;
        st->field_0x8 = 0;
        if (target->field_0x513)
            fn_71003ad174(self, 0);
    }
    if (st->field_0x0 != want) {
        st->field_0x0 = want;
        self->vf_0x830();
        CCameraComponent* holder = fn_7100defcec(g_unk_7101d47310);
        if (holder) {
            UnkCameraCtrl* ctrl = fn_71010e389c(holder, &GameManagerIdTable().field_0x998);
            if (ctrl && ctrl->vf_0x0() == fn_710074eca8()) {
                if (st->field_0x0)
                    CBossCameraCtrl_AddTarget(ctrl, self->field_0x30);
                else
                    fn_7100750948(ctrl, self->field_0x30);
            }
        }
    }
}
