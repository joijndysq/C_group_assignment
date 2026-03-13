#define _CRT_SECURE_NO_WARNINGS
#pragma warning(disable:6031)
#pragma warning(disable:6385)
#include <stdio.h>
#include<windows.h>
#include<string.h>
#include <time.h>
#include"AidKit.h"
#include "struct_user.h"
#include"login.h"
#include"enter_face.h"
#include"DataProcess.h"

extern int N;
extern int n;
extern int target_id;

//函数声明部分
void m_page_f();
void ma_page_f();
void user_page_f();
void create();
void m_query();
void u_query();
void save();
void withdraw();
void freeze();
void change_password();
void m_change();
void tran_moneys();


void m_page_f()
{
	int opt;
	do
	{
		opt = m_page(); //接受m_page返回值
		switch (opt)
		{
		case 1:
			if (user_login() == 1)
			{
				user_page_f();   //用户登录
			}
			else break;
			break;
		case 2:
			if (manager_login() == 1)
			{
				ma_page_f();  //管理员登录
			}
			else break;
			break;
		case 3:
			create();//开户
			break;
		case 4:
			printf("系统关闭中...");
			break;
		}
		writeData();
		readData();
	} while (opt != 4);
}

void ma_page_f()
{
	int opt=NULL;
	while (manager_login != 0 && opt != 4)
	{
		opt = ma_page();
		switch (opt)
		{
		case 1:
			m_query();
			break;
		case 2:
			freeze();
			break;
		case 3:
			m_change();
			break;
		case 4:
			system("pause");
			break;
		}
		cls();
	}
}

void user_page_f()
{
	int opt = NULL;
	while (n != upNum+1 && opt != 5)
	{
		opt = user_page();
		switch (opt)
		{
		case 1:
			withdraw();
			break;
		case 2:
			save();
			break;
		case 3:
			tran_moneys(target_id);
			break;
		case 4:
			u_query();
			break;
		case 5:
			break;
		case 6:
			change_password();
			break;
		case 7:
			printf("系统关闭中...");
			break;
		}
		
		cls();
	}
}


void create() {
	if (N == upNum) {
		printf("银行用户数已经达到上限，不能再开户\n");
		return;
	}

	srand((unsigned int)time(NULL)); // 设置随机数种子
	int random;
	do {
		random = rand() % 100000000 + 899999999; // 生成1-之间的随机数
	} while (sequence_check(random) != upNum + 1); // 遍历查重

	users[N].acc_card = random;
	printf("账号：%d\n", users[N].acc_card);
	printf("户主姓名：");
	scanf("%s", users[N].username);

	int iPass1, iPass2;
	printf("密码：");
	scanf("%d", &iPass1);  // 输入密码1
	printf("确认密码：");
	scanf("%d", &iPass2); // 输入密码2

	if (iPass1 == iPass2) {
		users[N].password = iPass1;
		users[N].status = 1; // 账户状态为“正常”
		printf("身份证号：");
		scanf("%s", users[N].id_card);

		double inputMoney;
		char inputBuffer[100];
		int isValidMoney = 0;

		while (!isValidMoney) {
			printf("存入金额：");
			scanf("%s", inputBuffer);
			if (sscanf(inputBuffer, "%lf", &inputMoney) == 1 && inputMoney >= 0) {
				isValidMoney = 1;
				users[N].money = inputMoney;
			}
			else {
				printf("输入的金额无效，请重新输入一个非负的金额。\n");
			}
		}

		N++; // 正式用户数增加1，确认了新用户已经加入
		printf("成功开户！\n");
	}
	else {
		printf("两次密码不一致，未成功开户！\n"); // 没有N++，则读入的值无效
	}
}

void u_query() //查询函数用户用
{
	printf("卡号：%d\n", users[n].acc_card);
	printf("姓名：%s\n", users[n].username);
	printf("身份证号：%s\n", users[n].id_card);
	printf("余额：%.2f\n", users[n].money);
	if (users[n].status == 1) printf("状态：正常\n");
	else printf("状态：冻结中\n");
	system("pause");
}

