// CSpitclawkAIComponent unit (tools/tu_map.py unit 1067). Its destructors: the vtable, the array of
// counted references at +0x146f8 (each dropped, then the array freed), then the base destructor
// fn_710067c3f8; fn_71006c8a28 also frees the object.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/UnkRefSlot_b49a3.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

extern void* g_unk_7101a65cd8[];

struct UnkSpitclawkAIComponent_b49a3 {
    void** vtable;
    u8 pad_0x8[0x146f0];
    base::global::CRntVector<UnkRefSlot_b49a3> refs;  // 0x146f8
};

void fn_710067c3f8(UnkSpitclawkAIComponent_b49a3* self);

static inline void Destroy_b49a3(UnkSpitclawkAIComponent_b49a3* self) {
    self->vtable = g_unk_7101a65cd8 + 2;
    self->refs.Free();
    fn_710067c3f8(self);
}

void CSpitclawkAIComponent_Destroy(UnkSpitclawkAIComponent_b49a3* self) {
    Destroy_b49a3(self);
}

void CSpitclawkAIComponent_DeletingDestroy(UnkSpitclawkAIComponent_b49a3* self) {
    Destroy_b49a3(self);
    operator delete(self);
}
