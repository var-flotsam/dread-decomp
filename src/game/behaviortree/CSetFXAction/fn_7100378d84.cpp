// Clears the done flag at 0x3a, then, when the id at 0x30 isn't the empty one and the owner
// at 0x18 has its object at 0x280, looks the id's entry up there and calls its slot 0x40 with
// the flag at 0x38 (setting the done flag).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/behaviortree/CBehavior.h"
#include "types.h"
#include "base/global/CStrId.h"

struct UnkTarget_378d84 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40(bool flag);
};
struct UnkLookupResult {
    UnkTarget_378d84* target;
};
struct UnkIdData_378d84 {
    u8 unk_0x0[0x30];
    u64 key;
};
struct UnkOwnerObjects {
    u8 unk_0x0[0x280];
    void* field_0x280;
};
struct UnkSelf_378d84 {
    u8 unk_0x0[0x18];
    UnkOwnerObjects* owner;
    u8 unk_0x20[0x10];
    UnkIdData_378d84* id;
    bool field_0x38;
    u8 unk_0x39;
    u8 done;
};

struct UnkStruct_0x68;
UnkLookupResult* CFXComponent_FindEffectEntryByHash(void* objects, u64 key);

void fn_7100378d84(UnkSelf_378d84* self) {
    fn_7100394bd0(reinterpret_cast<UnkStruct_0x68*>(self));
    self->done = 0;
    UnkIdData_378d84* id = self->id;
    if ((u64)id == (u64)&g_string_pool->empty)
        return;
    UnkOwnerObjects* owner = self->owner;
    if (!owner || !owner->field_0x280)
        return;
    UnkLookupResult* found = CFXComponent_FindEffectEntryByHash(owner->field_0x280, id->key);
    bool ok = false;
    if (found) {
        UnkTarget_378d84* target = found->target;
        target->vf_0x40(self->field_0x38);
        ok = true;
    }
    self->done = ok;
}
