#include "GameScene.h"
#include <random>

USING_NS_CC;

/* 定义 3 个关卡的预设配置 */
const LevelConfig LEVEL_1 = { 1, 1001, 4, {220.0f, 540.0f, 860.0f} };
const LevelConfig LEVEL_2 = { 2, 2024, 6, {540.0f} };
const LevelConfig LEVEL_3 = { 3, 9999, 5, {340.0f, 740.0f} };

/* --- 撤销命令模式实现 --- */
class MatchCommand : public Command {
public:
    CardSprite* matchedCardSprite;
    CardSprite* oldBottomCardSprite;
    Vec2 originalPos;
    std::vector<CardSprite*> newlyRevealedSprites;
    GameScene* scene;
    
    MatchCommand(GameScene* s, CardSprite* matched, CardSprite* oldBottom, Vec2 orig, std::vector<CardSprite*> newlyRevealed)
        : scene(s), matchedCardSprite(matched), oldBottomCardSprite(oldBottom), originalPos(orig), newlyRevealedSprites(newlyRevealed) {}
        
    void execute() override {
        /* 卡牌消除时的前向操作已经在 attemptMatch 中执行完毕 */
    }
    
    void undo() override {
        /* 恢复被刚刚翻开的底层卡牌状态 */
        for (auto sprite : newlyRevealedSprites) {
            sprite->getCardData()->isFaceUp = false;
            sprite->updateTexture();
            sprite->setHighlight(false);
            
            /* 恢复遮挡关系 */
            sprite->getCardData()->coveredBy.push_back(matchedCardSprite->getCardData());
        }

        /* 卡牌飞回原位，并在飞行结束后恢复原本的层级，避免被下层卡牌遮挡 */
        matchedCardSprite->setLocalZOrder(100);
        auto moveTo = EaseOut::create(MoveTo::create(0.2f, originalPos), 2.0f);
        auto targetSprite = matchedCardSprite;
        auto restoreZ = CallFunc::create([targetSprite]() {
            targetSprite->setLocalZOrder(targetSprite->getCardData()->originalZOrder);
        });
        matchedCardSprite->runAction(Sequence::create(moveTo, restoreZ, nullptr));
        
        /* 底部手牌堆的管理由 GameScene::onUndoClicked 统一处理 */
    }
};

class DrawCommand : public Command {
public:
    CardSprite* drawnCardSprite;
    CardSprite* oldBottomCardSprite;
    Vec2 reservePos;
    GameScene* scene;

    DrawCommand(GameScene* s, CardSprite* drawn, CardSprite* oldBottom, Vec2 resPos)
        : scene(s), drawnCardSprite(drawn), oldBottomCardSprite(oldBottom), reservePos(resPos) {}
        
    void execute() override {}
    
    void undo() override {
        /* 撤销抽牌：飞回备用牌堆并翻到背面 */
        drawnCardSprite->getCardData()->isFaceUp = false;
        drawnCardSprite->updateTexture();
        drawnCardSprite->setLocalZOrder(5);
        auto moveTo = EaseOut::create(MoveTo::create(0.2f, reservePos), 2.0f);
        drawnCardSprite->runAction(moveTo);
    }
};


Scene* GameScene::createScene() {
    return GameScene::create();
}

