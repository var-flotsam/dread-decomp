// Destructors (complete and deleting) in the CCharClassGoliathXAIComponent unit (vtable
// 0x7101a4b340): the members at +0x720 and +0x628 (fn_71005839ac, fn_71005835c0), then the base's
// vtable (0x7101a4c200), its member at +0x530 (fn_710058d990) and the base destructor fn_710041a230.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "game/CCharClassBossAIComponent.h"
#include "game/CCharClassGoliathAIComponent.h"
#include "game/CCharClassGoliathXAIComponent.h"
#include "types.h"

struct UnkGoliathXBase;
void fn_710058d990(void* self);
void fn_71005835c0(void* self);
void fn_71005839ac(void* self);

struct UnkGoliathXAI {
    void** vtable;
    u8 pad_0x8[0x528];
    u8 field_0x530[0xf8];
    u8 oGoliathXBurstProjectionBombsAttackDef[0xf8];
    u8 field_0x720[0x8];

    ~UnkGoliathXAI() {
        vtable = g_unk_7101a4b340 + 2;
        fn_71005839ac(field_0x720);
        fn_71005835c0(oGoliathXBurstProjectionBombsAttackDef);
        vtable = g_unk_7101a4c200 + 2;
        fn_710058d990(field_0x530);
        fn_710041a230(reinterpret_cast<UnkGoliathXBase*>(this));
    }
};

void CCharClassGoliathXAIComponent_Destroy(UnkGoliathXAI* self) { self->~UnkGoliathXAI(); }
void CCharClassGoliathXAIComponent_DestroyAndDelete(UnkGoliathXAI* self) {
    self->~UnkGoliathXAI();
    operator delete(self);
}
