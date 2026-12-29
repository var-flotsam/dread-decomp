#pragma once

// A std::function's members as libc++ lays them out, written out so that the vtable of the callable it holds
// (std::__function::__func) is named by its address. The callable fits the buffer.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "types.h"

// The virtual functions of std::function's callable.
struct UnkBoundCallableBase {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18(UnkBoundCallableBase* dst);
    virtual void Destroy();            // 0x20: in the buffer
    virtual void DestroyDeallocate();  // 0x28: on the heap
};

template <char* Vtable, class Capture>
struct UnkBoundCallable {
    char* vtable;
    Capture capture;

    explicit UnkBoundCallable(const Capture& c) : vtable(Vtable + 0x10), capture(c) {}
};

// The members alone: whoever holds them destroys them.
template <char* Vtable, class Capture>
struct UnkFunctionMembers {
    alignas(16) u8 buffer[0x20];
    UnkBoundCallableBase* callable;  // 0x20

    explicit UnkFunctionMembers(const Capture& capture) {
        static_assert(sizeof(UnkBoundCallable<Vtable, Capture>) <= sizeof(buffer), "callable size");
        new (static_cast<void*>(buffer)) UnkBoundCallable<Vtable, Capture>(capture);
        callable = reinterpret_cast<UnkBoundCallableBase*>(buffer);
    }
};

template <class Handler, class Owner>
struct UnkBoundCapture {
    Handler handler;
    Owner* owner;
};

// A std::function made from a member function bound to its object (std::bind).
template <char* Vtable, class Handler, class Owner>
struct UnkBoundFunction : UnkFunctionMembers<Vtable, UnkBoundCapture<Handler, Owner>> {
    UnkBoundFunction(Handler handler, Owner* owner)
        : UnkFunctionMembers<Vtable, UnkBoundCapture<Handler, Owner>>({handler, owner}) {}
    ~UnkBoundFunction() {
        if (reinterpret_cast<void*>(this->callable) == this->buffer)
            this->callable->Destroy();
        else if (this->callable)
            this->callable->DestroyDeallocate();
    }

    template <class Function>
    const Function& As() const {
        static_assert(sizeof(Function) == sizeof(UnkBoundFunction), "std::function layout");
        return reinterpret_cast<const Function&>(*this);
    }
};