bool GameScene::init() {
    if (!Scene::init()) {
        return false;
    }
    
    auto visibleSize = Director::getInstance()->getVisibleSize();
    Vec2 origin = Director::getInstance()->getVisibleOrigin();

    /* 背景 */
    auto bg = LayerGradient::create(Color4B(135, 206, 235, 255), Color4B(255, 255, 255, 255));
    this->addChild(bg, 0);

    /* UI 按钮创建辅助宏 */
    auto createBtnBg = [](Label* label) {
        auto size = label->getContentSize();
        auto bg = LayerColor::create(Color4B(150, 50, 200, 200), size.width + 40, size.height + 20);
        bg->setPosition(Vec2(-20, -10));
        label->addChild(bg, -1);
    };

    /* 撤销按钮及背景底框 */
    auto label = Label::createWithSystemFont("Undo", "Arial", 48);
    createBtnBg(label);
    auto undoItem = MenuItemLabel::create(label, CC_CALLBACK_1(GameScene::onUndoClicked, this));
    undoItem->setPosition(Vec2(visibleSize.width - 150, 150));
    
    auto menu = Menu::create(undoItem, nullptr);
    menu->setPosition(Vec2::ZERO);
    this->addChild(menu, 1);
    
    /* 备用牌剩余数量文本 */
    _reserveCountLabel = Label::createWithSystemFont("24", "Arial", 48);
    _reserveCountLabel->setPosition(Vec2(visibleSize.width / 2 - 200, 150));
    this->addChild(_reserveCountLabel, 1);

    /* 关卡切换按钮 */
    auto level1Label = Label::createWithSystemFont("Level 1", "Arial", 36);
    createBtnBg(level1Label);
    auto level1Item = MenuItemLabel::create(level1Label, CC_CALLBACK_1(GameScene::onLevelClicked, this, 1));
    level1Item->setPosition(Vec2(visibleSize.width - 400, 80));

    auto level2Label = Label::createWithSystemFont("Level 2", "Arial", 36);
    createBtnBg(level2Label);
    auto level2Item = MenuItemLabel::create(level2Label, CC_CALLBACK_1(GameScene::onLevelClicked, this, 2));
    level2Item->setPosition(Vec2(visibleSize.width - 250, 80));

    auto level3Label = Label::createWithSystemFont("Level 3", "Arial", 36);
    createBtnBg(level3Label);
    auto level3Item = MenuItemLabel::create(level3Label, CC_CALLBACK_1(GameScene::onLevelClicked, this, 3));
    level3Item->setPosition(Vec2(visibleSize.width - 100, 80));

    menu->addChild(level1Item);
    menu->addChild(level2Item);
    menu->addChild(level3Item);

    _reservePilePos = Vec2(visibleSize.width / 2 - 200, 250);
    _bottomPilePos = Vec2(visibleSize.width / 2, 250);
    
    _cardLayer = Node::create();
    this->addChild(_cardLayer, 5);

    /* 默认加载关卡1 */
    loadLevel(1);

    auto listener = EventListenerTouchOneByOne::create();
    listener->onTouchBegan = CC_CALLBACK_2(GameScene::onTouchBegan, this);
    _eventDispatcher->addEventListenerWithSceneGraphPriority(listener, this);

    return true;
}

void GameScene::onLevelClicked(Ref* sender, int levelId) {
    loadLevel(levelId);
}

void GameScene::loadLevel(int levelId) {
    clearScene();
    
    if (levelId == 1) _currentConfig = LEVEL_1;
    else if (levelId == 2) _currentConfig = LEVEL_2;
    else if (levelId == 3) _currentConfig = LEVEL_3;
    else _currentConfig = LEVEL_1;
    
    setupGame();
}

void GameScene::clearScene() {
    for (auto cmd : _undoStack) delete cmd;
    _undoStack.clear();
    
    for (auto data : _allCards) delete data;
    _allCards.clear();
    
    _mainCardSprites.clear();
    _reservePile.clear();
    _bottomPile.clear();
    
    _cardLayer->removeAllChildrenWithCleanup(true);
}

void GameScene::setupGame() {
    /* 初始化并洗牌 */
    for (int suit = 0; suit < 4; ++suit) {
        for (int rank = 1; rank <= 13; ++rank) {
            CardData* data = new CardData(rank, static_cast<Suit>(suit));
            _allCards.push_back(data);
        }
    }
    
    /* 确定性随机：每次关卡使用固定种子洗牌 */
    std::mt19937 g(_currentConfig.randomSeed);
    std::shuffle(_allCards.begin(), _allCards.end(), g);

    int deckIndex = 0;
    layoutTriPeaks(deckIndex);
    layoutReserveAndBottom(deckIndex);
    
    updateHighlights();
}

