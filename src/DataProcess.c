#define _CRT_SECURE_NO_WARNINGS
#pragma warning(disable:6031)

#include <stdio.h>
#include "struct_user.h"

extern int N;

void readData()
{
	FILE* fp;  //用于文件操作
	int i = 0;
	//从文件中取出余额
	if ((fp = fopen("account.txt", "a+")) == NULL)
	{
		printf("data file cannot open!");
		exit(0);
	}
	while (fscanf(fp, "%d %d %s %s %lf %d", &users[i].acc_card, &users[i].password, users[i].username,users[i].id_card ,& users[i].money, &users[i].status) != EOF)
	{
		i++;
	}
	N = i; //用全局变量存储用户的总人数
	fclose(fp);
	return;
}

/*将数据保存到文件中*/
void writeData()
{
	FILE* fp;  //用于文件操作
	int i = 0;
	//保存余额
	if ((fp = fopen("account.txt", "w")) == NULL)
	{
		printf("data file cannot open!");
		exit(0);
	}
	for (i = 0; i < N; i++)
		fprintf(fp, "%d %d %s %s %lf %d \n", users[i].acc_card, users[i].password, users[i].username,users[i].id_card ,users[i].money, users[i].status);
	fclose(fp);
}