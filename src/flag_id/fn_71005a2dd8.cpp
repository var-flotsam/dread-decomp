// Constructor: base constructor, then this class's vtable (external, so via the GOT under PIC).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkBase_7100416db8 {
    UnkBase_7100416db8();  // fn_7100416db8
    virtual ~UnkBase_7100416db8();
};

struct Unk_fn_71005a2dd8 : UnkBase_7100416db8 {
    Unk_fn_71005a2dd8();
    ~Unk_fn_71005a2dd8() override;
};

Unk_fn_71005a2dd8::Unk_fn_71005a2dd8() {}