void GameScene::layoutTriPeaks(int& deckIndex) {
    float scale = 0.8f;
    float cardWidth = 140 * scale;
    float cardHeight = 190 * scale;
    
    float startY = 1650;
    float offsetY = 55.0f; /* 垂直堆叠偏移量 */
    
    int numPyramids = _currentConfig.pyramidCenters.size();
    int rows = _currentConfig.numRows;

    for (int p = 0; p < numPyramids; ++p) {
        float centerX = _currentConfig.pyramidCenters[p];
        std::vector<std::vector<CardSprite*>> pyramidSprites(rows);
        
        for (int row = 0; row < rows; ++row) {
            int cardsInRow = row + 1;
            float startX = centerX - (cardsInRow - 1) * cardWidth / 2;
            
            for (int i = 0; i < cardsInRow; ++i) {
                if (deckIndex >= _allCards.size()) return;
                
                CardData* data = _allCards[deckIndex++];
                /* 仅最顶层翻开 */
                data->isFaceUp = (row == 0);
                
                auto sprite = CardSprite::create(data);
                sprite->setScale(scale);
                Vec2 pos(startX + i * cardWidth, startY - row * offsetY);
                sprite->setPosition(pos);
                data->originalPos = pos;
                data->originalZOrder = 50 - row;
                
                _cardLayer->addChild(sprite, data->originalZOrder);
                _mainCardSprites.push_back(sprite);
                pyramidSprites[row].push_back(sprite);
                
                /* 建立卡牌间的层级遮挡关系 */
                if (row > 0) {
                    if (i > 0) {
                        CardSprite* coveringSprite = pyramidSprites[row - 1][i - 1];
                        data->coveredBy.push_back(coveringSprite->getCardData());
                    }
                    if (i < cardsInRow - 1) {
                        CardSprite* coveringSprite = pyramidSprites[row - 1][i];
                        data->coveredBy.push_back(coveringSprite->getCardData());
                    }
                }
            }
        }
    }
}

void GameScene::layoutReserveAndBottom(int deckIndex) {
    /* 备用牌堆外观指示器 */
    _reserveDeckSprite = Sprite::create("card_general.png");
    _reserveDeckSprite->setScale(0.7f);
    _reserveDeckSprite->setColor(Color3B(100, 100, 100));
    _reserveDeckSprite->setPosition(_reservePilePos);
    _cardLayer->addChild(_reserveDeckSprite, 5);

    /* 剩余卡牌放入备用牌堆 */
    for (size_t i = deckIndex; i < _allCards.size() - 1; ++i) {
        CardData* data = _allCards[i];
        data->isFaceUp = false;
        auto sprite = CardSprite::create(data);
        sprite->setScale(0.7f);
        sprite->setPosition(_reservePilePos);
        sprite->setVisible(false);
        _cardLayer->addChild(sprite, 5);
        _reservePile.push_back(sprite);
    }
    
    /* 最后一张牌作为初始手牌 */
    if (_allCards.size() > 0) {
        CardData* firstBottom = _allCards.back();
        firstBottom->isFaceUp = true;
        auto firstBottomSprite = CardSprite::create(firstBottom);
        firstBottomSprite->setScale(0.7f);
        firstBottomSprite->setPosition(_bottomPilePos);
        _cardLayer->addChild(firstBottomSprite, 10);
        _bottomPile.push_back(firstBottomSprite);
    }

    updateReserveCount();
}

bool GameScene::onTouchBegan(Touch* touch, Event* event) {
    Vec2 location = touch->getLocation();
    
    /* 检查备用牌堆点击 */
    if (_reserveDeckSprite->getBoundingBox().containsPoint(location)) {
        if (!_reservePile.empty()) {
            attemptDraw();
            return true;
        }
    }

    /* 检查桌面主牌区点击，倒序遍历优先触发上层卡牌 */
    for (auto it = _mainCardSprites.rbegin(); it != _mainCardSprites.rend(); ++it) {
        CardSprite* sprite = *it;
        if (sprite->getBoundingBox().containsPoint(location) && sprite->isClickable()) {
            attemptMatch(sprite);
            return true;
        }
    }
    
    return false;
}

