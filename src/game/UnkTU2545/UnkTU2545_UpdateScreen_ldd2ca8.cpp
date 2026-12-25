// Unit 2545: a GUI screen's update. It runs its small state machine, places its display objects for the current
// layout and language, and answers with a mode from the current state.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkUpdatedStateMachine.h"
#include "base/global/CRntVector.h"
#include "base/math/CVectorOps.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkMinimapVec3.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2733.h"
#include "game/UnkTU287.h"
#include "types.h"

using base::math::CVector2D;

struct UnkNodeOwner_ldd2ca8 {
    u8 pad_0x0[0x18];
    u8 node[1];
};

struct UnkScreen_ldd2ca8 : base::UnkUpdatedStateMachine<base::UnkUpdatedState, 8, 9> {
    u8 pad_0xa9[0xbc - 0xa9];
    bool field_0xbc;
    u8 pad_0xbd[0xe0 - 0xbd];
    bool field_0xe0;
    u8 pad_0xe1[0x128 - 0xe1];
    UnkGuiDisplayObject* field_0x128;
    UnkGuiDisplayObject* field_0x130;
    UnkGuiDisplayObject* field_0x138;
    UnkGuiDisplayObject* field_0x140;
    UnkGuiDisplayObject* field_0x148;
    UnkGuiDisplayObject* field_0x150;
    UnkNodeOwner_ldd2ca8* field_0x158;
    UnkGuiDisplayObject* field_0x160;
    UnkGuiDisplayObject* field_0x168;
    UnkGuiDisplayObject* field_0x170;
    UnkGuiDisplayObject* field_0x178;
    UnkGuiDisplayObject* field_0x180;
    UnkGuiDisplayObject* field_0x188;
    UnkGuiDisplayObject* field_0x190;
};
static_assert(__builtin_offsetof(UnkScreen_ldd2ca8, pending) == 0xa4, "pending");
static_assert(__builtin_offsetof(UnkScreen_ldd2ca8, field_0xe0) == 0xe0, "0xe0");
static_assert(__builtin_offsetof(UnkScreen_ldd2ca8, field_0x190) == 0x190, "0x190");

// The positions of the screen's objects; the first table is one per language from 10 on.
__attribute__((visibility("hidden"))) extern const CVector2D* const g_unk_7101aa9840[5];
__attribute__((visibility("hidden"))) extern const CVector2D g_unk_7101aa9868[4];
__attribute__((visibility("hidden"))) extern const CVector2D g_unk_7101aa9888[5];
__attribute__((visibility("hidden"))) extern const CVector2D g_unk_7101aa98b0;
__attribute__((visibility("hidden"))) extern const CVector2D g_unk_7101aa98b8[3];
__attribute__((visibility("hidden"))) extern const CVector2D g_unk_7101aa98d0[2];
__attribute__((visibility("hidden"))) extern bool g_unk_71727bdf80;

static inline UnkLanguage* Language() {
    UnkLanguage* language = g_unk_7101d47358;
    if (!language) {
        language = static_cast<UnkLanguage*>(AllocateObject(0x2068, 0x3f));
        fn_710119c020(language);
        g_unk_7101d47358 = language;
    }
    return language;
}

static inline void Place(UnkGuiDisplayObject* object, const CVector2D& position) {
    fn_71011cde64(object, &position, 1, 1);
}

s32 fn_7100dd2ca8(UnkScreen_ldd2ca8* self, f32 dt) {
    self->busy = true;
    self->ApplyPending();
    u32 repeats = 0;
    while (self->current) {
        if (!self->UpdateCurrent(dt) || repeats++ > self->kLastRepeat)
            break;
    }
    self->busy = false;

    const CVector2D* first = &g_unk_7101aa9868[0];
    const CVector2D* second = &g_unk_7101aa9868[1];
    if (!self->field_0xbc) {
        first = !self->field_0xe0 ? &g_unk_7101aa9868[2] : &g_unk_7101aa9868[0];
        second = !self->field_0xe0 ? &g_unk_7101aa9868[3] : &g_unk_7101aa9868[1];
    }
    Place(self->field_0x128, *first);
    Place(self->field_0x130, *second);
    Place(self->field_0x138, g_unk_7101aa9888[0]);
    Place(self->field_0x140, g_unk_7101aa9888[1]);
    Place(self->field_0x150, g_unk_7101aa9888[2]);
    Place(self->field_0x148, g_unk_7101aa9888[3]);
    Place(self->field_0x190, g_unk_7101aa9888[4]);

    const u32 language = static_cast<u32>(fn_710119c9f4(Language())) - 10;
    const CVector2D* text_position =
        language <= 4 ? g_unk_7101aa9840[static_cast<s32>(language)] : &g_unk_7101aa98b0;
    Place(self->field_0x188, *text_position);

    if (self->field_0xbc) {
        fn_710020a4c4(self->field_0x158->node, UnkMinimapVec3(-0.9f, -0.337f, 0.0f));
        const CVector2D offset = {0.0f, -0.478f};
        Place(self->field_0x170, g_unk_7101aa98b8[0] + offset);
        Place(self->field_0x160, g_unk_7101aa98b8[1] + offset);
        Place(self->field_0x168, g_unk_7101aa98b8[2] + offset);
    } else {
        fn_710020a4c4(self->field_0x158->node, UnkMinimapVec3(-0.9f, 0.2f, 0.0f));
        Place(self->field_0x170, g_unk_7101aa98b8[0]);
        Place(self->field_0x160, g_unk_7101aa98b8[1]);
        Place(self->field_0x168, g_unk_7101aa98b8[2]);
    }
    Place(self->field_0x178, g_unk_7101aa98d0[0]);
    Place(self->field_0x180, g_unk_7101aa98d0[1]);

    if (!self->current)
        return 0;
    const s32 answer = g_unk_71727bdf80 ? 2 : 1;
    return self->current->id == 1 ? answer : 0;
}
