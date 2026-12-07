// CKraidAIComponent unit (tools/tu_map.py unit 921). fn_71006004d4: a stage step that resets the owner's
// component at +0x278, sends the singleton's part at +0x1d78 to the owner's animation (+0x220) with mode 2
// and sets its id 0x80, notifies the current camera controller, and passes every object of two lists to
// fn_7100606964 and fn_7100604cc0. Names and layouts are placeholders.
#include "../../../src/game_s2/UnkSpitSend.h"
#include "base/RefCounted.h"
#include "game/CAnimationComponent.h"
#include "game/CKraidAcidBlobsMovementComponent.h"
#include "game/CKraidNailMovementComponent.h"
#include "game/UnkCameraCtrl.h"
#include "game/UnkGameManager.h"
#include "game/UnkShakernautId.h"
#include "types.h"

// As src/game/CKraidAIComponent/CKraidAIComponent_b40.cpp declares them.
struct UnkCounted_b40 : base::RefCounted {
    union {
        void* field_0x10;
        u64 raw_0x10;
    };
};

struct UnkList_kr {
    UnkCounted_b40** data;
    u32 count;
};

struct UnkKraidPart_l6004d4 {
    u8 pad_0x0[0x30];
    u64 hash;
};

struct UnkKraidReset_l6004d4 {
    void** vtable;

    void Reset() { reinterpret_cast<void (*)(UnkKraidReset_l6004d4*)>(vtable[0x178 / 8])(this); }
};

struct UnkKraidOwner_l6004d4 {
    u8 pad_0x0[0x220];
    UnkShakernautCtrl_b53* animation;
    u8 pad_0x228[0x278 - 0x228];
    UnkKraidReset_l6004d4* field_0x278;
};

struct UnkKraidAI_l6004d4 {
    u8 pad_0x0[0x30];
    UnkKraidOwner_l6004d4* owner;
};

static inline void ForEach_l6004d4(UnkList_kr* list, void (*fn)(void*)) {
    for (UnkCounted_b40 **it = list->data, **end = list->data + list->count; it != end; ++it)
        fn(*it ? (*it)->field_0x10 : nullptr);
}

bool fn_71006004d4(void* component) {
    UnkKraidAI_l6004d4* self = static_cast<UnkKraidAI_l6004d4*>(component);
    UnkKraidOwner_l6004d4* owner = self->owner;
    if (UnkKraidReset_l6004d4* c = owner->field_0x278) {
        c->Reset();
        owner = self->owner;
    }
    if (UnkShakernautCtrl_b53* animation = owner->animation) {
        u64 hash = (*reinterpret_cast<UnkKraidPart_l6004d4**>(
                        reinterpret_cast<char*>(&base::reflection::refl_GetSingleton()) + 0x1d78))
                       ->hash;
        base::reflection::UnkReflTypeIdArg mode;
        mode.id = 2;
        base::reflection::UnkReflTypeIdArg mask;
        mask.id = UnkAll_SpitSend().value;
        CAnimationComponent_SendActionToTrack(animation, hash, 0xf4061ff25a2163d6, &mode, &g_action_blend_time_default,
                                              &g_anim_time_ref_start, &mask);
        UnkShakernautId_b53 id;
        id.value = 0x80;
        fn_7101178564(animation, &id, true, true);
    }
    if (void* holder = fn_7100defcec(g_unk_7101d47310)) {
        UnkCameraCtrl* camera = fn_71010e2080(holder);
        reinterpret_cast<void (*)(UnkCameraCtrl*)>(camera->vtable[0x88 / 8])(camera);
    }
    ForEach_l6004d4(fn_710060694c(), fn_7100606964);
    ForEach_l6004d4(fn_7100604664(), fn_7100604cc0);
    return true;
}
