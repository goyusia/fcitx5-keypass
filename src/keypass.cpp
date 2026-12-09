#include <fcitx/addonfactory.h>
#include <fcitx/addonmanager.h>
#include <fcitx/instance.h>
#include <fcitx/inputcontext.h>
#include <array>

const std::array switchKeys = {
    fcitx::Key("Control+B"),
    fcitx::Key("Escape"),
};

bool isSwitchKey(const fcitx::KeyEvent &event) {
    for (const auto &key : switchKeys) {
        if (event.key().check(key)) return true;
    }
    return false;
}
// Switch locally before the terminal can send the key over SSH.
class KeyPass : public fcitx::AddonInstance {
public:
    explicit KeyPass(fcitx::Instance *instance) {
        handler_ = instance->watchEvent(
            fcitx::EventType::InputContextKeyEvent,
            fcitx::EventWatcherPhase::PreInputMethod,
            [instance](fcitx::Event &event) {
                auto &key = static_cast<fcitx::KeyEvent &>(event);
                if (key.isRelease()) return;
                if (!isSwitchKey(key)) return;
                instance->setCurrentInputMethod(key.inputContext(), "keyboard-us", true);
                // Stop IM handlers, but do not accept/consume the key.
                key.filter();
            });
    }
private:
    std::unique_ptr<fcitx::HandlerTableEntry<fcitx::EventHandler>> handler_;
};

class KeyPassFactory : public fcitx::AddonFactory {
public:
    fcitx::AddonInstance *create(fcitx::AddonManager *manager) override {
        return new KeyPass(manager->instance());
    }
};
FCITX_ADDON_FACTORY(KeyPassFactory)
