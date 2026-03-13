#define _CRT_SECURE_NO_WARNINGS
#pragma warning(disable:6031)
#include <stdio.h>
#include "struct_user.h"
#include "enter_face.h"
#include"login.h"
#include"function.h"
#include"DataProcess.h"
 
int N = 0;//全局变量存储实际用户数
int n = -1;//用户登录后，结构体数组下标的值赋给n，用于查询等操作
int target_id;//目标账号，用于查询转账,修改密码（只要是要用到遍历查找用户都用到它）

int main()
{
	//system("mode con cols = 160 lines = 150");             //设置尺寸
	system("title Bank");                              //设置标题
	readData();
	//显示主界面
	m_page_f();
	return 0;
}


//为了更加规范写报告，我将其模块化处理
//main.c是程序执行的入口
//interface.c是用户界面显示的实现代码
//user.c是用户
//
//