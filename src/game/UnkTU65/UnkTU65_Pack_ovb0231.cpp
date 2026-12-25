// The pack destructor and deleting destructor of tools/tu_map.py unit 65 (the packs of
// src/base/file/CPackManagerDevice_3.cpp; the constructor is fn_7100088dfc,
// src/base/file/UnkMountedPack_Ctor_A1_b71.cpp): sets the vtable, destroys the reader at +0x28, drops the
// file (its vf_0x8), takes the pack off the serial counter and releases the path id.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDestructors.h"
#include "base/global/CRntVector.h"
#include "game/UnkTU65.h"
#include "types.h"

void fn_710008c91c(char* reader);
void fn_710008c85c(char* reader);

struct UnkPackFile_b0231 {
    virtual void vf_0x0();
    virtual void vf_0x8();
};

struct UnkPackDtor_b0231 {
    void* vtable;
    u8 pad_0x8[0x10];
    base::UnkStrIdMemberOf<g_file_path_pool> path;  // 0x18
    UnkPackFile_b0231* file;                       // 0x20
    char reader[0xa0];                             // 0x28

    void Destroy() {
        vtable = reinterpret_cast<char*>(g_unk_7101a1b058) + 0x10;
        fn_710008c91c(reader);
        if (file)
            file->vf_0x8();
        --g_unk_7101d5954c;
        fn_710008c85c(reader);
        path.~UnkStrIdMemberOf();
    }
};

void fn_7100088e8c(UnkPackDtor_b0231* self) {
    self->Destroy();
}

void fn_7100088f3c(UnkPackDtor_b0231* self) {
    self->Destroy();
    __builtin_operator_delete(self);
}
