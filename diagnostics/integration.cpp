#include <fcitx/instance.h>
#include <fcitx/inputcontext.h>
#include <fcitx/addonmanager.h>
#include <fcitx/addonfactory.h>
#include <fcitx/inputmethodengine.h>
#include <cstdio>
#include <cstdlib>

class Context : public fcitx::InputContext {
public:
    explicit Context(fcitx::Instance &i) : InputContext(i.inputContextManager(), "keypass-check") { created(); }
    ~Context() { destroy(); }
    const char *frontend() const override { return "keypass-check"; }
    std::string committed;
protected:
    void commitStringImpl(const std::string &s) override { committed += s; }
    void deleteSurroundingTextImpl(int, unsigned int) override {}
    void forwardKeyImpl(const fcitx::ForwardKeyEvent &) override {}
    void updatePreeditImpl() override {}
};

// The real keyboard addon is linked statically into fcitx5-bin. This harness
// supplies only its pass-through target; Hangul and keypass are real modules.
class Keyboard : public fcitx::InputMethodEngine {
public:
    std::vector<fcitx::InputMethodEntry> listInputMethods() override {
        std::vector<fcitx::InputMethodEntry> entries;
        entries.emplace_back("keyboard-us", "English", "en", "keyboard");
        return entries;
    }
    void keyEvent(const fcitx::InputMethodEntry &, fcitx::KeyEvent &) override {}
};
class KeyboardFactory : public fcitx::AddonFactory {
    fcitx::AddonInstance *create(fcitx::AddonManager *) override { return new Keyboard; }
};
int main(int argc, char **argv) {
    fcitx::Instance instance(argc, argv);
    KeyboardFactory keyboardFactory;
    fcitx::StaticAddonRegistry registry{{"keyboard", &keyboardFactory}};
    instance.addonManager().registerDefaultLoader(&registry);
    instance.initialize();
    if (!instance.addonManager().addon("keypass", true)) return 10;
    Context context(instance);
    context.focusIn();
    for (const char *name : {"Control+b", "Escape"}) {
        instance.setCurrentInputMethod(&context, "hangul", true);
        if (instance.inputMethod(&context) != "hangul") return 11;
        fcitx::KeyEvent typing(&context, fcitx::Key("r"));
        context.keyEvent(typing);
        fcitx::KeyEvent key(&context, fcitx::Key(name));
        const bool consumed = context.keyEvent(key);
        std::printf("%s: IM=%s consumed=%d committed=%s\n", name,
                    instance.inputMethod(&context).c_str(), consumed, context.committed.c_str());
        if (consumed || instance.inputMethod(&context) != "keyboard-us" || context.committed.empty()) return 12;
        context.committed.clear();
        fcitx::KeyEvent again(&context, fcitx::Key(name));
        if (context.keyEvent(again)) return 13;
        fcitx::KeyEvent release(&context, fcitx::Key(name), true);
        if (context.keyEvent(release)) return 14;
    }
    instance.setCurrentInputMethod(&context, "hangul", true);
    fcitx::KeyEvent other(&context, fcitx::Key("Control+x"));
    context.keyEvent(other);
    if (instance.inputMethod(&context) != "hangul") return 15;
    std::puts("PASS: switching, preedit commit, repeated keys, releases and unrelated shortcut");
}
