#include "CardSprite.h"

USING_NS_CC;

CardSprite* CardSprite::create(CardData* data) {
    CardSprite* sprite = new (std::nothrow) CardSprite();
    if (sprite && sprite->init(data)) {
        sprite->autorelease();
        return sprite;
    }
    CC_SAFE_DELETE(sprite);
    return nullptr;
}

bool CardSprite::init(CardData* data) {
    if (!Sprite::initWithFile("card_general.png")) {
        return false;
    }
    
    _cardData = data;
    
    /* 创建层级精灵：左上角数字、左上角花色、中心大花色 */
    _rankSprite = Sprite::create();
    _rankSprite->setPosition(Vec2(35, 175));
    _rankSprite->setScale(0.8f);
    this->addChild(_rankSprite);

    _smallSuitSprite = Sprite::create();
    _smallSuitSprite->setPosition(Vec2(35, 125));
    _smallSuitSprite->setScale(0.5f);
    this->addChild(_smallSuitSprite);

    _suitSprite = Sprite::create();
    _suitSprite->setPosition(Vec2(100, 80));
    this->addChild(_suitSprite);

    updateTexture();

    return true;
}

void CardSprite::updateTexture() {
    if (!_cardData) return;

    if (_cardData->isFaceUp) {
        this->setColor(Color3B::WHITE);
        _rankSprite->setVisible(true);
        _suitSprite->setVisible(true);
        _smallSuitSprite->setVisible(true);

        std::string rankStr = getRankString();
        std::string colorStr = getColorString();
        std::string suitStr = getSuitString();

        _rankSprite->setTexture("number/small_" + colorStr + "_" + rankStr + ".png");
        _suitSprite->setTexture("suits/" + suitStr + ".png");
        _smallSuitSprite->setTexture("suits/" + suitStr + ".png");
        
    } else {
        /* 牌背状态：隐藏正面元素，并对底图做淡蓝色压暗处理 */
        this->setColor(Color3B(180, 180, 200));
        _rankSprite->setVisible(false);
        _suitSprite->setVisible(false);
        _smallSuitSprite->setVisible(false);
    }
}

void CardSprite::flipToFaceUp() {
    if (!_cardData) return;
    _cardData->isFaceUp = true;
    /* 执行缩放动画以模拟翻牌过程 */
    float origScaleX = this->getScaleX();
    float origScaleY = this->getScaleY();
    
    auto scaleDown = ScaleTo::create(0.15f, 0, origScaleY);
    auto updateCb = CallFunc::create([this]() {
        this->updateTexture();
    });
    auto scaleUp = ScaleTo::create(0.15f, origScaleX, origScaleY);
    
    this->runAction(Sequence::create(scaleDown, updateCb, scaleUp, nullptr));
}

void CardSprite::setHighlight(bool highlight) {
    if (highlight) {
        if (this->getActionByTag(1001) == nullptr) {
            auto scaleUp = ScaleBy::create(0.6f, 1.05f);
            auto scaleDown = scaleUp->reverse();
            auto seq = Sequence::create(scaleUp, scaleDown, nullptr);
            auto rep = RepeatForever::create(seq);
            rep->setTag(1001);
            this->runAction(rep);
        }
    } else {
        this->stopActionByTag(1001);
        this->setScale(0.7f); /* 恢复到布局的基础缩放比例 */
    }
}

bool CardSprite::isClickable() const {
    /* 只有在正面朝上且不被任何卡牌遮挡时，才允许点击 */
    return _cardData->isFaceUp && _cardData->coveredBy.empty();
}

std::string CardSprite::getRankString() const {
    if (_cardData->rank == 1) return "A";
    if (_cardData->rank == 11) return "J";
    if (_cardData->rank == 12) return "Q";
    if (_cardData->rank == 13) return "K";
    return std::to_string(_cardData->rank);
}

std::string CardSprite::getSuitString() const {
    switch (_cardData->suit) {
        case Suit::Spade: return "spade";
        case Suit::Heart: return "heart";
        case Suit::Club: return "club";
        case Suit::Diamond: return "diamond";
    }
    return "spade";
}

std::string CardSprite::getColorString() const {
    if (_cardData->suit == Suit::Heart || _cardData->suit == Suit::Diamond) {
        return "red";
    }
    return "black";
}
