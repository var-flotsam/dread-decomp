// Copy assignment of a record: copies its plain fields from `other`, then (unless it is assigned to
// itself) makes the weak reference at +0x90 refer to what the other one refers to.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game_s2/WeakHandle.h"
#include "reflected/CChozoCommanderGroundAttack.h"

struct UnkWeakRef_42e158 {
    WeakHandle* handle;

    inline UnkWeakRef_42e158& operator=(const UnkWeakRef_42e158& other) {
        if (this != &other)
            CopyWeakRef(&handle, other.handle);
        return *this;
    }
};

struct UnkListener_42e158 {
    virtual ~UnkListener_42e158();
    u64 field_0x8;
    u64 field_0x10;
    UnkWeakRef_42e158 field_0x18;
};

struct UnkRecord_42e158 : CChozoCommanderGroundAttack {
    ~UnkRecord_42e158() override;
    UnkRecord_42e158& operator=(const UnkRecord_42e158& other) asm("_Z13fn_710042e158P16UnkRecord_42e158PKS_");
    u64 field_0x50;
    s32 field_0x58;
    f32 field_0x5c;
    u8 field_0x60[8];
    bool field_0x68;
    f32 field_0x6c;
    f32 field_0x70;
    UnkListener_42e158 field_0x78;
};

UnkRecord_42e158& UnkRecord_42e158::operator=(const UnkRecord_42e158& other) = default;
