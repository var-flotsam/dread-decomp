// Unit 2742 (no reliable name): the destructor of a character class component's function
// (game/ComponentFunction.h, read by fn_71011ad60c in CCharClassComponent's unit): its parameter bag is
// destroyed and freed, then the message, then the name is released.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/ComponentFunction.h"
#include "game/PropertyBag.h"
#include "game/UnkTU2685.h"
#include "types.h"

void fn_71011ad580(ComponentFunction* self) {
    PropertyBag* params = self->params;
    if (params) {
        fn_710050e8e4(params);
        fn_7100083c00(params);
        self->params = nullptr;
    }
    fn_71010c7328(&self->message);
    self->name.Reset();
}
