#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <Geode/modify/CCLabelBMFont.hpp>
#include <Geode/ui/ScrollLayer.hpp>

using namespace geode::prelude;

// true인 동안에는 폰트를 바꾸지 않음 (미리보기, Change text 버튼용)
static bool s_keepFont = false;

static std::string selectedFont() {
    return Mod::get()->getSavedValue<std::string>("font", "bigFont.fnt");
}

static CCLabelBMFont* rawLabel(char const* text, char const* fnt) {
    s_keepFont = true;
    auto label = CCLabelBMFont::create(text, fnt);
    s_keepFont = false;
    return label;
}

// Pusab 폰트(bigFont, goldFont)로 만드는 글자를 선택한 폰트로 교체
class $modify(CCLabelBMFont) {
    bool initWithString(char const* str, char const* fnt, float width,
                        CCTextAlignment align, CCPoint offset) {
        std::string file = fnt ? fnt : "";
        if (!s_keepFont && (file == "bigFont.fnt" || file == "goldFont.fnt")) {
            auto chosen = selectedFont();
            if (chosen != "bigFont.fnt") file = chosen;
        }
        return CCLabelBMFont::initWithString(
            str, fnt ? file.c_str() : nullptr, width, align, offset
        );
    }
};

class FontPopup : public geode::Popup {
protected:
    bool init() {
        if (!Popup::init(340.f, 270.f)) return false;
        this->setTitle("Select Font");

        std::vector<std::string> fonts = { "bigFont.fnt", "chatFont.fnt" };
        for (int i = 1; i <= 59; i++) {
            fonts.push_back(fmt::format("gjFont{:02}.fnt", i));
        }

        CCSize view { 300.f, 200.f };
        float row = 32.f;
        float total = row * fonts.size();

        auto scroll = ScrollLayer::create(view);
        scroll->m_contentLayer->setContentSize({ view.width, total });

        auto menu = CCMenu::create();
        menu->setPosition({ 0.f, 0.f });
        menu->setContentSize({ view.width, total });
        scroll->m_contentLayer->addChild(menu);

        for (size_t i = 0; i < fonts.size(); i++) {
            auto file = fonts[i];
            auto name = file == "bigFont.fnt"
                ? std::string("Pusab (Default)")
                : fmt::format("{}  Abc 123", file.substr(0, file.size() - 4));

            auto label = rawLabel(name.c_str(), file.c_str());
            if (!label) continue;
            label->limitLabelWidth(270.f, .6f, .1f);
            if (file == selectedFont()) label->setColor({ 100, 255, 100 });

            auto button = CCMenuItemExt::createSpriteExtra(label, [file](CCMenuItemSpriteExtra*) {
                Mod::get()->setSavedValue<std::string>("font", file);
                // 메뉴를 다시 불러와서 새 폰트 적용
                CCDirector::get()->replaceScene(
                    CCTransitionFade::create(.3f, MenuLayer::scene(false))
                );
            });
            button->setPosition({ view.width / 2, total - row * (i + .5f) });
            menu->addChild(button);
        }

        scroll->setPosition({ 20.f, 20.f });
        m_mainLayer->addChild(scroll);
        scroll->scrollToTop();
        return true;
    }

public:
    static FontPopup* create() {
        auto popup = new FontPopup();
        if (popup->init()) {
            popup->autorelease();
            return popup;
        }
        delete popup;
        return nullptr;
    }
};

class $modify(FontMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) return false;

        auto menu = this->getChildByID("bottom-menu");
        if (!menu) return true;

        auto text = rawLabel("Change\ntext", "goldFont.fnt");
        text->setAlignment(kCCTextAlignmentCenter);

        auto sprite = CircleButtonSprite::create(
            text, CircleBaseColor::Green, CircleBaseSize::MediumAlt
        );
        auto button = CCMenuItemExt::createSpriteExtra(sprite, [](CCMenuItemSpriteExtra*) {
            FontPopup::create()->show();
        });
        button->setID("change-text-button"_spr);

        menu->addChild(button);
        menu->updateLayout();
        return true;
    }
};
