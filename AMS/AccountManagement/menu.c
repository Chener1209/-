#define _CRT_SECURE_NO_WARNINGS 1
#include<stdio.h>
#include"menu.h"
#include "card_service.h"
#include"tool.h"
#include <string.h>

void outputmenu() {
    printf("欢迎使用武汉理工网吧喵～\n");
    printf("========== 菜单 ==========\n");
    printf("1.添加卡\n2.查询卡\n3.上机\n4.下机\n5.充值\n6.退费\n7.查询统计\n8.注销卡\n0.退出");
    printf("请选择菜单项编号喵(0-8):");
}

void add() {
    printf("========== 添加卡信息 ==========\n");
    int newCardIndex = nCount;
    //判断会不会越界
    if (newCardIndex >= MAX_CARD_NUM) {
        printf("卡数量已达上限，无法添加！\n");
        printf("按任意键返回主菜单...");
        getchar();
        return;
    }
    printf("请输入卡号喵（1-18位）：");
    scanf("%s", aCard[newCardIndex].cardNo);
    printf("请输入密码喵（1-8位）：");
    scanf("%s", aCard[newCardIndex].password);
    printf("请输入开卡金额喵（元）：");
    scanf("%f", &aCard[newCardIndex].totalAmount);

    int result= addCard(newCardIndex);
    if (result == 0) {
        nCount++;
        printf("\n添加成功喵！当前卡信息列表：\n");
        showCardDetail(newCardIndex);
    }
    else {
        memset(&aCard[newCardIndex], 0, sizeof(Card)); // 清空错误输入
        printf("添加失败喵！\n");}
 }

// 新增：查询卡交互逻辑
void query() {
    clearScreen();
    printf("========== 查询卡信息 ==========\n");

    char cardNo[19]; // 存储用户输入的查询卡号
    printf("请输入要查询的卡号：");
    scanf("%s", cardNo);

    // 调用业务层查询函数
    int cardIndex = queryCard(cardNo);
    if (cardIndex != -1) {
        // 找到卡号：显示详情
        printf("\n找到卡号【%s】的信息：\n", cardNo);
        showCardDetail(cardIndex);
    }
    else {
        // 未找到卡号：提示
        printf("\n未找到卡号【%s】的信息！\n", cardNo);
    }

    printf("\n按任意键返回主菜单...");
    getchar();
    getchar();
}