#include <stdio.h>
#include <stdlib.h>
#include "common.h"


void press_any_key(void)
{
        printf("\n请按任意键返回...\n");
        // 关闭终端行缓冲和回显功能
        system("stty -icanon -echo");
        getchar();
        // 恢复终端行缓冲和回显功能
        system("stty icanon echo");
}
