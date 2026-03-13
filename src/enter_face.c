#define _CRT_SECURE_NO_WARNINGS
#pragma warning(disable:6031)
#include <stdio.h>
#include "struct_user.h"
#include "AidKit.h"

extern int N;
//统一变量功能 i接受choice的值
//该模块用于显示用户操作页面，并接受操作值
// 进入界面的显示
int m_page() {
	printff('#');
	printff('#');
	printf("||                                        ||\n");
	printf("||                                        ||\n");
	printf("||         1.用户登录   2.管理员登录      ||\n");
	printf("||         3.开户       4.退出系统        ||\n");
	printf("||                                      ||\n");
	printf("||                                        ||\n");
	printff('#');
	int i = choice();
	while (i < 1 || i > 4) {
		printf("请输入正确的操作!\n");
		i = choice();
	}
	return i;
}
//用户界面
int user_page()
{
	printff('#');
	printff('#');
	printf("\n");
	printf("\n");
	printf("           1.取钱       2.存钱                   \n");
	printf("           3.转账(行内) 4.查询                   \n");
	printf("           5.主页面退出 6.修改信息                \n");
	printf("                                          \n");
	printff('+');
	int i = choice();                                                   //获取操作命令
	while (i < 1 || i>6)
	{
		printf("请输入正确的操作!\n");
		i = choice();
	}
	return i;
}

//管理员主页
int ma_page() {
	printff('#');
	printff('#');
	printf("\n");
	printf("\n");
	printf("\n");
	printf("           1.信息查询                            \n");
	printf("           2.冻结&解冻账号                       \n");
	printf("           3.修改信息                            \n");
	printf("           4.退出                                \n");
	printff('+');
	int i = choice();                                                   //获取操作命令
	while (i < 1 || i>6)
	{
		printf("请输入正确的操作!\n");
		i = choice();
	}
	return i;
}
