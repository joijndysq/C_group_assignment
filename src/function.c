// #define _CRT_SECURE_NO_WARNINGS
// #pragma warning(disable:6031)
// #pragma warning(disable:6385)
#include <stdio.h>
#include <windows.h>
#include <string.h>
#include <time.h>
#include "AidKit.h"
#include "struct_user.h"
#include "login.h"
#include "enter_face.h"
#include "DataProcess.h"

extern int N;
extern int n;
extern int target_id;

//锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷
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
		opt = m_page(); //锟斤拷锟斤拷m_page锟斤拷锟斤拷值
		switch (opt)
		{
		case 1:
			if (user_login() == 1)
			{
				user_page_f();   //锟矫伙拷锟斤拷录
			}
			else break;
			break;
		case 2:
			if (manager_login() == 1)
			{
				ma_page_f();  //锟斤拷锟斤拷员锟斤拷录
			}
			else break;
			break;
		case 3:
			create();//锟斤拷锟斤拷
			break;
		case 4:
			printf("系统锟截憋拷锟斤拷...");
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
			printf("系统锟截憋拷锟斤拷...");
			break;
		}
		
		cls();
	}
}


void create() {
	if (N == upNum) {
		printf("锟斤拷锟斤拷锟矫伙拷锟斤拷锟窖撅拷锟斤到锟斤拷锟睫ｏ拷锟斤拷锟斤拷锟劫匡拷锟斤拷\n");
		return;
	}

	srand((unsigned int)time(NULL)); // 锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟�?
	int random;
	do {
		random = rand() % 100000000 + 899999999; // 锟斤拷锟斤拷1-之锟斤拷锟斤拷锟斤拷锟斤拷
	} while (sequence_check(random) != upNum + 1); // 锟斤拷锟斤拷锟斤拷锟斤拷

	users[N].acc_card = random;
	printf("锟剿号ｏ拷%d\n", users[N].acc_card);
	printf("锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷");
	scanf("%s", users[N].username);

	int iPass1, iPass2;
	printf("锟斤拷锟诫：");
	scanf("%d", &iPass1);  // 锟斤拷锟斤拷锟斤拷锟斤拷1
	printf("确锟斤拷锟斤拷锟诫：");
	scanf("%d", &iPass2); // 锟斤拷锟斤拷锟斤拷锟斤拷2

	if (iPass1 == iPass2) {
		users[N].password = iPass1;
		users[N].status = 1; // 锟剿伙拷状态为锟斤拷锟斤拷锟斤拷锟斤拷
		printf("锟斤拷锟斤拷证锟脚ｏ拷");
		scanf("%s", users[N].id_card);

		double inputMoney;
		char inputBuffer[100];
		int isValidMoney = 0;

		while (!isValidMoney) {
			printf("锟斤拷锟斤拷锟筋：");
			scanf("%s", inputBuffer);
			if (sscanf(inputBuffer, "%lf", &inputMoney) == 1 && inputMoney >= 0) {
				isValidMoney = 1;
				users[N].money = inputMoney;
			}
			else {
				printf("锟斤拷锟斤拷慕锟斤拷锟斤拷效锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷一锟斤拷锟角革拷锟侥斤拷睢n");
			}
		}

		N++; // 锟斤拷式锟矫伙拷锟斤拷锟斤拷锟斤拷1锟斤拷确锟斤拷锟斤拷锟斤拷锟矫伙拷锟窖撅拷锟斤拷锟斤拷
		printf("锟缴癸拷锟斤拷锟斤拷锟斤拷\n");
	}
	else {
		printf("锟斤拷锟斤拷锟斤拷锟诫不一锟铰ｏ拷未锟缴癸拷锟斤拷锟斤拷锟斤拷\n"); // 没锟斤拷N++锟斤拷锟斤拷锟斤拷锟斤拷值锟斤拷效
	}
}

void u_query() //锟斤拷询锟斤拷锟斤拷锟矫伙拷锟斤拷
{
	printf("锟斤拷锟脚ｏ拷%d\n", users[n].acc_card);
	printf("锟斤拷锟斤拷锟斤拷%s\n", users[n].username);
	printf("锟斤拷锟斤拷证锟脚ｏ拷%s\n", users[n].id_card);
	printf("锟斤拷锟�?%.2f\n", users[n].money);
	if (users[n].status == 1) printf("状态锟斤拷锟斤拷锟斤拷\n");
	else printf("状态锟斤拷锟斤拷锟斤拷锟斤拷\n");
	system("pause");
}

