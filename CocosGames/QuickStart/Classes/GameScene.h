#ifndef __GAME_SCENE_H__
#define __GAME_SCENE_H__

#include "cocos2d.h"
#include "GameLogic.h"
#include "CardSprite.h"

class GameScene : public cocos2d::Scene {
public:
    static cocos2d::Scene* createScene();
    virtual bool init();
    CREATE_FUNC(GameScene);

    void onUndoClicked(cocos2d::Ref* sender);
    void onLevelClicked(cocos2d::Ref* sender, int levelId);

private:
    LevelConfig _currentConfig;
    std::vector<CardData*> _allCards; /* 用于统一管理内存 */
    std::vector<CardSprite*> _mainCardSprites; /* 主牌区卡牌 */
    std::vector<CardSprite*> _reservePile; /* 备用牌堆 */
    std::vector<CardSprite*> _bottomPile; /* 底牌堆 */

    cocos2d::Label* _reserveCountLabel;
    cocos2d::Sprite* _reserveDeckSprite; /* 备用牌堆外观指示器 */
    cocos2d::Node* _cardLayer; /* 用于统一管理所有卡牌精灵的挂载节点 */

    /* 撤销操作的历史栈 */
    std::vector<Command*> _undoStack;

    /* 关键位置记录 */
    cocos2d::Vec2 _bottomPilePos;
    cocos2d::Vec2 _reservePilePos;

    void setupGame();
    void layoutTriPeaks(int& deckIndex);
    void layoutReserveAndBottom(int deckIndex);
    void clearScene();
    void loadLevel(int levelId);

    bool onTouchBegan(cocos2d::Touch* touch, cocos2d::Event* event);

    void attemptMatch(CardSprite* clickedCard);
    void attemptDraw();

    void checkReveals();
    void updateReserveCount();
    void updateHighlights();
};

#endif // __GAME_SCENE_H__
