// UnkTU15: destroys two global std::function callbacks (static destructor).
// Names and layouts are placeholders.
#include <functional>

__attribute__((visibility("hidden"))) extern std::function<void()> g_unk_7101d4d120;
__attribute__((visibility("hidden"))) extern std::function<void()> g_unk_7101d4d0f0;

static inline void Destroy(std::function<void()>& f) {
    f.~function();
}

void fn_7100011760() {
    Destroy(g_unk_7101d4d120);
    Destroy(g_unk_7101d4d0f0);
}
