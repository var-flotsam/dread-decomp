// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CActorComponent.h"
#include "game/CFreezeRoomComponent.h"
#include "types.h"

struct UnkStruct_710024fa0c;

struct CFreezeRoomComponent;

// Once `value` reaches 1, enables the component and runs fn_7100a238f4 and fn_7100a232d4.
void fn_7100a241c4(CFreezeRoomComponent* self, f32 value) {
    if (!(value >= 1.0f))
        return;
    fn_710024fa0c(reinterpret_cast<UnkStruct_710024fa0c*>(self), true);
    fn_7100a238f4(self);
    fn_7100a232d4(self);
}
