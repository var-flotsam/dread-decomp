// UnkTU15: destroys a global array of two std::function callbacks, last first (static destructor).
// Names and layouts are placeholders.
#include <functional>

__attribute__((visibility("hidden"))) extern std::function<void()> g_unk_7101d4d0f0[2];

void fn_7100011760() {
    std::function<void()>* it = &g_unk_7101d4d0f0[2];
    do {
        --it;
        it->~function();
    } while (it != &g_unk_7101d4d0f0[0]);
}
