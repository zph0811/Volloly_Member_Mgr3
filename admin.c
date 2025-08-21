#include <stdio.h>
#include <time.h>
#include <string.h>
#include <stdlib.h>
#include "member.h"
#include "admin.h"
#include "common.h"

#define ADMIN_INFO_FILE "data/admin_info.dat"


void admin_init(void)
{
	admin_info ai;
	FILE* fp = fopen(ADMIN_INFO_FILE, "rb");

	if(fp == NULL)
	{
		strcpy(ai.user_name, "admin");
		strcpy(ai.user_pwd, "123456");
		fp = fopen(ADMIN_INFO_FILE, "wb");
		
		if(fp)
		{
			fwrite(&ai, sizeof(ai), 1, fp);
		}
	}

	fclose(fp);

}

void admin_reg(void)
{	
	admin_info ai;
	admin_init();

	char user_name[30];
	char user_pwd[30];

	printf("用户名：");
	scanf("%s", user_name);
	printf("密码：");

	// 密码输入隐藏
	system("stty -echo");  // 关闭回显
	scanf("%s", user_pwd);
	system("stty echo");
	getchar();
	printf("\n");

	FILE* fp = fopen(ADMIN_INFO_FILE, "rb");
	if(fp == NULL)
	{
		perror("file fail!\n");
		return;
	}
	
	int found = 0;

	while(fread(&ai, sizeof(ai), 1, fp) == 1)
	{
		if(strcmp(user_name, ai.user_name) == 0 && strcmp(user_pwd, ai.user_pwd) == 0)
		{
			found = 1;
			break;
		}
	}

	if(found)
	{
		printf("登录成功！\n");
		admin_menu();
	}
	else
	{
		printf("用户名或密码错误！\n");
		press_any_key();
	}

	fclose(fp);
}

void admin_menu(void)
{
	int select;

	system("clear");

	printf("\n\n管理员菜单\n\n");
	printf("1.注册新会员\n");
	printf("2.查看所有会员\n");
	printf("3.查看入场记录\n");
	printf("4.修改会员信息\n");
	printf("5.注销会员信息\n");
	printf("6.增加管理员用户\n");
	printf("0.返回主菜单\n");
	
	while(1)
	{
		printf("\n:> ");

		if(scanf("%d", &select) != 1)
		{
			while(getchar() != '\n')
			select = -1;
		}

		switch(select)
		{
			case 0:
				{
					return;
				}
				break;

			case 1:
				{
					// 注册新会员
					member_reg();
				}
				break;

			case 2:
				{
					// 查看所有会员
					all_member_check();
				}
				break;
			case 3:
				{
					// 查看会员入场信息
					entry_records_check();

				}
				break;
			case 4:
				{
					// 修改会员信息
					member_mod();

				}
				break;
			case 5:
				{
					// 注销会员信息
					member_del();
				
				}
				break;
			case 6:
				{
					// 增加管理员用户
					add_admin();
				}
				break;
			default:
				{
					// 输入错误
					printf("\n输入错误！\n");
				}
		}
	}

}

void all_member_check(void)
{
	member_info mi;
	
	//getchar();
	system("clear");
	printf("\n\n所有会员信息\n\n");

	FILE* fp = fopen(MEMBER_INFO_FILE , "rb");
	if(fp == NULL)
	{
		perror("file open fail!\n");
		return;
	}

	while(fread(&mi, sizeof(mi), 1, fp) == 1)
	{
		if(mi.delete_state == 1) continue;
		print_member_info(&mi);
		
	}
	fclose(fp);
	press_any_key();

}

void entry_records_check(void)
{
	member_info mi;
	system("clear");
	printf("\n会员入场\n");

	FILE* fp = fopen(MEMBER_INFO_FILE, "r + b");
	if(fp == NULL)
	{
		perror("fopen, fail!\n");
		return;

	}

	long pos = -1;

	member_sea();

	if(mi.delete_state == 1)
	{
		printf("此卡已注销，无法入场！\n");
		fclose(fp);
		return;
	}
	else if(mi.expire_time < time(NULL))
	{
		printf("此卡以过期，无法入场！\n");
		fclose(fp);
		return;
	}
	else if(mi.mt == cika)
	{
		mi.remain_cnt--;
		fseek(fp, pos, SEEK_SET);
		fwrite(&mi, sizeof(mi), 1, fp);
	}

	fclose(fp);

	// 记录入场信息
	entry_record er;

	
}



void add_admin(void)
{

}
