#define _CRT_SECURE_NO_WARNINGS
#pragma warning(disable:6031)
#pragma warning(disable:6385)

#include <stdio.h>
#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>
#endif
#include "struct_user.h"
#define total_len 40
extern int N;             //全局变量
//清屏函数
void cls()  
{
	#ifdef _WIN32
	system("cls");
	#else
	system("clear");
	#endif
}

void pause_screen()
{
	#ifdef _WIN32
	system("pause");
	#else
	printf("按回车继续...");
	while (getchar() != '\n');
	#endif
}

// choice() 函数确保接收到的输入是有效的整数
int choice() {
	int choice;
	printf("请输入选择：");
	if (scanf("%d", &choice) != 1) { // 检查输入是否为整数
		// 清空输入缓冲区，以防止死循环
		while (getchar() != '\n');
		printf("无效的输入，请输入一个数字。\n");
		return -1; // 返回一个特殊值表示输入无效
	}
	// 检查是否有额外的字符输入
	if (scanf("%*[^\n]") != 0) { // 如果还有未处理的输入
		while (getchar() != '\n'); // 清空输入缓冲区
		printf("无效的输入，请输入一个数字。\n");
		return -1; // 返回一个特殊值表示输入无效
	}
	return choice;
}

int sequence_check(int qid)                         //序列遍历函数
{
	int sequence_ans = upNum + 1;
	for (int i = 0; i < N; i++)
	{
		if (users[i].acc_card == qid)
		{
			sequence_ans = i;
			break;
		}
	}
	return sequence_ans;
}

//打印进度条
void printff(char shape) {
	for (int i = 0; i <= total_len; i++) {
		printf("\r||");
		for (int j = 0; j < i; j++) {//打印进度条
			printf("%c", shape);

		}
		for (int j = i; j < total_len; j++) {//覆盖刷新
			printf(" ");
		}
		printf("||");
		fflush(stdout);
		#ifdef _WIN32
		Sleep(10);
		#else
		usleep(10 * 1000);
		#endif
	}
	printf("\n");
}