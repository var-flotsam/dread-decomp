// CCharClassShowTutorialMessageEvent's unit (tools/tu_map.py): applies the event. Shows the tutorial named by the id at +0x10 on the
// game manager's tutorial composition (+0x2270) unless it is empty, then (unless the message id at +0x18 is empty) logs it as a
// kind 2 message to the game manager's callback set at +0x2128.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CChozoCommanderAIComponent.h"
#include "game/GUI/CTutorialComposition.h"
#include "game/UnkGameManager.h"
#include "types.h"

using base::global::CStrId;

struct UnkTutorialComposition;

struct UnkMlogMessage_b42a1;

struct UnkMlogMessage_ovb0139 {
    u32 kind;
    base::global::CStrId text;
    base::global::CRntVector<base::UnkStrIdMember> args;

    UnkMlogMessage_ovb0139(u32 k, const CStrId& t) : kind(k), text(t), args(0xc) {}
    inline ~UnkMlogMessage_ovb0139() { args.Free(); }
};

struct UnkTutorialHolder_ovb0139 {
    u8 pad_0x0[0x10];
    UnkTutorialComposition* composition;  // 0x10
};

struct UnkShowTutorialEvent_ovb0139 {
    u8 pad_0x0[0x10];
    CStrId tutorial;  // 0x10
    CStrId message;   // 0x18
};

void CCharClassShowTutorialMessageEvent_ShowTextAndLogMissionTuto(UnkShowTutorialEvent_ovb0139* self) {
    UnkGameManager* manager = g_unk_7101d47310;
    UnkTutorialHolder_ovb0139* holder = static_cast<UnkTutorialHolder_ovb0139*>(manager->field_0x2270);
    if (holder && holder->composition && self->tutorial.data != &g_string_pool->empty)
        fn_7100b88f10(holder->composition, &self->tutorial);
    if (self->message.data == &g_string_pool->empty)
        return;
    UnkMlogMessage_ovb0139 message(2, CStrId(self->message));
    fn_7100456b7c(reinterpret_cast<u8*>(g_unk_7101d47310) + 0x2128,
                  reinterpret_cast<const UnkMlogMessage_b42a1*>(&message));
}
