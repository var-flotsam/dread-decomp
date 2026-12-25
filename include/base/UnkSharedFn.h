#pragma once

// libc++'s shared_ptr<T>(unique_ptr<T, std::function<void(T*)>>&&) as unit 13 instantiates it, with the
// constructor's unused nullptr_t argument. UnkSharedFnPtr is std::shared_ptr's layout.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <functional>
#include <memory>

struct UnkSharedFnPointee;
struct UnkSharedFnPointee2;

template <class T>
struct UnkSharedFnPtr {
    T* ptr;
    void* ctrl;
};

void fn_7100008bbc(UnkSharedFnPtr<UnkSharedFnPointee>* self,
                   std::unique_ptr<UnkSharedFnPointee, std::function<void(UnkSharedFnPointee*)>>* r,
                   decltype(nullptr));
void fn_7100008ea4(UnkSharedFnPtr<UnkSharedFnPointee2>* self,
                   std::unique_ptr<UnkSharedFnPointee2, std::function<void(UnkSharedFnPointee2*)>>* r,
                   decltype(nullptr));