void m_query()  //锟斤拷询锟斤拷锟斤拷,锟斤拷锟斤拷员
{
	printf("锟斤拷锟斤拷锟斤拷锟剿号ｏ拷");
	scanf("%d", &target_id);
	int sequence = sequence_check(target_id);                            //锟街诧拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷使锟斤拷
	while(sequence == upNum+1)//锟剿段达拷锟斤拷只锟节癸拷锟斤拷员锟斤拷锟斤拷使锟斤拷
	{
		printf("系统锟斤拷锟睫此匡拷锟脚ｏ拷锟斤拷1锟剿筹拷锟斤拷锟斤拷2锟斤拷锟斤拷锟斤拷锟斤拷\n");
		printf("锟斤拷锟斤拷锟斤拷锟斤拷锟窖★拷锟�?");
		int ch = choice();
		while (ch < 1 || ch>2)
		{
			printf("锟斤拷锟斤拷锟斤拷锟斤拷确锟侥诧拷锟斤拷!\n");
			ch = choice();
		}
		switch (ch)
		{
		case 1:
			return;
			break;
		case 2:
			printf("锟斤拷锟斤拷锟斤拷锟剿号ｏ拷");
			scanf("%d", &target_id);
		}
	}
	printf("锟斤拷锟脚ｏ拷%d\n", users[sequence].acc_card);
	printf("锟斤拷锟斤拷锟斤拷%s\n", users[sequence].username);
	printf("锟斤拷锟斤拷证锟脚ｏ拷%s\n", users[sequence].id_card);
	printf("锟斤拷锟�?%.2f\n", users[sequence].money);
	printf("锟斤拷锟诫：%d\n", users[sequence].password);
	if (users[sequence].status == 1) printf("状态锟斤拷锟斤拷锟斤拷\n");
	else printf("状态锟斤拷锟斤拷锟斤拷锟斤拷\n");
	system("pause");
}

void save() // 锟斤拷钱模锟斤拷
{
	double MoneySave;

	while (1) {
		printf("要锟斤拷锟斤拷慕锟筋：");
		if (scanf("%lf", &MoneySave) != 1) {
			// 锟斤拷锟斤拷锟斤拷锟侥诧拷锟斤拷锟斤拷锟街ｏ拷scanf锟结返锟截达拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟绞撅拷没锟斤拷锟斤拷锟斤拷锟斤拷锟�?
			while (getchar() != '\n'); // 锟斤拷锟斤拷锟斤拷牖猴拷锟斤拷锟�?
			printf("锟斤拷锟斤拷锟斤拷效锟斤拷锟斤拷锟斤拷锟斤拷一锟斤拷锟斤拷效锟侥斤拷睢n");
			system("pause");
			continue;
		}

		if (MoneySave <= 0) {
			printf("锟斤拷锟斤拷锟斤拷效锟斤拷锟斤拷锟斤拷锟斤拷一锟斤拷锟斤拷锟斤拷锟斤拷慕锟筋。\n");
			system("pause");

		}
		else {
			break; // 锟斤拷锟斤拷锟斤拷效锟斤拷锟斤拷锟斤拷循锟斤拷
		}
	}
	printf("锟斤拷前锟斤拷锟轿拷锟�?%lf", users[n].money);
	users[n].money += MoneySave;

	printf("锟斤拷钱锟缴癸拷锟斤拷\n锟斤拷前锟斤拷锟轿拷锟�?%lf\n", users[n].money);
	system("pause");
}

//取钱模锟斤拷
void withdraw( )
{
	double MoneyD = 0.0;
	printf("锟斤拷锟斤拷锟斤拷锟斤拷要取锟斤拷慕锟筋：");
	scanf("%lf", &MoneyD);
	if (MoneyD > users[n].money)
	{
		printf("锟斤拷畈伙拷悖低筹拷锟斤拷嘶锟斤拷霞锟斤拷锟斤拷锟絓n");
		system("pause");
		return;
	}
	else
	{
		int pass;//锟斤拷证锟斤拷锟斤拷
		int pass_status = 0;
		for (int i = 0; i < 3; i++)
		{
			printf("锟斤拷锟斤拷锟斤拷锟斤拷锟诫：");
			scanf("%d", &pass);
			printf("\n");
			if (pass == users[n].password)
			{
				pass_status = 1; break;//锟斤拷锟斤拷锟斤拷确锟斤拷锟斤拷循锟斤拷
			}
			else
			{
				printf("锟斤拷锟斤拷锟斤拷锟绞ｏ拷锟斤拷锟斤拷锟斤拷%d,锟斤拷锟斤拷锟斤拷锟斤拷锟诫：",3-i);
				scanf("%d", &pass);
			}
		}
		if (pass_status == 0)
		{
			printf("锟斤拷獾斤拷斐ｏ拷锟斤拷撕锟斤拷远锟斤拷锟斤拷幔拷锟斤拷锟较碉拷锟斤拷锟皆憋拷锟�?");
			users[n].status = 0;
			system("pause");
			return;
		}
		else
		{
			users[n].money -= MoneyD;
			printf("锟斤拷前锟斤拷锟斤拷锟�?%.2lf", users[n].money);
			system("pause");
			return;
		}
	}
}

