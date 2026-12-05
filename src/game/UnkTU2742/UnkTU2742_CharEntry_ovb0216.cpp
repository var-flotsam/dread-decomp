// Unit 2742 (no reliable name): the destructor of a character class component's function
// (game/ComponentFunction.h, read by fn_71011ad60c in CCharClassComponent's unit): its parameter bag is
// destroyed and freed, then the message, then the name is released.
#include "base/global/CRntVector.h"
#include "game/ComponentFunction.h"
#include "game/UnkTU2685.h"
#include "types.h"

namespace unk_prop_bag {
void fn_710050e8e4(UnkPropBag* bag);  // the bag's destructor
}

void fn_71011ad580(ComponentFunction* self) {
    unk_prop_bag::UnkPropBag* params = self->params;
    if (params) {
        unk_prop_bag::fn_710050e8e4(params);
        fn_7100083c00(params);
        self->params = nullptr;
    }
    fn_71010c7328(&self->message);
    self->name.Reset();
}
