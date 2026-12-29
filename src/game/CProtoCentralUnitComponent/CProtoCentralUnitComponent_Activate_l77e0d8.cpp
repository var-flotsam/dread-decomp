// CProtoCentralUnitComponent's unit (tools/tu_map.py unit 1181): the activation. After the central unit's
// own (fn_7100775fe0), the entity linked at +0xa00 is played a fixed animation id through its character
// class (+0x220) unless it already plays it, and its weak target gets the same id (fn_71009c0f1c).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CNavMeshItemComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkResolvedLink.h"
#include "game/UnkTU372.h"
#include "game/UnkActionSend.h"
#include "types.h"

struct UnkWeakTarget;
struct UnkCentralUnit_l775fe0;

void fn_7100775fe0(UnkCentralUnit_l775fe0* self, s32 mode);

struct UnkProtoLinked_l77e0d8 {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* character;  // 0x220
};

struct UnkProtoCentralUnit_l77e0d8 {
    u8 pad_0x0[0xa00];
    UnkResolvedLink<UnkWeakTarget> link;  // 0xa00
};

void fn_710077e0d8(UnkProtoCentralUnit_l77e0d8* self, s32 mode) {
    fn_7100775fe0(reinterpret_cast<UnkCentralUnit_l775fe0*>(self), mode);
    UnkProtoLinked_l77e0d8* linked = reinterpret_cast<UnkProtoLinked_l77e0d8*>(self->link.Target());
    if (!linked)
        return;
    const u64 id = 0x6909d27d2c787fba;
    if (UnkAnimationComponent* character = linked->character) {
        if (!fn_710117ae38(character, id, false))
            UnkSendAction(reinterpret_cast<UnkProtoLinked_l77e0d8*>(self->link.Resolve()->target)->character,
                          0xa0e33be014f44bd7, 0xf4061ff25a2163d6, 0,
                          base::global::timeline::AllLayers().bits);
    }
    if (void* target = fn_71002b3b84(self->link.Target()))
        fn_71009c0f1c(target, id);
}
