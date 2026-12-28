// Describes a spawn point's settings in a property bag (game/PropertyBag.h, helpers in game_s7/PropertyBagS7.h).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s7/PropertyBagS7.h"

struct UnkObj_7101126e88 {
    UnkBagName* field_0x0;
    UnkBagName* field_0x8;
    UnkBagName* field_0x10;
    UnkBagName* field_0x18;
    bool field_0x20;
};

void fn_7101126e88(UnkObj_7101126e88* self, PropertyBag* bag) {
    fn_710050e4dc(bag, GameManagerIdTable().field_0x2140, UseBagName(self->field_0x0));
    fn_710050e4dc(bag, GameManagerIdTable().field_0x2150, UseBagName(self->field_0x8));
    fn_710050e4dc(bag, GameManagerIdTable().field_0x1958, UseBagName(self->field_0x10));
    fn_710050e4dc(bag, GameManagerIdTable().field_0xaa8, UseBagName(self->field_0x18));
    fn_710050f4ac(bag, GameManagerIdTable().field_0x1170, self->field_0x20);
}
