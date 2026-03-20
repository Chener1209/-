#ifndef MODEL_H
#define MODEL_H

#include <time.h>

typedef enum {
    UNUSED = 0,    // 未上机
    USING = 1,     // 上机中
    CANCELLED = 2, // 已注销
    INVALID = 3    // 已失效
} CardStatus;

typedef struct {
    char cardNo[19];       // 卡号（1-18位）
    char password[9];      // 密码（1-8位）
    CardStatus status;     // 卡状态
    time_t createTime;     // 开卡时间
    time_t expireTime;     // 截止时间
    time_t lastUseTime;    // 最后使用时间
    float totalAmount;     // 累计金额
    float balance;         // 余额
    int useCount;          // 使用次数
    int isDeleted;         // 删除标志
} Card;

#endif