void m_query()  //查询函数,管理员
{
	printf("请输入账号：");
	scanf("%d", &target_id);
	int sequence = sequence_check(target_id);                            //局部变量，函数内使用
	while(sequence == upNum+1)//此段代码只在管理员部分使用
	{
		printf("系统内无此卡号！按1退出，按2重新输入\n");
		printf("请输入你的选择：");
		int ch = choice();
		while (ch < 1 || ch>2)
		{
			printf("请输入正确的操作!\n");
			ch = choice();
		}
		switch (ch)
		{
		case 1:
			return;
			break;
		case 2:
			printf("请输入账号：");
			scanf("%d", &target_id);
		}
	}
	printf("卡号：%d\n", users[sequence].acc_card);
	printf("姓名：%s\n", users[sequence].username);
	printf("身份证号：%s\n", users[sequence].id_card);
	printf("余额：%.2f\n", users[sequence].money);
	printf("密码：%d\n", users[sequence].password);
	if (users[sequence].status == 1) printf("状态：正常\n");
	else printf("状态：冻结中\n");
	system("pause");
}

void save() // 存钱模块
{
	double MoneySave;

	while (1) {
		printf("要存入的金额：");
		if (scanf("%lf", &MoneySave) != 1) {
			// 如果输入的不是数字，scanf会返回错误，清除缓冲区并提示用户重新输入
			while (getchar() != '\n'); // 清除输入缓冲区
			printf("输入无效，请输入一个有效的金额。\n");
			system("pause");
			continue;
		}

		if (MoneySave <= 0) {
			printf("输入无效，请输入一个大于零的金额。\n");
			system("pause");

		}
		else {
			break; // 输入有效，跳出循环
		}
	}
	printf("当前余额为：%lf", users[n].money);
	users[n].money += MoneySave;

	printf("存钱成功！\n当前余额为：%lf\n", users[n].money);
	system("pause");
}

//取钱模块
void withdraw( )
{
	double MoneyD = 0.0;
	printf("请输入您要取款的金额：");
	scanf("%lf", &MoneyD);
	if (MoneyD > users[n].money)
	{
		printf("余额不足，系统将退回上级界面\n");
		system("pause");
		return;
	}
	else
	{
		int pass;//验证身份
		int pass_status = 0;
		for (int i = 0; i < 3; i++)
		{
			printf("请输入密码：");
			scanf("%d", &pass);
			printf("\n");
			if (pass == users[n].password)
			{
				pass_status = 1; break;//密码正确跳出循环
			}
			else
			{
				printf("密码错误，剩余次数：%d,请重新输入：",3-i);
				scanf("%d", &pass);
			}
		}
		if (pass_status == 0)
		{
			printf("检测到异常，账号自动冻结，请联系管理员解冻");
			users[n].status = 0;
			system("pause");
			return;
		}
		else
		{
			users[n].money -= MoneyD;
			printf("当前余额是%.2lf", users[n].money);
			system("pause");
			return;
		}
	}
}

void tran_moneys() { //转账
	double tran_money; //转账的金额
	printf("请输入要转账的账号(本行账户）：");
	scanf_s("%d", &target_id);
	printf("\n");
	int n_target = sequence_check(target_id);//设置目标账户下标
	while (n_target==upNum+1)
	{
		printf("系统内查无此号，重新输入（1）或退出（2）\n");
		int ch;
		do
		{
			ch = choice();
			switch (ch)
			{
			case 1://重新输入
				scanf_s("%d", &target_id);
				break;
			case 2://退出
				system("pause");
				return;
			}
			n_target = sequence_check(target_id);
		} while ( ch < 1 || ch>2);
	}                     
	printf("给%d,用户名：%s转账！！请输入转账金额：\n", target_id,users[n_target].username);
	scanf_s("%lf", &tran_money);
	if (tran_money > users[n].money)
	{
		printf("余额不足，系统将退回上级界面\n");
		system("pause");
		return;
	}
	else
	{
		int pass;//验证身份
		int pass_status = 0;
		for (int i = 0; i < 3; i++)
		{
			printf("请输入密码：");
			scanf("%d", &pass);
			printf("\n");
			if (pass == users[n].password)
			{
				pass_status = 1; break;//密码正确跳出循环
			}
			else
			{
				printf("密码错误，剩余次数：%d,请重新输入：", 3 - i);
				scanf("%d", &pass);
			}
		}
		if (pass_status == 0)
		{
			printf("检测到异常，账号自动冻结，请联系管理员解冻\n");
			users[n].status = 0;
			system("pause");
			return;
		}
		else
		{
			users[n].money -= tran_money;
			users[n_target].money += tran_money;
			printf("转账成功！\n");
			printf("当前余额是%.2lf\n", users[n].money);
			system("pause");	
		}
	}
}

	
//解冻&冻结操作部分
void freeze()
{
	printf("请输入账号：");
	scanf("%d", &target_id);
	int n_target = sequence_check(target_id);
	while (n_target == upNum + 1)
	{
		printf("系统内查无此号，重新输入（1）或退出（2）\n");
		int ch;
		do
		{
			ch = choice();
			switch (ch)
			{
			case 1://重新输入
				scanf_s("%d", &target_id);
				break;
			case 2://退出
				system("pause");
				return;
			default:
				break;
			}
			n_target = sequence_check(target_id);
		} while (ch < 1 || ch>2);
	}
	if (users[n_target].status == 0)
	{
		printf("账户冻结中，是否要解冻？是（1），否（2）\n");
		int ch;
		do
		{
			ch = choice();
			switch (ch)
			{
			case 1:
				users[n_target].status = 1;
				printf("解冻成功！\n");
				system("pause");
				break;
			case 2:
				break;
			default:
				break;
			}
		} while (ch < 1 || ch>2);
	}
	else if (users[n_target].status == 1)
	{
		printf("账户正常，是否要冻结？是（1），否（2）\n");
		int ch;
		do
		{
			ch = choice();
			switch (ch)
			{
			case 1:
				users[n_target].status = 0;
				printf("冻结成功！\n");
				system("pause");
				break;
			case 2:
				break;
			default:
				break;
			}
		} while (ch < 1 || ch>2);
	}
}

