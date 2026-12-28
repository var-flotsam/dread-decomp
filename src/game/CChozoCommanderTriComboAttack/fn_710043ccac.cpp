// Copy assignment of a record: copies its plain fields from `other`, then (unless it is assigned to
// itself) makes the weak reference at +0x78 refer to what the other one refers to.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game_s2/WeakHandle.h"
#include "reflected/CChozoCommanderGroundAttack.h"

struct UnkWeakRef_43ccac {
    WeakHandle* handle;

    inline UnkWeakRef_43ccac& operator=(const UnkWeakRef_43ccac& other) {
        if (this != &other)
            CopyWeakRef(&handle, other.handle);
        return *this;
    }
};

struct UnkListener_43ccac {
    virtual ~UnkListener_43ccac();
    u64 field_0x8;
    u64 field_0x10;
    UnkWeakRef_43ccac field_0x18;
};

struct UnkRecord_43ccac : CChozoCommanderGroundAttack {
    ~UnkRecord_43ccac() override;
    UnkRecord_43ccac& operator=(const UnkRecord_43ccac& other) asm("_Z13fn_710043ccacP16UnkRecord_43ccacPKS_");
    u64 field_0x50;
    f32 field_0x58;
    f32 field_0x5c;
    UnkListener_43ccac field_0x60;
};

UnkRecord_43ccac& UnkRecord_43ccac::operator=(const UnkRecord_43ccac& other) = default;
