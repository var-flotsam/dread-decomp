// CDemolitionBlockComponent's unit (tools/tu_map.py unit 1211): stores a value at +0x7c, makes sure the component
// is set up (slot 0x88 when the flag at +0x78 is clear), sends the owner's +0x220 object a "move" request
// over all timeline layers, has the link at +0xc0 listen to it with the callback fn_71007b1a24 and
// switches the owner's +0x2a0 component off.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CName.h"
#include "base/global/timeline/TLayers.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CActorComponent.h"
#include "game/CAnimationComponent.h"
#include "game/UnkAnimationLink.h"
#include "game/UnkTU1730.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

u32 fn_71007b1a24(char* p0);

struct UnkDemolitionOwner_l7b1094 {
    u8 pad_0x0[0x220];
    UnkWeakTarget* field_0x220;
    u8 pad_0x228[0x78];
    UnkStruct_710024fa0c* field_0x2a0;
};

struct UnkDemolitionBlock {
    virtual void vf_0x0();
    u8 pad_0x8[0x28];
    UnkDemolitionOwner_l7b1094* owner;  // 0x30
    u8 pad_0x38[0x40];
    bool field_0x78;
    u8 pad_0x79[3];
    f32 field_0x7c;
    u8 pad_0x80[0x40];
    UnkAnimationLink link;  // 0xc0
};

static inline bool SendAction(void* target, u64 hash) {
    base::reflection::UnkReflTypeIdArg mode;
    mode.id = 0;
    base::reflection::UnkReflTypeIdArg mask;
    mask.id = base::global::timeline::AllLayers().bits;
    return CAnimationComponent_SendActionToTrack(target, hash, 0xf4061ff25a2163d6, &mode, &g_action_blend_time_default,
                                                 &g_anim_time_ref_start, &mask);
}

void fn_71007b1094(UnkDemolitionBlock* self, f32 value) {
    self->field_0x7c = value;
    if (!self->field_0x78)
        (reinterpret_cast<void (*)(UnkDemolitionBlock*)>((*reinterpret_cast<void***>(self))[0x88 / 8]))(self);
    if (UnkWeakTarget* target = self->owner->field_0x220) {
        SendAction(target, base::global::CName("move").hash);
        self->link.context = self;
        self->link.callback = reinterpret_cast<void (*)()>(fn_71007b1a24);
        self->link.Attach(target);
    }
    if (UnkStruct_710024fa0c* comp = self->owner->field_0x2a0)
        fn_710024fa0c(comp, false);
}