void change_password() {
	printf("处理中请稍等...\n");
	printf("#");
	int pass; // 验证身份
	int pass_status = 0;
	printf("请输入您的原密码：\n");
	for (int i = 0; i < 3; i++) {
		scanf("%d", &pass);
		if (pass == users[n].password) {
			pass_status = 1;
			break; // 密码正确跳出循环
		}
		else {
			printf("密码错误，剩余次数：%d,请重新输入：", 2 - i);
			while (getchar() != '\n'); // 清理输入缓冲区
		}
	}
	if (pass_status == 0) {
		printf("检测到异常，账号自动冻结，请联系管理员解冻");
		users[n].status = 0;
		system("pause");
		return;
	}
	else {
		int iPass1;
		int iPass2;
		printf("请输入新密码：");
		scanf("%d", &iPass1);  // 输入密码1
		while (getchar() != '\n'); // 清理输入缓冲区
		printf("请再输入一遍，确认密码：");
		scanf("%d", &iPass2);   // 输入密码2
		while (getchar() != '\n'); // 清理输入缓冲区
		if (iPass1 == iPass2) {
			users[n].password = iPass1;
			printf("******修改成功******\n");
			system("pause");
		}
		else {
			printf("两次密码不一致\n");
			system("pause");
		}
	}
}
void m_change()
{
	printf("请输入账号：");
	scanf("%d", &target_id);
	int n_target = sequence_check(target_id);//目标账号下标
	while (n_target == upNum + 1)
	{
		printf("系统内查无此号，重新输入（1）或退出（2）\n");
		int ch;
		do
		{
			ch = choice();
			switch (ch)
			{
			case 1://重新输入
				scanf_s("%d", &target_id);
				break;
			case 2://退出
				system("pause");
				return;
			default:
				break;
			}
			n_target = sequence_check(target_id);
		} while (ch < 1 || ch>2);
	}
	printf("===========================================\n");
	printf("账号密码：%d      身份证号：%s\n", users[n_target].password, users[n_target].id_card);
	printf("请管理员核验用户身份！\n");
	int ch;
	do
	{
		printf("===========================================\n");
		printf("  1.改密码   2.改身份证号 3.退出\n");
		ch = choice();
		switch (ch)
		{
		case 1://改密码
			printf("===========================================\n");
			printf("输入新密码并与用户确认密码后进行下一步操作：");
			scanf("%d", &users[n_target].password);
			printf("密码修改成功！\n");
			system("pause");
			break;
		case 2://改身份证号
			printf("===========================================\n");
			printf("输入身份证号并与用户确认后进行下一步操作：");
			scanf("%s", users[n_target].id_card);
			printf("身份证号修改成功！\n");
			system("pause");
			break;
		case 3:break;
		default: break;
		}
	} while (ch < 1 || ch>3);

}