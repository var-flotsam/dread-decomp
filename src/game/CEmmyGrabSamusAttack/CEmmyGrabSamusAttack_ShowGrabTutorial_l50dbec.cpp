// CEmmyGrabSamusAttack's unit: when the tutorial flag is set and the game manager has a tutorial
// composition, shows the grab tutorial, logs its message, starts two animation actions and sends a
// property bag to the camera holder.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s7/PropertyBagS7.h"
#include "base/UnkDestructors.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/CAnimationComponent.h"
#include "game/CCameraComponent.h"
#include "game/CChozoCommanderAIComponent.h"
#include "game/GUI/CTutorialComposition.h"
#include "game/UnkActor.h"
#include "game/UnkCameraCtrl.h"
#include "game/UnkGameManager.h"
#include "game/UnkGuiRoot.h"
#include "types.h"

using base::global::CStrId;

struct UnkTutorialComposition;
struct UnkMlogMessage_b42a1;

__attribute__((visibility("hidden"))) extern u8 g_unk_71726de5a8[];
__attribute__((visibility("hidden"))) extern u8 g_unk_71726de5d8[];

struct UnkMlogMessage_l50dbec {
    u32 kind;
    CStrId text;
    base::global::CRntVector<base::UnkStrIdMember> args;

    UnkMlogMessage_l50dbec(u32 k, CStrId t) : kind(k), text(t), args(0xc) {}
};

struct UnkTutorialHolder_l50dbec {
    u8 pad_0x0[0x10];
    UnkTutorialComposition* composition;  // 0x10
};

struct UnkAnimOwner_l50dbec {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;  // 0x220
};

struct UnkEmmyGrab_l50dbec {
    u8 pad_0x0[8];
    UnkAnimOwner_l50dbec* owner;  // 0x8
    u8 pad_0x10[0x780];
    bool tutorialEnabled;  // 0x790
};

// The game manager's mission log, and the camera controller's key list.
struct UnkManagerLog_l50dbec {
    u8 pad_0x0[0x2128];
    u8 log[8];  // 0x2128
};
struct UnkTutorialCamera_l50dbec {
    u8 pad_0x0[0x5a8];
    u8 keys[8];  // 0x5a8
};

void fn_710050dbec(UnkEmmyGrab_l50dbec* self) {
    if (!self->tutorialEnabled)
        return;
    UnkTutorialHolder_l50dbec* holder = static_cast<UnkTutorialHolder_l50dbec*>(g_unk_7101d47310->field_0x2270);
    if (!holder)
        return;
    UnkTutorialComposition* composition = holder->composition;
    if (!composition)
        return;
    static CStrId s_tutorial("#CAVE_EMMY_PROTO_GRAB_TUTO", true);
    fn_7100b88f10(composition, &s_tutorial);
    UnkMlogMessage_l50dbec message(2, CStrId("#MLOG_TUTO_EMMY_GRAB", true));
    fn_7100456b7c(reinterpret_cast<UnkManagerLog_l50dbec*>(g_unk_7101d47310)->log,
                  reinterpret_cast<const UnkMlogMessage_b42a1*>(&message));
    fn_710117ab64(self->owner->animation, true, g_unk_71726de5a8);
    UnkAnimOwner_l50dbec* other = reinterpret_cast<UnkAnimOwner_l50dbec*>(fn_7100d7c990(reinterpret_cast<UnkActor*>(self->owner)));
    if (other)
        fn_710117ab64(other->animation, true, g_unk_71726de5a8);
    CCameraComponent* receiver = fn_7100defcec(g_unk_7101d47310);
    if (receiver) {
        {
        PropertyBag bag;
        fn_710033187c(&bag, GameManagerIdTable().field_0xf60, 0.0f);
        fn_710033187c(&bag, GameManagerIdTable().field_0x1490, 0.0f);
        fn_710050f4ac(&bag, GameManagerIdTable().field_0x14e8, false);
        fn_710050f4ac(&bag, GameManagerIdTable().field_0x14f0, true);
        fn_710050f4ac(&bag, GameManagerIdTable().field_0x1d40, true);
        fn_710050f4ac(&bag, GameManagerIdTable().field_0x1dd0, true);
        fn_710050f4ac(&bag, GameManagerIdTable().field_0x1680, true);
        fn_710050f4ac(&bag, GameManagerIdTable().field_0x508, false);
        fn_710050e4dc(&bag, GameManagerIdTable().field_0x7d8, g_empty_text);
        fn_71010e560c(receiver, &bag, reinterpret_cast<void*>(self->owner), g_unk_71726de5d8, UnkBagPair(), UnkBagPair());
        }
        UnkCameraCtrl* ctrl = fn_71010e389c(receiver, &GameManagerIdTable().field_0x7c8);
        if (ctrl && ctrl->vf_0x0() == fn_71010e7f90())
            fn_710002fd10(reinterpret_cast<UnkGuiKeyList*>(reinterpret_cast<UnkTutorialCamera_l50dbec*>(ctrl)->keys),
                          reinterpret_cast<CStrId*>(g_unk_71726de5a8));
    }
    message.args.Free();
}
