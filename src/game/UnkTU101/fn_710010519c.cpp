// Unit 101: resets an effect record's three float triples to their stored defaults and attaches an owner.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/snd/UnkSoundVoice2.h"
#include "game/UnkTU101.h"
#include "types.h"

// NON_MATCHING(minor): order: the original stores the owner and the id further down, among the triples; ours at the
// top.
void fn_710010519c(UnkSoundVoice2_b56* self, void* owner, u32 value, bool flag) {
    g_unk_7108b6c470++;
    self->flag = flag;
    f32 a = self->def_a;
    f32 b = self->def_b;
    f32 c = self->def_c;
    self->owner = owner;
    self->owner_next = nullptr;
    self->a.x = self->a.y = self->a.z = a;
    self->one_z = 1.0f;
    self->id = value;
    self->b.x = self->b.y = self->b.z = b;
    self->c.x = self->c.y = self->c.z = c;
    self->one_x = self->one_y = 1.0f;
}