void GameScene::attemptMatch(CardSprite* clickedCard) {
    if (_bottomPile.empty()) return;
    
    CardSprite* currentBottom = _bottomPile.back();
    
    if (isCardMatch(clickedCard->getCardData()->rank, currentBottom->getCardData()->rank)) {
        auto it = std::find(_mainCardSprites.begin(), _mainCardSprites.end(), clickedCard);
        if (it != _mainCardSprites.end()) {
            _mainCardSprites.erase(it);
        }
        
        /* 查找并处理解除遮挡的卡牌 */
        std::vector<CardSprite*> newlyRevealed;
        for (auto sprite : _mainCardSprites) {
            auto& covers = sprite->getCardData()->coveredBy;
            auto coverIt = std::find(covers.begin(), covers.end(), clickedCard->getCardData());
            if (coverIt != covers.end()) {
                covers.erase(coverIt);
                if (covers.empty() && !sprite->getCardData()->isFaceUp) {
                    sprite->flipToFaceUp();
                    newlyRevealed.push_back(sprite);
                }
            }
        }
        
        clickedCard->setLocalZOrder(20 + _bottomPile.size());
        auto moveTo = EaseOut::create(MoveTo::create(0.25f, _bottomPilePos), 2.0f);
        clickedCard->runAction(moveTo);
        
        clickedCard->setHighlight(false);
        
        _bottomPile.push_back(clickedCard);
        
        auto cmd = new MatchCommand(this, clickedCard, currentBottom, clickedCard->getCardData()->originalPos, newlyRevealed);
        _undoStack.push_back(cmd);
        
        updateHighlights();
    }
}

void GameScene::attemptDraw() {
    if (_reservePile.empty()) return;
    
    CardSprite* drawnCard = _reservePile.back();
    _reservePile.pop_back();
    
    CardSprite* currentBottom = _bottomPile.empty() ? nullptr : _bottomPile.back();
    
    drawnCard->setVisible(true);
    drawnCard->getCardData()->isFaceUp = true;
    drawnCard->updateTexture();
    drawnCard->setLocalZOrder(20 + _bottomPile.size());
    
    auto moveTo = EaseOut::create(MoveTo::create(0.25f, _bottomPilePos), 2.0f);
    drawnCard->runAction(moveTo);
    
    _bottomPile.push_back(drawnCard);
    
    auto cmd = new DrawCommand(this, drawnCard, currentBottom, _reservePilePos);
    _undoStack.push_back(cmd);
    
    updateReserveCount();
    updateHighlights();
}

void GameScene::onUndoClicked(Ref* sender) {
    if (_undoStack.empty()) return;
    
    Command* cmd = _undoStack.back();
    _undoStack.pop_back();
    
    cmd->undo();
    
    if (auto matchCmd = dynamic_cast<MatchCommand*>(cmd)) {
        _bottomPile.pop_back();
        _mainCardSprites.push_back(matchCmd->matchedCardSprite);
    } else if (auto drawCmd = dynamic_cast<DrawCommand*>(cmd)) {
        _bottomPile.pop_back();
        _reservePile.push_back(drawCmd->drawnCardSprite);
        updateReserveCount();
    }
    
    delete cmd;
    
    updateHighlights();
}

void GameScene::updateHighlights() {
    if (_bottomPile.empty()) return;
    CardData* bottomData = _bottomPile.back()->getCardData();
    
    for (auto sprite : _mainCardSprites) {
        if (sprite->isClickable()) {
            if (isCardMatch(sprite->getCardData()->rank, bottomData->rank)) {
                sprite->setHighlight(true);
            } else {
                sprite->setHighlight(false);
            }
        } else {
            sprite->setHighlight(false);
        }
    }
}

void GameScene::updateReserveCount() {
    _reserveCountLabel->setString(std::to_string(_reservePile.size()));
    if (_reservePile.empty()) {
        _reserveDeckSprite->setVisible(false);
    } else {
        _reserveDeckSprite->setVisible(true);
    }
}