void tran_moneys() { //转锟斤拷
	double tran_money; //转锟剿的斤拷锟�?
	printf("锟斤拷锟斤拷锟斤拷要转锟剿碉拷锟剿猴拷(锟斤拷锟斤拷锟剿伙拷锟斤拷锟斤拷");
	scanf_s("%d", &target_id);
	printf("\n");
	int n_target = sequence_check(target_id);//锟斤拷锟斤拷目锟斤拷锟剿伙拷锟铰憋拷
	while (n_target==upNum+1)
	{
		printf("系统锟节诧拷锟睫此号ｏ拷锟斤拷锟斤拷锟斤拷锟诫（1锟斤拷锟斤拷锟剿筹拷锟斤拷2锟斤拷\n");
		int ch;
		do
		{
			ch = choice();
			switch (ch)
			{
			case 1://锟斤拷锟斤拷锟斤拷锟斤拷
				scanf_s("%d", &target_id);
				break;
			case 2://锟剿筹拷
				system("pause");
				return;
			}
			n_target = sequence_check(target_id);
		} while ( ch < 1 || ch>2);
	}                     
	printf("锟斤拷%d,锟矫伙拷锟斤拷锟斤拷%s转锟剿ｏ拷锟斤拷锟斤拷锟斤拷锟斤拷转锟剿斤拷睿篭n", target_id,users[n_target].username);
	scanf_s("%lf", &tran_money);
	if (tran_money > users[n].money)
	{
		printf("锟斤拷畈伙拷悖低筹拷锟斤拷嘶锟斤拷霞锟斤拷锟斤拷锟絓n");
		system("pause");
		return;
	}
	else
	{
		int pass;//锟斤拷证锟斤拷锟斤拷
		int pass_status = 0;
		for (int i = 0; i < 3; i++)
		{
			printf("锟斤拷锟斤拷锟斤拷锟斤拷锟诫：");
			scanf("%d", &pass);
			printf("\n");
			if (pass == users[n].password)
			{
				pass_status = 1; break;//锟斤拷锟斤拷锟斤拷确锟斤拷锟斤拷循锟斤拷
			}
			else
			{
				printf("锟斤拷锟斤拷锟斤拷锟绞ｏ拷锟斤拷锟斤拷锟斤拷%d,锟斤拷锟斤拷锟斤拷锟斤拷锟诫：", 3 - i);
				scanf("%d", &pass);
			}
		}
		if (pass_status == 0)
		{
			printf("锟斤拷獾斤拷斐ｏ拷锟斤拷撕锟斤拷远锟斤拷锟斤拷幔拷锟斤拷锟较碉拷锟斤拷锟皆憋拷舛砛n");
			users[n].status = 0;
			system("pause");
			return;
		}
		else
		{
			users[n].money -= tran_money;
			users[n_target].money += tran_money;
			printf("转锟剿成癸拷锟斤拷\n");
			printf("锟斤拷前锟斤拷锟斤拷锟�?%.2lf\n", users[n].money);
			system("pause");	
		}
	}
}

	
//锟解冻&锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟�?
void freeze()
{
	printf("锟斤拷锟斤拷锟斤拷锟剿号ｏ拷");
	scanf("%d", &target_id);
	int n_target = sequence_check(target_id);
	while (n_target == upNum + 1)
	{
		printf("系统锟节诧拷锟睫此号ｏ拷锟斤拷锟斤拷锟斤拷锟诫（1锟斤拷锟斤拷锟剿筹拷锟斤拷2锟斤拷\n");
		int ch;
		do
		{
			ch = choice();
			switch (ch)
			{
			case 1://锟斤拷锟斤拷锟斤拷锟斤拷
				scanf_s("%d", &target_id);
				break;
			case 2://锟剿筹拷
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
		printf("锟剿伙拷锟斤拷锟斤拷锟叫ｏ拷锟角凤拷要锟解冻锟斤拷锟角ｏ拷1锟斤拷锟斤拷锟斤拷2锟斤拷\n");
		int ch;
		do
		{
			ch = choice();
			switch (ch)
			{
			case 1:
				users[n_target].status = 1;
				printf("锟解冻锟缴癸拷锟斤拷\n");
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
		printf("锟剿伙拷锟斤拷锟斤拷锟斤拷锟角凤拷要锟斤拷锟结？锟角ｏ拷1锟斤拷锟斤拷锟斤拷2锟斤拷\n");
		int ch;
		do
		{
			ch = choice();
			switch (ch)
			{
			case 1:
				users[n_target].status = 0;
				printf("锟斤拷锟斤拷晒锟斤拷锟絓n");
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
	printf("锟斤拷锟斤拷锟斤拷锟斤拷锟皆碉拷...\n");
	printf("#");
	int pass; // 锟斤拷证锟斤拷锟斤拷
	int pass_status = 0;
	printf("锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷原锟斤拷锟诫：\n");
	for (int i = 0; i < 3; i++) {
		scanf("%d", &pass);
		if (pass == users[n].password) {
			pass_status = 1;
			break; // 锟斤拷锟斤拷锟斤拷确锟斤拷锟斤拷循锟斤拷
		}
		else {
			printf("锟斤拷锟斤拷锟斤拷锟绞ｏ拷锟斤拷锟斤拷锟斤拷%d,锟斤拷锟斤拷锟斤拷锟斤拷锟诫：", 2 - i);
			while (getchar() != '\n'); // 锟斤拷锟斤拷锟斤拷锟诫缓锟斤拷锟斤拷
		}
	}
	if (pass_status == 0) {
		printf("锟斤拷獾斤拷斐ｏ拷锟斤拷撕锟斤拷远锟斤拷锟斤拷幔拷锟斤拷锟较碉拷锟斤拷锟皆憋拷锟�?");
		users[n].status = 0;
		system("pause");
		return;
	}
	else {
		int iPass1;
		int iPass2;
		printf("锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟诫：");
		scanf("%d", &iPass1);  // 锟斤拷锟斤拷锟斤拷锟斤拷1
		while (getchar() != '\n'); // 锟斤拷锟斤拷锟斤拷锟诫缓锟斤拷锟斤拷
		printf("锟斤拷锟斤拷锟斤拷锟斤拷一锟介，确锟斤拷锟斤拷锟诫：");
		scanf("%d", &iPass2);   // 锟斤拷锟斤拷锟斤拷锟斤拷2
		while (getchar() != '\n'); // 锟斤拷锟斤拷锟斤拷锟诫缓锟斤拷锟斤拷
		if (iPass1 == iPass2) {
			users[n].password = iPass1;
			printf("******锟睫改成癸拷******\n");
			system("pause");
		}
		else {
			printf("锟斤拷锟斤拷锟斤拷锟诫不一锟斤拷\n");
			system("pause");
		}
	}
}
void m_change()
{
	printf("锟斤拷锟斤拷锟斤拷锟剿号ｏ拷");
	scanf("%d", &target_id);
	int n_target = sequence_check(target_id);//目锟斤拷锟剿猴拷锟铰憋拷
	while (n_target == upNum + 1)
	{
		printf("系统锟节诧拷锟睫此号ｏ拷锟斤拷锟斤拷锟斤拷锟诫（1锟斤拷锟斤拷锟剿筹拷锟斤拷2锟斤拷\n");
		int ch;
		do
		{
			ch = choice();
			switch (ch)
			{
			case 1://锟斤拷锟斤拷锟斤拷锟斤拷
				scanf_s("%d", &target_id);
				break;
			case 2://锟剿筹拷
				system("pause");
				return;
			default:
				break;
			}
			n_target = sequence_check(target_id);
		} while (ch < 1 || ch>2);
	}
	printf("===========================================\n");
	printf("锟剿猴拷锟斤拷锟诫：%d      锟斤拷锟斤拷证锟脚ｏ拷%s\n", users[n_target].password, users[n_target].id_card);
	printf("锟斤拷锟斤拷锟皆憋拷锟斤拷锟斤拷没锟斤拷锟斤拷荩锟絓n");
	int ch;
	do
	{
		printf("===========================================\n");
		printf("  1.锟斤拷锟斤拷锟斤拷   2.锟斤拷锟斤拷锟斤拷证锟斤拷 3.锟剿筹拷\n");
		ch = choice();
		switch (ch)
		{
		case 1://锟斤拷锟斤拷锟斤拷
			printf("===========================================\n");
			printf("锟斤拷锟斤拷锟斤拷锟斤拷锟诫并锟斤拷锟矫伙拷确锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷一锟斤拷锟斤拷锟斤拷锟斤拷");
			scanf("%d", &users[n_target].password);
			printf("锟斤拷锟斤拷锟睫改成癸拷锟斤拷\n");
			system("pause");
			break;
		case 2://锟斤拷锟斤拷锟斤拷证锟斤拷
			printf("===========================================\n");
			printf("锟斤拷锟斤拷锟斤拷锟斤拷证锟脚诧拷锟斤拷锟矫伙拷确锟较猴拷锟斤拷锟斤拷锟揭伙拷锟斤拷锟斤拷锟斤拷锟�?");
			scanf("%s", users[n_target].id_card);
			printf("锟斤拷锟斤拷证锟斤拷锟睫改成癸拷锟斤拷\n");
			system("pause");
			break;
		case 3:break;
		default: break;
		}
	} while (ch < 1 || ch>3);

}