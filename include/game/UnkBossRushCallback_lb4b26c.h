#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

struct UnkBossRushCallback_lb4b26c {
    void* object;
    void (*function)(char*);

    UnkBossRushCallback_lb4b26c(void* object, void (*function)(char*)) : object(object), function(function) {}
    UnkBossRushCallback_lb4b26c(const UnkBossRushCallback_lb4b26c& other)
        : object(other.object), function(other.function) {}
};
