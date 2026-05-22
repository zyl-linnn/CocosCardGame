#ifndef __CARD_SPRITE_H__
#define __CARD_SPRITE_H__

#include "cocos2d.h"
#include "GameLogic.h"

class CardSprite : public cocos2d::Sprite {
public:
    static CardSprite* create(CardData* data);
    virtual bool init(CardData* data);

    CardData* getCardData() const { return _cardData; }

    void updateTexture();
    bool isClickable() const;
    void flipToFaceUp();
    void setHighlight(bool highlight);

private:
    CardData* _cardData;
    cocos2d::Sprite* _suitSprite;
    cocos2d::Sprite* _rankSprite;
    cocos2d::Sprite* _smallSuitSprite;

    std::string getRankString() const;
    std::string getSuitString() const;
    std::string getColorString() const;
};

#endif // __CARD_SPRITE_H__
