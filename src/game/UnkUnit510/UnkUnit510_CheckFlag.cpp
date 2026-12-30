// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkActor.h"
#include "types.h"

struct UnkUnit510Data {
    u8 unk_0x0[0x121e];
    bool field_0x121e;
    u8 unk_0x121f;
    bool field_0x1220;
};

struct UnkUnit510Node {
    u8 unk_0x0[0x18];
    UnkActor* source;
    u8 unk_0x20[0x18];
    UnkUnit510Data* data;
    bool useAlt;
};

bool fn_7100399d74(UnkUnit510Node* self) {
    if (!self->source)
        return false;
    self->data = static_cast<UnkUnit510Data*>(self->source->field_0x240);
    if (!self->data)
        return false;
    if (self->useAlt)
        return self->data->field_0x1220;
    return self->data->field_0x121e;
}
