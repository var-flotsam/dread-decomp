// UnkTU33: static destructor of five global std::function objects, run in reverse order.
// Names and layouts are placeholders.
#include <functional>

__attribute__((visibility("hidden"))) extern std::function<void()> g_unk_7101d4eee0;
__attribute__((visibility("hidden"))) extern std::function<void()> g_unk_7101d4eeb0;
__attribute__((visibility("hidden"))) extern std::function<void()> g_unk_7101d4ee80;
__attribute__((visibility("hidden"))) extern std::function<void()> g_unk_7101d4ee50;
__attribute__((visibility("hidden"))) extern std::function<void()> g_unk_7101d4ee20;

template <class T> static void Destroy(T& f) { f.~T(); }

void fn_7100027780() {
    Destroy(g_unk_7101d4eee0);
    Destroy(g_unk_7101d4eeb0);
    Destroy(g_unk_7101d4ee80);
    Destroy(g_unk_7101d4ee50);
    Destroy(g_unk_7101d4ee20);
}
