// CChozoCommanderAIComponent's unit (tools/tu_map.py unit 665): when the commander's tunable flag
// (+0x2a of g_tunable_char_class_chozo_commander_ai_component) is on and the owner's (+0x30) +0x278 object points at this
// component's part at +0x14bf0 (through its +0x1a0), hands that part to fn_710042eb58.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/ReflectedAttributes.h"
#include "game/CCharClassChozoCommanderAIComponent.h"
#include "types.h"

struct UnkPart665;
void fn_710042eb58(UnkPart665* part, void* arg);

struct UnkLink665 {
    u8 pad_0x0[0x1a0];
    UnkPart665* part;  // 0x1a0
};

struct UnkOwner665 {
    u8 pad_0x0[0x278];
    UnkLink665* link;  // 0x278
};

struct UnkTunableFlags665 {
    u8 pad_0x0[0x2a];
    bool field_0x2a;
};

struct UnkComponent665 {
    u8 pad_0x0[0x30];
    UnkOwner665* owner;  // 0x30
    u8 pad_0x38[0x14bf0 - 0x38];
    u8 field_0x14bf0[1];  // the part fn_710042eb58 is handed
};

// `arg` (x1) reaches fn_710042eb58's tail call untouched in the original (tools/forwarded_args.py).
void CChozoCommanderAIComponent_ForwardToActiveKiCounterAttack(UnkComponent665* self, void* arg) {
    if (!reinterpret_cast<const UnkTunableFlags665*>(&g_tunable_char_class_chozo_commander_ai_component)->field_0x2a) {
        return;
    }
    UnkLink665* link = self->owner->link;
    if (link == nullptr) {
        return;
    }
    UnkPart665* part = reinterpret_cast<UnkPart665*>(self->field_0x14bf0);
    if (link->part == part) {
        fn_710042eb58(part, arg);
    }
}
