#ifndef __GAME_LOGIC_H__
#define __GAME_LOGIC_H__

#include "cocos2d.h"
#include <vector>
#include <algorithm>
#include <cmath>

/* 定义花色枚举 */
enum class Suit {
    Spade, Heart, Club, Diamond
};

/* 卡牌核心数据结构 */
struct CardData {
    int rank; /* 点数 1-13 (A-K) */
    Suit suit;
    bool isFaceUp;
    
    /* 倒金字塔堆叠逻辑：记录当前卡牌被哪些卡牌覆盖 */
    std::vector<CardData*> coveredBy;
    
    /* 用于撤销操作的位置和层级记录 */
    cocos2d::Vec2 originalPos;
    int originalZOrder;
    
    CardData(int r, Suit s) : rank(r), suit(s), isFaceUp(false), originalZOrder(0) {}
};

/* 关卡布局配置结构体 */
struct LevelConfig {
    int levelId;
    unsigned int randomSeed; /* 用于确定性发牌的随机种子 */
    int numRows; /* 金字塔的层数 */
    std::vector<float> pyramidCenters; /* 金字塔的主峰 X 坐标列表 */
};

/* 检查两张卡牌是否相邻（支持A和K相连） */
inline bool isCardMatch(int rank1, int rank2) {
    int diff = std::abs(rank1 - rank2);
    return diff == 1 || diff == 12;
}

/* 撤销系统命令基类 */
class Command {
public:
    virtual ~Command() {}
    virtual void execute() = 0;
    virtual void undo() = 0;
};

#endif // __GAME_LOGIC_H__
