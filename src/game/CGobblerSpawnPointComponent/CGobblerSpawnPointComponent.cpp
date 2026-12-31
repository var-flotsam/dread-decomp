// CGobblerSpawnPointComponent: its constructor (fn_7100a1a8cc). The spawn point base constructor
// fn_71011258e4, the vtable, two callback lists at +0x3b8 and +0x3f8 (base vtable with an empty array
// of callables: step 10, flags 0xf; then the list's vtable and cleared fields), the flag at +0x438,
// then the class-entry pass of base::core::CBaseObject (fn_7100023854).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/core/CBaseObject.h"
#include "game/CCentralUnitAIComponent.h"
#include "game/CGobblerSpawnPointComponent.h"
#include "game/UnkTU2704.h"
#include "game/UnkTU341.h"

struct UnkNode;

struct UnkGobblerSpawnPoint {
    char* vtable;
    u8 pad_0x8[0x3b0];
    char* field_0x3b8;
    u64 field_0x3c0;
    u64 field_0x3c8;
    u32 field_0x3d0;
    u8 field_0x3d4;
    u32 field_0x3d8;
    base::IAllocator* field_0x3e0;
    u32 field_0x3e8;
    u64 field_0x3f0;
    char* field_0x3f8;
    u64 field_0x400;
    u64 field_0x408;
    u32 field_0x410;
    u8 field_0x414;
    u32 field_0x418;
    base::IAllocator* field_0x420;
    u32 field_0x428;
    u64 field_0x430;
    bool field_0x438;
};

void fn_7100a1a8cc(void* object) {
    UnkGobblerSpawnPoint* self = static_cast<UnkGobblerSpawnPoint*>(object);
    fn_71011258e4(reinterpret_cast<CSpawnPointComponent*>(self));
    self->vtable = g_unk_7101a8c8d8 + 0x10;
    self->field_0x3b8 = reinterpret_cast<char*>(g_unk_7101a20998) + 0x10;
    self->field_0x3c0 = 0;
    self->field_0x3c8 = 0;
    self->field_0x3d0 = 10;
    self->field_0x3d4 = 1;
    self->field_0x3d8 = 0xf;
    self->field_0x3e0 = GetDefaultAllocator();
    self->field_0x3e8 = 0;
    self->field_0x3b8 = reinterpret_cast<char*>(g_unk_7101a33fa0) + 0x10;
    self->field_0x3f0 = 0;
    self->field_0x3f8 = reinterpret_cast<char*>(g_unk_7101a20998) + 0x10;
    self->field_0x400 = 0;
    self->field_0x408 = 0;
    self->field_0x410 = 10;
    self->field_0x414 = 1;
    self->field_0x418 = 0xf;
    self->field_0x420 = GetDefaultAllocator();
    self->field_0x428 = 0;
    self->field_0x3f8 = reinterpret_cast<char*>(g_unk_7101a33fa0) + 0x10;
    self->field_0x430 = 0;
    self->field_0x438 = false;
    CBaseObject_ApplyDefaultValues(reinterpret_cast<UnkNode*>(self));
}
