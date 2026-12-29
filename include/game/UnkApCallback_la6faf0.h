#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

struct UnkAp_la6faf0;

// A callback: an object and a function to call on it, taken by value; its copy constructor makes a caller
// pass a copy's address.
struct UnkApCallback_la6faf0 {
    UnkAp_la6faf0* object;
    void (*function)(UnkAp_la6faf0*);
    UnkApCallback_la6faf0(UnkAp_la6faf0* o, void (*f)(UnkAp_la6faf0*)) : object(o), function(f) {}
    UnkApCallback_la6faf0(const UnkApCallback_la6faf0& other) : object(other.object), function(other.function) {}
};
