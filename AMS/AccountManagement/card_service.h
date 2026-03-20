#ifndef CARD_SERVICE_H
#define CARD_SERVICE_H

#include "model.h"
#include "global.h"

// 初始化卡数组
void initCardArray();

// 添加卡信息（核心业务函数）
int addCard(int cardIndex);

// 显示所有卡信息（以列表形式）
void showAllCards();

int queryCard(const char* cardNo);
// 新增：显示单张卡详情
void showCardDetail(int cardIndex);


#endif