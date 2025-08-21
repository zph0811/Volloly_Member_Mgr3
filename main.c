#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "member.h"
#include "admin.h"

int main()
{
	// CUI 菜单式界面
	int op;

	printf("欢迎使用本系统！\n\n");
	printf("操作说明：\n");
	printf("1. 显示会员信息\n");
	printf("2. 查询会员信息\n");
	printf("3. 管理员登录\n");
	printf("0. 退出系统\n");


	while(1)
	{
		printf("\n:> ");
	
		if(scanf("%d", &op) != 1)
		{
			// 输入失败
			// 清空标准输入缓冲区，以免影响下一次 scanf 调用
			while(getchar() != '\n');

			op = -1;
		}

		switch(op)
		{
			case 0:
				{
					printf("\n感谢您的使用，期待下次再见！\n");
					exit(0); 
				}
				break;

			case 1:
				{
					//显示会员信息
					member_show();			
				}
				break;
			
			case 2:
				{
					// 查询会员信息
					member_sea();
				}
				break;

			case 3:
				{
					// 管理员登录
					admin_reg();
				}
				break;

			default:
				{
					// 输入错误
					printf("\n输入错误，请重新输入！\n");
				}
		}
	}

	return 0;
}
