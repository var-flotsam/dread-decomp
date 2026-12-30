#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/UnkStrIdHandle.h"

using base::global::CStrId;

void fn_7100ae986c(UnkStrIdHandle* self, const CStrId& id);

// A handle built in place from an id by fn_7100ae986c, released when it goes out of scope.
class UnkStrIdHandleBox_7100ae986c {
public:
    explicit UnkStrIdHandleBox_7100ae986c(const CStrId& id) { fn_7100ae986c(get(), id); }
    ~UnkStrIdHandleBox_7100ae986c() { get()->id.~CStrId(); }
    UnkStrIdHandle* get() { return reinterpret_cast<UnkStrIdHandle*>(storage); }

private:
    alignas(UnkStrIdHandle) char storage[sizeof(UnkStrIdHandle)];
};
