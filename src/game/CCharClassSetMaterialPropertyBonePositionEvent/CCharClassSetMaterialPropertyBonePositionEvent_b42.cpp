// CCharClassSetMaterialPropertyBonePositionEvent's unit (tools/tu_map.py): its constructor, the shape of
// fn_7100cbe13c (CCharClassFXFadeEvent): the base constructor (fn_7100067ea4), the vtable, four string
// ids built from "", then the event's fields (a word pair (0, 1), a cleared pointer, a float of 1 and a
// cleared flag).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/timeline/CEvent.h"
#include "game/UnkTU0.h"
#include "types.h"

// As the other event constructors declare them (src/game/CCharClassFXFadeEvent/).
extern char g_unk_7101aa1b88[];

struct UnkBonePositionEvent_b42a3 {
    char* vtable;
    u8 unk_0x8[0x8];
    u64 ids[4];
    u32 ePropertyName;
    u32 eStage;
    u64 field_0x38;
    f32 fTime;
    bool bLocalPosition;
};

void fn_7100bd85e4(UnkBonePositionEvent_b42a3* self) {
    fn_7100067ea4(self);
    self->vtable = g_unk_7101aa1b88 + 0x10;
    CStrId_Construct(&self->ids[0], "", true);
    CStrId_Construct(&self->ids[1], "", true);
    CStrId_Construct(&self->ids[2], "", true);
    CStrId_Construct(&self->ids[3], "", true);
    self->ePropertyName = 0;
    self->eStage = 1;
    self->field_0x38 = 0;
    self->fTime = 1.0f;
    self->bLocalPosition = false;
}
