#define _CRT_SECURE_NO_WARNINGS
#pragma warning(disable:6031)
#include <stdio.h>
#include<windows.h>
#include"AidKit.h"
#include "struct_user.h"
#define upNum 100
#define total_len 40
//此模块用于管理员及用户登录,返回登录状态的值，1为登录成功，0为登录失败

extern int N;
extern int n;
extern int target_id;
// 验证账号是否为9位数字
int validate_account(int u_id) {
	if (u_id < 1e8 || u_id >= 1e9) {
		return 0; // 账号长度不是9位
	}
	return 1; // 账号长度正确
}

//管理员登录
int manager_login()                              
{
	int manager_id = 54615431;                  //管理员账号 54615431 124568
	int manager_password = 124568;                //密码
	int m_login_status = 0;                           //管理员登录状态，1为正常登录，0为异常登录
	for (int i = 0; i < 3; i++)
	{
		int m_id = 0;                                 //id input
		int m_password = 0;                           //password input
		printf("=================================================\n");
		printf("管理员账号：    管理员密码：                     \n");
        scanf("%d %d", &m_id, &m_password);
		if (m_id == manager_id && manager_password == manager_password)
		{
			m_login_status = 1;
			break;
		}
		else
		{
			printf("账号或密码错误，请重试\n");
			printf("剩余次数:%d次\n", 2 - i);
		}
	}
	if (m_login_status == 0)
	{
		printf("触发系统保护，系统关闭\n");
		system("pause");
		return 0;
	}
	else
	{
		printf("登录成功,欢迎管理员\n");
		system("pause");
		system("cls");
	}
	return m_login_status;
}//管理员


int user_login() {
    int u_login_status = 0; // 登录状态
    int u_id = 0;           // 登录账号
    int u_password = 0;     // 登录密码
    int ch = 3;             // 选择是否退出
    int attempts = 4;       // 初始尝试次数

    while (1) { // 使用无限循环来实现重新开始的逻辑
        printf("请输入账号：");
        if (scanf("%d", &u_id) != 1) {
            // 如果输入的不是整数，清除缓冲区并提示错误
            while (getchar() != '\n');
            printf("无效的账号输入，请输入一串9位数字作为账号。\n");
            continue;
        }

        do {
            n = sequence_check(u_id);
            if (n == upNum + 1) {
                printf("账号不存在或有误，请重试（1）或退出（2）\n");
                ch = choice();
                if (ch == 2) {
                    u_login_status = 0;
                    return u_login_status; // 返回0表示登录失败
                }
                else if (ch == 1) {
                    // 如果用户选择重试，则跳过本次循环，重新提示输入账号
                    break;
                }
                scanf("%d", &u_id);
            }
            else break;
        } while (n == upNum + 1 || !validate_account(u_id));

        if (users[n].status == 0) {
            printf("账号冻结中，联系管理员解决\n");
            system("pause");
            cls();
            return 0; // 返回0表示登录失败
        }

        printf("您好，%s，请输入您的密码：", users[n].username);

        for (int i = 0; i < attempts; i++) {
            if (scanf("%d", &u_password) != 1) {
                // 如果输入的不是整数，清除缓冲区并提示错误
                while (getchar() != '\n');
                printf("无效的密码输入，请输入一串6位数字作为密码。\n");
                continue;
            }

            if (u_password == users[n].password) {
                u_login_status = 1;
                break;
            }
            else {
                printf("密码错误，请重试。剩余尝试次数：%d\n", attempts - i -1);
                if (i == attempts - 1) {
                    printf("检测到异常操作，账号冻结，请联系管理员解冻\n");
                    users[n].status = 0;
                    system("pause");
                    return 0; // 返回0表示登录失败
                }
            }
        }

        if (u_login_status == 1) {
            printf("登录成功!\n");
            system("pause");
            system("cls");
            return u_login_status; // 返回1表示登录成功
        }
        else {
            // 如果密码输入错误次数过多，账号被冻结，返回0表示登录失败
            return 0;
        }
    }
}