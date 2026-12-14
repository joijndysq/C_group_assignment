#define _CRT_SECURE_NO_WARNINGS
#pragma warning(disable:6031)

#include <stdio.h>
#include <string.h>
#include <sqlite3.h>
#include "struct_user.h"

extern int N;

#define DB_PATH "bank.db"

static sqlite3* open_database()
{
	sqlite3* db = NULL;
	if (sqlite3_open(DB_PATH, &db) != SQLITE_OK)
	{
		printf("数据库打开失败: %s\n", sqlite3_errmsg(db));
		if (db != NULL)
		{
			sqlite3_close(db);
		}
		return NULL;
	}
	return db;
}

static int init_schema(sqlite3* db)
{
	const char* create_table_sql =
		"CREATE TABLE IF NOT EXISTS accounts ("
		"acc_card INTEGER PRIMARY KEY,"
		"password INTEGER NOT NULL,"
		"username TEXT NOT NULL,"
		"id_card TEXT NOT NULL,"
		"money REAL NOT NULL,"
		"status INTEGER NOT NULL"
		");";

	char* error_message = NULL;
	if (sqlite3_exec(db, create_table_sql, NULL, NULL, &error_message) != SQLITE_OK)
	{
		printf("建表失败: %s\n", error_message);
		sqlite3_free(error_message);
		return 0;
	}
	return 1;
}

void readData()
{
	sqlite3* db = open_database();
	sqlite3_stmt* statement = NULL;
	const char* select_sql =
		"SELECT acc_card, password, username, id_card, money, status "
		"FROM accounts ORDER BY acc_card;";
	int i = 0;

	if (db == NULL)
	{
		N = 0;
		return;
	}

	if (!init_schema(db))
	{
		sqlite3_close(db);
		N = 0;
		return;
	}

	if (sqlite3_prepare_v2(db, select_sql, -1, &statement, NULL) != SQLITE_OK)
	{
		printf("查询准备失败: %s\n", sqlite3_errmsg(db));
		sqlite3_close(db);
		N = 0;
		return;
	}

	while (sqlite3_step(statement) == SQLITE_ROW)
	{
		if (i >= upNum)
		{
			printf("用户数量超过上限 %d，超出部分将被忽略。\n", upNum);
			break;
		}

		users[i].acc_card = sqlite3_column_int(statement, 0);
		users[i].password = sqlite3_column_int(statement, 1);

		const unsigned char* username = sqlite3_column_text(statement, 2);
		const unsigned char* id_card = sqlite3_column_text(statement, 3);
		snprintf(users[i].username, sizeof(users[i].username), "%s", username ? (const char*)username : "");
		snprintf(users[i].id_card, sizeof(users[i].id_card), "%s", id_card ? (const char*)id_card : "");

		users[i].money = sqlite3_column_double(statement, 4);
		users[i].status = sqlite3_column_int(statement, 5);
		i++;
	}

	N = i;
	sqlite3_finalize(statement);
	sqlite3_close(db);
}


/*将数据保存到文件中*/
void writeData()
{
	sqlite3* db = open_database();
	sqlite3_stmt* statement = NULL;
	const char* insert_sql =
		"INSERT INTO accounts (acc_card, password, username, id_card, money, status) "
		"VALUES (?, ?, ?, ?, ?, ?);";
	char* error_message = NULL;

	if (db == NULL)
	{
		return;
	}

	if (!init_schema(db))
	{
		sqlite3_close(db);
		return;
	}

	if (sqlite3_exec(db, "BEGIN TRANSACTION;", NULL, NULL, &error_message) != SQLITE_OK)
	{
		printf("事务开始失败: %s\n", error_message);
		sqlite3_free(error_message);
		sqlite3_close(db);
		return;
	}

	if (sqlite3_exec(db, "DELETE FROM accounts;", NULL, NULL, &error_message) != SQLITE_OK)
	{
		printf("清空旧数据失败: %s\n", error_message);
		sqlite3_free(error_message);
		sqlite3_exec(db, "ROLLBACK;", NULL, NULL, NULL);
		sqlite3_close(db);
		return;
	}

	if (sqlite3_prepare_v2(db, insert_sql, -1, &statement, NULL) != SQLITE_OK)
	{
		printf("插入语句准备失败: %s\n", sqlite3_errmsg(db));
		sqlite3_exec(db, "ROLLBACK;", NULL, NULL, NULL);
		sqlite3_close(db);
		return;
	}

	for (int i = 0; i < N; i++)
	{
		sqlite3_bind_int(statement, 1, users[i].acc_card);
		sqlite3_bind_int(statement, 2, users[i].password);
		sqlite3_bind_text(statement, 3, users[i].username, -1, SQLITE_TRANSIENT);
		sqlite3_bind_text(statement, 4, users[i].id_card, -1, SQLITE_TRANSIENT);
		sqlite3_bind_double(statement, 5, users[i].money);
		sqlite3_bind_int(statement, 6, users[i].status);

		if (sqlite3_step(statement) != SQLITE_DONE)
		{
			printf("写入数据失败: %s\n", sqlite3_errmsg(db));
			sqlite3_finalize(statement);
			sqlite3_exec(db, "ROLLBACK;", NULL, NULL, NULL);
			sqlite3_close(db);
			return;
		}

		sqlite3_reset(statement);
		sqlite3_clear_bindings(statement);
	}

	sqlite3_finalize(statement);

	if (sqlite3_exec(db, "COMMIT;", NULL, NULL, &error_message) != SQLITE_OK)
	{
		printf("提交事务失败: %s\n", error_message);
		sqlite3_free(error_message);
		sqlite3_exec(db, "ROLLBACK;", NULL, NULL, NULL);
	}

	sqlite3_close(db);
}