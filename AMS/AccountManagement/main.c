#define _CRT_SECURE_NO_WARNINGS
#include<stdio.h>
#include"menu.h"

int main() {
        int choice;
        while(1){
             outputmenu();
             scanf("%d", &choice);
                switch (choice) {
                        case 1:
                               printf(">>>你选择了[添加卡]功能喵\n");
                               add();
                               break;
                        case 2:
                               printf(">>>你选择了[查询卡]功能喵\n");
                               query();
                               break;
                        case 3:printf(">>>你选择了[上机]功能喵\n");break;
                        case 4:printf(">>>你选择了[下机]功能喵\n");break;
                        case 5:printf(">>>你选择了[充值]功能喵\n");break;
                        case 6:printf(">>>你选择了[退费]功能喵\n");break;
                        case 7:printf(">>>你选择了[查询统计]功能喵\n");break;
                        case 8:printf(">>>你选择了[注销卡]功能喵\n");break;
                        case 0:printf(">>>感谢使用喵，程序即将退出,ciallo～\n");break;
                        default:
                                printf(">>>输入错误，请重新输入喵：\n");
                                break;
         }
    }
     return 0;
}