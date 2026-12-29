// Unit 1119: constructor of an object derived from unit 1118's large AI object: runs that constructor, sets
// the vtable and builds the member at +0x12ca8 (a derived kind of 1118's member).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/UnkTU1118.h"
#include "game/UnkTU1119Object.h"
#include "game/behaviortree/CFlyingFollowPathAction.h"
#include "types.h"

struct UnkTU1118Object;

extern char g_unk_7101a6b9c0[];

void fn_71006ff6ec(UnkTU1119Object* self, u32 id) {
    fn_71006fc4fc(reinterpret_cast<UnkTU1118Object*>(self), id);
    self->vtable = g_unk_7101a6b9c0 + 0x10;
    self->member.Init();
    self->field_0x12e20.Clear();
}
