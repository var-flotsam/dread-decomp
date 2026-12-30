// CChangeStageNavMeshItemComponent's destructor body (vtable g_unk_7101a88328): the member at 0x48
// is destroyed, both arrays still held are freed through the allocator at 0x68, then the base.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/CChangeStageNavMeshItemComponent.h"
#include "game/UnkComponent.h"
#include "game/UnkNavMeshItemMember.h"
#include "types.h"

struct CChangeStageNavMeshItemComponent {
    void** vtable;
    u8 unk_0x8[0x40];
    UnkNavMeshItemMember member;  // 0x48
    void* handle;                 // 0x50
    u8 unk_0x58[0x10];
    base::IAllocator* allocator;  // 0x68
};

void CChangeStageNavMeshItemComponent_Destroy(CChangeStageNavMeshItemComponent* self) {
    self->vtable = g_unk_7101a88328 + 2;
    UnkNavMeshItemMember* member = &self->member;
    fn_71009ba68c(member);
    if (self->handle)
        self->allocator->Free(self->handle);
    if (member->handle)
        self->allocator->Free(member->handle);
    fn_71010c4194(reinterpret_cast<UnkBaseComponent*>(self));
}
