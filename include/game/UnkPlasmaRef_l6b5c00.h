#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

template <class T>
struct UnkPlasmaRef_l6b5c00 {
    T* ptr;

    UnkPlasmaRef_l6b5c00() : ptr(nullptr) {}
    ~UnkPlasmaRef_l6b5c00() {
        if (T* p = ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
};
