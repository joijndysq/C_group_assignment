#ifndef __STRUCT_USER_H
#define __STRUCT_USER_H

#include <string.h>
#include <windows.h>
#include <stdlib.h>
#include <time.h>
#define upNum 100


//int N = 0;//全局变量存储实际用户数
//int n=-1;//用户登录后，结构体数组下标的值赋给n，用于查询等操作
//int target_id;//目标账号，用于查询转账

typedef struct user
{
	int acc_card;                       //账号为10位
	int password;                        //六位密码
	char username[10];                  //用户名
	char id_card[10];                   //
	double money;                       //**账户余额
	int status;                         //账户状态，0为冻结，1为正常
}su;  //将struct user命名为su

su users[upNum];                          //设置用户数

#endif
