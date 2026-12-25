// CLuaCallsLogicAction's destructors (complete and deleting): restore the vtable, destroy the two
// strings (fn_710007ecd4), the last one first, and run the base destructor (fn_7100a55ab8).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CTriggerLogicAction.h"
#include "reflected/CLuaCallsLogicAction.h"
#include "types.h"

extern void* g_unk_7101a8f358[];

void CLuaCallsLogicAction_Destroy(CLuaCallsLogicAction* self) {
    *reinterpret_cast<void***>(self) = g_unk_7101a8f358 + 2;
    self->sCallback.~CRntString();
    self->sCallbackEntityName.~CRntString();
    fn_7100a55ab8(reinterpret_cast<UnkLogicActionBase*>(self));
}

void CLuaCallsLogicAction_DestroyAndDelete(CLuaCallsLogicAction* self) {
    CLuaCallsLogicAction_Destroy(self);
    operator delete(self);
}
