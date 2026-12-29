// CAutsharpAIComponent unit (tools/tu_map.py unit 572): the destructor and the deleting destructor of a
// class there: its vtable, the list link at +0x146f0, then the base destructor (fn_7100661914).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CRobotAIComponent.h"
#include "game/navmesh/UnkNavListLink.h"
#include "types.h"

struct UnkAutsharpAIBase_b47;

extern void* g_unk_7101a2d9e8[];  // the class's vtable

struct UnkAutsharpAI_b47 {
    void** vtable;
    u8 pad_0x8[0x146f0 - 0x8];
    UnkNavListLink link;  // 0x146f0
};

void CAutsharpAIComponent_Destroy(UnkAutsharpAI_b47* self) {
    self->vtable = &g_unk_7101a2d9e8[2];
    self->link.~UnkNavListLink();
    fn_7100661914(reinterpret_cast<UnkAutsharpAIBase_b47*>(self));
}
void CAutsharpAIComponent_DestroyAndDelete(UnkAutsharpAI_b47* self) {
    CAutsharpAIComponent_Destroy(self);
    __builtin_operator_delete(self);
}
