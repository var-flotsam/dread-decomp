// CCharClassPlayMusicEvent's default constructor (the name from reflection): on the event base
// (fn_7100067ea4), an empty file path at +0x10, then a word of 5, a volume of 1, a cleared flag and
// -1 at +0x24.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CFilePathStrId.h"
#include "base/global/timeline/CEvent.h"
#include "reflected/CCharClassPlayMusicEvent.h"

using base::global::CFilePathStrId;

extern char g_unk_7101aa5e68[];

struct UnkPlayMusicEvent;
void fn_7100ccb6f0(UnkPlayMusicEvent* event) {
    auto* self = reinterpret_cast<CCharClassPlayMusicEvent*>(event);
    fn_7100067ea4(self);
    *reinterpret_cast<void**>(self) = g_unk_7101aa5e68 + 0x10;
    new (&self->sPath) CFilePathStrId("", true);
    self->ePriority = SMusicPriority::EVENT;
    self->fVolume = 1.0f;
    self->bLoop = false;
    self->fFadeInTime = -1.0f;
}
