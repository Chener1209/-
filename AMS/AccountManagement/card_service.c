#define _CRT_SECURE_NO_WARNINGS
#include "card_service.h"
#include "tool.h"
#include <stdio.h>
#include <string.h>
#include <time.h>

// 全局卡数组
Card aCard[MAX_CARD_NUM];
// 有效卡数量
int nCount = 0;

// 初始化卡数组
void initCardArray() {
    // 清空整个卡数组内存
    memset(aCard, 0, sizeof(Card) * MAX_CARD_NUM);
    // 重置有效卡数量为0
    nCount = 0;
}

// 添加卡信息（返回0成功，-1失败）
int addCard(int cardIndex) {
    // 1. 校验索引合法性
    if (cardIndex < 0 || cardIndex >= MAX_CARD_NUM) {
        printf("错误：卡索引超出范围啦～\n");
        return -1;
    }

    // 2. 校验卡号长度（1-18位）
    size_t cardNoLen = strlen(aCard[cardIndex].cardNo);
    if (cardNoLen < 1 || cardNoLen > 18) {
        printf("\n错误喵：卡号长度必须在1-18位哦（当前%zu位）\n", cardNoLen);
        return -1;
    }

    // 3. 校验密码长度（1-8位）
    size_t pwdLen = strlen(aCard[cardIndex].password);
    if (pwdLen < 1 || pwdLen > 8) {
        printf("\n错误喵：密码长度必须在1-8位哦（当前%zu位）\n", pwdLen);
        return -1;
    }

    // 4. 校验卡号唯一性（忽略已删除的卡）
    for (int i = 0; i < nCount; i++) {
        if (strcmp(aCard[i].cardNo, aCard[cardIndex].cardNo) == 0 && !aCard[i].isDeleted) {
            printf("\n错误喵：卡号%s已存在啦～\n", aCard[cardIndex].cardNo);
            return -1;
        }
    }

    // 5. 初始化卡的默认信息
    aCard[cardIndex].status = UNUSED;                  // 初始状态：未上机
    aCard[cardIndex].createTime = time(NULL);          // 开卡时间：当前时间
    // 有效期：开卡时间 + 1年（365天）
    aCard[cardIndex].expireTime = aCard[cardIndex].createTime + 365 * 24 * 3600;
    aCard[cardIndex].lastUseTime = aCard[cardIndex].createTime; // 最后使用时间：开卡时间
    aCard[cardIndex].balance = aCard[cardIndex].totalAmount;    // 余额 = 开卡金额
    aCard[cardIndex].useCount = 0;                     // 使用次数：0
    aCard[cardIndex].isDeleted = 0;                    // 未删除

    // 6. 有效卡数量+1
    nCount++;
    return 0;
}

// 根据卡号查询卡（返回卡下标，-1未找到）
int queryCard(const char* cardNo) {
    // 遍历所有有效卡，匹配卡号（忽略已删除的卡）
    for (int i = 0; i < nCount; i++) {
        if (strcmp(aCard[i].cardNo, cardNo) == 0 && !aCard[i].isDeleted) {
            return i; // 找到：返回下标
        }
    }
    return -1; // 未找到：返回-1
}

// 显示单张卡的详细信息
void showCardDetail(int cardIndex) {
    // 校验卡索引有效性
    if (cardIndex < 0 || cardIndex >= nCount || aCard[cardIndex].isDeleted) {
        printf("无效的卡信息喵～\n");
        return;
    }

    // 格式化时间戳为可读字符串（YYYY-MM-DD HH:MM:SS）
    char createTime[20], expireTime[20], lastUseTime[20];
    timeToString(aCard[cardIndex].createTime, createTime);
    timeToString(aCard[cardIndex].expireTime, expireTime);
    timeToString(aCard[cardIndex].lastUseTime, lastUseTime);

    // 转换卡状态为可读字符串（替换不安全的strcpy）
    char statusStr[20] = { 0 };
    if (aCard[cardIndex].status == UNUSED) {
        strncpy(statusStr, "未上机", sizeof(statusStr) - 1);
    }
    else if (aCard[cardIndex].status == USING) {
        strncpy(statusStr, "上机中", sizeof(statusStr) - 1);
    }
    else if (aCard[cardIndex].status == CANCELLED) {
        strncpy(statusStr, "已注销", sizeof(statusStr) - 1);
    }
    else {
        strncpy(statusStr, "已失效", sizeof(statusStr) - 1);
    }

    // 显示卡详情（格式符与参数严格对应）
    printf("\n========== 卡信息详情 ==========\n");
    printf("  卡号         状态   余额       累计金额   使用次数   上次使用时间\n");
    printf("  %-12s %-6s %-10.2f %-10.2f %-10d %-22s\n",
        aCard[cardIndex].cardNo,        // 卡号（%-12s）
        statusStr,                      // 状态（%-6s）
        aCard[cardIndex].balance,       // 余额（%-8.2f）
        aCard[cardIndex].totalAmount,   // 累计金额（%-8.2f）
        aCard[cardIndex].useCount,      // 使用次数（%-10d）
        lastUseTime);                   // 上次使用时间（%-19s）
    printf("================================\n");
}

// 显示所有卡信息
void showAllCards() {
    if (nCount == 0) {
        printf("暂无卡信息哦～\n");
        return;
    }

    printf("\n========== 卡信息列表 ==========\n");
    for (int i = 0; i < nCount; i++) {
        if (!aCard[i].isDeleted) {
            // 简化版状态判断（三元运算符）
            const char* status =
                aCard[i].status == UNUSED ? "未上机" :
                aCard[i].status == USING ? "上机中" :
                aCard[i].status == CANCELLED ? "已注销" : "已失效";

            // 打印单张卡简要信息（格式符匹配）
            printf("第%d张：卡号=%s，余额=%.2f元，状态=%s\n",
                i + 1, aCard[i].cardNo, aCard[i].balance, status);
        }
    }
    printf("================================\n");
}