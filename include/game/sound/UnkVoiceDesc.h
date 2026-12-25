#pragma once

// The description of a voice to play (unit 2626 of tools/tu_map.py keeps one in a static). Its destructor,
// fn_7100d8ef0c (src/game/CAbilitySonar/fn_7100333544.cpp), releases the name, then the path.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "types.h"

// A file-path id built from a string; its owner releases it.
struct UnkPathId_lfcdf00 : base::global::FilePathStrIdBase {
    explicit UnkPathId_lfcdf00(const base::global::CRntString& str) { fn_710001a270(this, str, true); }
    base::global::CFilePathStrId& Id() {
        return static_cast<base::global::CFilePathStrId&>(static_cast<base::global::FilePathStrIdBase&>(*this));
    }
};

struct UnkVoiceDesc_lfcdf00 {
    u32 kind;
    UnkPathId_lfcdf00 path;  // 0x8
    union {
        base::global::CStrId name;  // 0x10; in a union because the destructor releases it itself
    };
    u32 field_0x18;
    u32 field_0x1c;
    s32 field_0x20;
    u32 field_0x24;
    u32 field_0x28;  // left unset by the constructor
    f32 volume;      // 0x2c
    f32 field_0x30;
    f32 field_0x34;
    f32 field_0x38;

    UnkVoiceDesc_lfcdf00()
        : kind(0), path(EmptyText()), name(base::global::CStrId::Empty()), field_0x18(1), field_0x1c(0),
          field_0x20(-1), field_0x24(0), volume(1.0f), field_0x30(0.0f), field_0x34(0.0f), field_0x38(-1.0f) {}
    ~UnkVoiceDesc_lfcdf00() asm("fn_7100d8ef0c");

private:
    // The text of the empty string id, counting the read.
    static const base::global::CRntString& EmptyText() {
        const base::global::CStrId& id = base::global::CStrId::Empty();
        ++id.data->reads;
        return id.data->String();
    }
};
static_assert(sizeof(UnkVoiceDesc_lfcdf00) == 0x40, "UnkVoiceDesc_lfcdf00 layout");
