#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <Geode/modify/CCLabelBMFont.hpp>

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
    static constexpr int PER_PAGE = 6;
    std::vector<std::string> m_fonts;
    std::vector<CCNode*> m_items;
    CCLabelBMFont* m_pageLabel = nullptr;
    int m_page = 0;

    bool init() {
        if (!Popup::init(340.f, 270.f)) return false;
        this->setTitle("Select Font");

        m_fonts = { "bigFont.fnt", "chatFont.fnt" };
        for (int i = 1; i <= 59; i++) {
            m_fonts.push_back(fmt::format("gjFont{:02}.fnt", i));
        }

        m_pageLabel = rawLabel("1", "goldFont.fnt");
        m_pageLabel->setScale(.5f);
        m_pageLabel->setPosition({ 170.f, 18.f });
        m_mainLayer->addChild(m_pageLabel);

        // 왼쪽/오른쪽 화살표
        for (int dir : { -1, 1 }) {
            auto spr = CCSprite::createWithSpriteFrameName("GJ_arrow_01_001.png");
            spr->setFlipX(dir > 0);
            spr->setScale(.7f);
            auto arrow = CCMenuItemExt::createSpriteExtra(spr, [this, dir](CCMenuItemSpriteExtra*) {
                this->showPage(m_page + dir);
            });
            arrow->setPosition({ dir < 0 ? 20.f : 320.f, 128.f });
            m_buttonMenu->addChild(arrow);
        }

        // 지금 고른 폰트가 있는 페이지부터 보여줌
        auto current = selectedFont();
        int start = 0;
        for (size_t i = 0; i < m_fonts.size(); i++) {
            if (m_fonts[i] == current) start = static_cast<int>(i) / PER_PAGE;
        }
        this->showPage(start);
        return true;
    }

    void showPage(int page) {
        int count = static_cast<int>(m_fonts.size());
        int pages = (count + PER_PAGE - 1) / PER_PAGE;
        m_page = (page + pages) % pages;

        for (auto item : m_items) item->removeFromParent();
        m_items.clear();

        for (int row = 0; row < PER_PAGE; row++) {
            int index = m_page * PER_PAGE + row;
            if (index >= count) break;

            auto file = m_fonts[index];
            auto name = file == "bigFont.fnt"
                ? std::string("Pusab (Default)")
                : fmt::format("{}  Abc 123", file.substr(0, file.size() - 4));

            auto label = rawLabel(name.c_str(), file.c_str());
            if (!label) continue;
            label->limitLabelWidth(240.f, .6f, .1f);
            if (file == selectedFont()) label->setColor({ 100, 255, 100 });

            auto button = CCMenuItemExt::createSpriteExtra(label, [file](CCMenuItemSpriteExtra*) {
                Mod::get()->setSavedValue<std::string>("font", file);
                // 메뉴를 다시 불러와서 새 폰트 적용
                CCDirector::get()->replaceScene(
                    CCTransitionFade::create(.3f, MenuLayer::scene(false))
                );
            });
            button->setPosition({ 170.f, 212.f - row * 33.f });
            m_buttonMenu->addChild(button);
            m_items.push_back(button);
        }

        m_pageLabel->setString(fmt::format("{} / {}", m_page + 1, pages).c_str());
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
