// Attack "start" overrides that call their base, then hook a callback up to the object the owner
// tracks: CChozoWarriorXGlaiveSpinAttack fn_71004817f4, CCooldownXBossReaperAttack fn_71004c98dc,
// CKraidFierceSwipeAttack fn_71005f420c. Same shape as fn_7100932b48 (CMenuAnimationChangeComponent).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CCooldownXBossAttack.h"
#include "game/CKraidAttack.h"
#include "game/UnkAnimationLink.h"
#include "game_s2/WeakHandle.h"

struct UnkSelf_71004cb554;

void fn_7100494c90(char* self);
void fn_7100482254();
void fn_71004ca35c();
void fn_71005f4d14();

struct UnkAttackTrackOwner {
    u8 pad_0x0[0x220];
    UnkWeakTarget* animation;
};

template <u32 Off>
struct UnkTrackSelf {
    u8 pad_0x0[0x8];
    UnkAttackTrackOwner* owner;
    u8 pad_0x10[Off - 0x10];
    UnkAnimationLink link;
};

template <u32 LinkOff>
inline void UnkAttachTrackLink(UnkTrackSelf<LinkOff>* self, void (*callback)()) {
    self->link.context = self;
    self->link.callback = callback;
    self->link.Attach(self->owner->animation);
}

void fn_71004817f4(UnkTrackSelf<0x50>* self) {
    fn_7100494c90(reinterpret_cast<char*>(self));
    UnkAttachTrackLink(self, fn_7100482254);
}

void fn_71004c98dc(UnkTrackSelf<0x70>* self) {
    fn_71004c1944(reinterpret_cast<UnkSelf_71004cb554*>(self));
    UnkAttachTrackLink(self, fn_71004ca35c);
}

void fn_71005f420c(UnkTrackSelf<0x38>* self) {
    fn_71005f2018(reinterpret_cast<char*>(self));
    UnkAttachTrackLink(self, fn_71005f4d14);
}
