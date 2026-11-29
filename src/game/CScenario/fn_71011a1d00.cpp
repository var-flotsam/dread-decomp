#include "types.h"
#include "base/global/CRntVector.h"
#include "game/UnkTU2506.h"
#include "game/UnkTU365.h"
#include "game/UnkCollisionRecord.h"

struct Unk0_71011a1d00 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();

    s32 field_0x8;  // 0x8
    UnkCollisionObject* field_0x10;  // 0x10
};

struct Unk1_71011a1d00 {
    u8 pad_0x0[0x828];
    Unk0_71011a1d00** field_0x828;  // 0x828
    u32 field_0x830;  // 0x830
};

// The manager instance, created on first use.
static inline UnkManager_7100863a8c* GetManager() {
    if (!g_unk_71726a4788) {
        UnkManager_7100863a8c* manager = static_cast<UnkManager_7100863a8c*>(fn_71000839a0(0x6b0, 0x3f));
        fn_7100d46804(manager);
        g_unk_71726a4788 = manager;
    }
    return g_unk_71726a4788;
}

// Hands the objects of the handles at +0x828 to the manager, then releases the handles and empties the array.
void fn_71011a1d00(Unk1_71011a1d00* self) {
    for (Unk0_71011a1d00 **it = self->field_0x828, **end = it + self->field_0x830; it != end; ++it) {
        if (*it && (*it)->field_0x10)
            fn_7100d46c60(GetManager(), *it ? (*it)->field_0x10 : nullptr);
    }
    for (u64 i = 0; i < self->field_0x830; ++i) {
        Unk0_71011a1d00* handle = self->field_0x828[i];
        if (handle && --handle->field_0x8 == 0)
            handle->vf_0x10();
    }
    self->field_0x830 = 0;
}
