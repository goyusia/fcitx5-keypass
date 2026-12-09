#include <fcitx-utils/standardpaths.h>
#include <cstdio>
#include <dlfcn.h>
int main(int argc, char **argv) {
    const auto &paths = fcitx::StandardPaths::global();
    for (const auto &p : paths.directories(fcitx::StandardPathsType::Addon))
        std::printf("Addon search: %s\n", p.c_str());
    if (argc != 2) return 1;
    void *library = dlopen(argv[1], RTLD_NOW | RTLD_LOCAL);
    if (!library) { std::puts(dlerror()); return 2; }
    bool factory = dlsym(library, "fcitx_addon_factory_instance");
    std::printf("Library loaded; addon factory found: %s\n", factory ? "yes" : "no");
    dlclose(library);
    return factory ? 0 : 3;
}
