#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

// The two answers of a shape test, as the bits of its result.
struct UnkShapeTestResult {
    bool hit : 1;
    bool stop : 1;
};
