#pragma once
#include <Geode/modify/InfoAlertButton.hpp>

namespace {
// Only a tap on a native info button can start a help request. Never pass
// arbitrary alerts, confirmations, fields, comments or dialogue to the service.
class OnlineHelp final : public Popup {
    async::TaskHolder<web::WebResponse> request;
    CCNode* body = nullptr;

    void render(std::string text) {
        auto label = Label::create(std::move(text), kPlain);
        if (!label) return;
        TextLayout layout(label, TextLayout::Kind::Help, m_size.width);
        body->removeAllChildrenWithCleanup(true);
        layout.attach(body, m_size / 2.f);
    }

    bool initHelp(std::string const& title, std::string const& original) {
        auto screen = CCDirector::get()->getWinSize();
        if (!Popup::init(std::min(396.f, screen.width - 36.f), screen.height - 24.f, "square01_001.png"))
            return false;
        setID("rueditor.localization/online-help");
        setTitle(title, kGold, .85f, 23.f);
        m_title->setLimitLabelWidth(m_size.width - 60.f, .85f);
        body = CCNode::create();
        body->setContentSize(m_size);
        m_mainLayer->addChild(body);
        render(original);
        auto ok = CCMenuItemSpriteExtra::create(ButtonSprite::create("ОК", 74, 0, .7f, true, kGold,
            "GJ_button_01.png", 30.f), this, menu_selector(Popup::onClose));
        m_buttonMenu->addChildAtPosition(ok, Anchor::Bottom, {0, 29.f});
        return true;
    }

public:
    void onClose(CCObject* sender) override {
        request.cancel();
        Popup::onClose(sender);
    }

    static bool display(std::string const& title, std::string text) {
        auto popup = new OnlineHelp;
        if (!popup->initHelp(title, text)) {
            delete popup;
            return false;
        }
        popup->autorelease();
        popup->show();
        web::WebRequest query;
        query.timeout(asp::Duration::fromSecs(10)).param("langpair", "en|ru").param("q", text);
        popup->request.spawn(query.get("https://api.mymemory.translated.net/get"),
            [popup, text = std::move(text)](web::WebResponse response) {
                if (!popup->isRunning() || !response.ok() || !setting("enabled") || !setting("online-help")) return;
                auto json = response.json();
                if (!json) return;
                auto result = rucomment::readReply(json.unwrap(), text);
                if (result && result.unwrap() != text) popup->render(std::move(result).unwrap());
            });
        return true;
    }
};
}

class $modify(RUInfoHelp, InfoAlertButton) {
    void activate() {
        if (setting("enabled") && setting("translate-popups") && setting("online-help") &&
            (!LevelEditorLayer::get() || setting("editor")) && uiText(m_description)) {
            auto key = normalized(m_description);
            if (!key.empty() && !matchRich(key) && lookup(m_description).empty()) {
                std::string plain;
                for (auto part = std::string_view(m_description); !part.empty();) {
                    if (part.size() >= 4 && (part.starts_with("</c>") ||
                        (part.starts_with("<c") && part[3] == '>'))) part.remove_prefix(4);
                    else {
                        plain += part.front();
                        part.remove_prefix(1);
                    }
                }
                if (!plain.empty() && plain.size() <= 500 && !plain.contains('<') &&
                    OnlineHelp::display(alertCaption(m_title.c_str()), std::move(plain))) return;
            }
        }
        InfoAlertButton::activate();
    }
};
