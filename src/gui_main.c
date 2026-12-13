#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#ifdef _WIN32
#include <SDL.h>
#else
#include <SDL2/SDL.h>
#endif

#include <glad/gl.h>

#define NK_INCLUDE_FIXED_TYPES
#define NK_INCLUDE_STANDARD_IO
#define NK_INCLUDE_STANDARD_VARARGS
#define NK_INCLUDE_DEFAULT_ALLOCATOR
#define NK_INCLUDE_VERTEX_BUFFER_OUTPUT
#define NK_INCLUDE_FONT_BAKING
#define NK_INCLUDE_DEFAULT_FONT
#define NK_IMPLEMENTATION
#include "nuklear.h"

#define NK_SDL_GL3_IMPLEMENTATION
#include "nuklear_sdl_gl3.h"

#include "DataProcess.h"
#include "struct_user.h"

su users[upNum];
int N = 0;
int n = -1;
int target_id = 0;

typedef enum AppPage {
    PAGE_MAIN = 0,
    PAGE_USER = 1,
    PAGE_ADMIN = 2,
    PAGE_CREATE = 3
} AppPage;

typedef struct AppState {
    AppPage page;
    char message[256];

    int current_user_index;
    int user_login_fail_count;
    int user_security_fail_count;
    char user_login_account[32];
    char user_login_password[32];
    char user_amount[32];
    char user_target_account[32];
    char user_security_password[32];
    char user_new_password1[32];
    char user_new_password2[32];

    int admin_logged_in;
    char admin_account[32];
    char admin_password[32];
    char admin_query_account[32];
    char admin_freeze_account[32];
    char admin_change_account[32];
    char admin_new_password[32];
    char admin_new_id[32];

    char create_username[16];
    char create_password1[32];
    char create_password2[32];
    char create_id_card[16];
    char create_money[32];
} AppState;

static int file_exists(const char* path)
{
    FILE* fp = fopen(path, "rb");
    if (fp == NULL)
    {
        return 0;
    }
    fclose(fp);
    return 1;
}

static const char* pick_cjk_font_path(void)
{
    static const char* candidates[] = {
#ifdef BANKSYSTEM_SOURCE_DIR
    BANKSYSTEM_SOURCE_DIR "/third_party/fonts/NotoSansSC-Regular.ttf",
    BANKSYSTEM_SOURCE_DIR "/third_party/fonts/SourceHanSansSC-Regular.otf",
#endif
    "third_party/fonts/NotoSansSC-Regular.ttf",
    "third_party/fonts/SourceHanSansSC-Regular.otf",
        "/usr/share/fonts/opentype/noto/NotoSansCJK-Regular.ttc",
        "/usr/share/fonts/opentype/noto/NotoSansCJKSC-Regular.otf",
        "/usr/share/fonts/truetype/wqy/wqy-zenhei.ttc",
        "/usr/share/fonts/truetype/wqy/wqy-microhei.ttc",
        "C:/Windows/Fonts/msyh.ttc",
        "C:/Windows/Fonts/simhei.ttf",
        NULL
    };

    int i;
    for (i = 0; candidates[i] != NULL; i++)
    {
        if (file_exists(candidates[i]))
        {
            return candidates[i];
        }
    }
    return NULL;
}

static int find_user_index(int account)
{
    int i;
    for (i = 0; i < N; i++)
    {
        if (users[i].acc_card == account)
        {
            return i;
        }
    }
    return -1;
}

static int to_int_checked(const char* s, int* out)
{
    char* end = NULL;
    long value = strtol(s, &end, 10);
    if (s == end || *end != '\0')
    {
        return 0;
    }
    *out = (int)value;
    return 1;
}

static int to_double_checked(const char* s, double* out)
{
    char* end = NULL;
    double value = strtod(s, &end);
    if (s == end || *end != '\0')
    {
        return 0;
    }
    *out = value;
    return 1;
}

static int is_valid_account_format(int account)
{
    return account >= 100000000 && account <= 999999999;
}

static int persist_and_refresh(char* message, size_t message_size)
{
    writeData();
    readData();
    snprintf(message, message_size, "操作成功，数据已保存。当前账户数: %d", N);
    return 1;
}

static int generate_unique_account(void)
{
    int candidate;
    do {
        candidate = (rand() % 100000000) + 899999999;
    } while (find_user_index(candidate) >= 0);
    return candidate;
}

static void clear_user_session(AppState* state)
{
    state->current_user_index = -1;
    state->user_security_fail_count = 0;
    state->user_login_fail_count = 0;
    state->user_security_password[0] = '\0';
    state->user_new_password1[0] = '\0';
    state->user_new_password2[0] = '\0';
}

static void render_main_page(struct nk_context* nk_ctx, AppState* state)
{
    nk_layout_row_dynamic(nk_ctx, 32, 1);
    nk_label(nk_ctx, "主页面", NK_TEXT_LEFT);
    nk_layout_row_dynamic(nk_ctx, 40, 3);
    if (nk_button_label(nk_ctx, "用户页面"))
    {
        state->page = PAGE_USER;
    }
    if (nk_button_label(nk_ctx, "管理员页面"))
    {
        state->page = PAGE_ADMIN;
    }
    if (nk_button_label(nk_ctx, "开户页面"))
    {
        state->page = PAGE_CREATE;
    }
}

static void render_user_page(struct nk_context* nk_ctx, AppState* state)
{
    nk_layout_row_dynamic(nk_ctx, 32, 2);
    nk_label(nk_ctx, "用户页面", NK_TEXT_LEFT);
    if (nk_button_label(nk_ctx, "返回主页面"))
    {
        state->page = PAGE_MAIN;
    }

    nk_layout_row_dynamic(nk_ctx, 28, 1);
    nk_label(nk_ctx, "用户登录", NK_TEXT_LEFT);
    nk_layout_row_dynamic(nk_ctx, 30, 2);
    nk_edit_string_zero_terminated(nk_ctx, NK_EDIT_FIELD, state->user_login_account, sizeof(state->user_login_account), nk_filter_decimal);
    nk_edit_string_zero_terminated(nk_ctx, NK_EDIT_FIELD, state->user_login_password, sizeof(state->user_login_password), nk_filter_decimal);
    nk_layout_row_dynamic(nk_ctx, 30, 3);
    if (nk_button_label(nk_ctx, "登录"))
    {
        int account = 0;
        int password = 0;
        int idx;
        if (!to_int_checked(state->user_login_account, &account) || !to_int_checked(state->user_login_password, &password))
        {
            snprintf(state->message, sizeof(state->message), "请输入有效账号和密码");
        }
        else {
            idx = find_user_index(account);
            if (idx < 0)
            {
                snprintf(state->message, sizeof(state->message), "账号不存在");
            }
            else if (users[idx].status == 0)
            {
                snprintf(state->message, sizeof(state->message), "账号冻结中，请联系管理员");
            }
            else if (users[idx].password != password)
            {
                state->user_login_fail_count += 1;
                if (state->user_login_fail_count >= 4)
                {
                    users[idx].status = 0;
                    persist_and_refresh(state->message, sizeof(state->message));
                    snprintf(state->message, sizeof(state->message), "密码连续错误，账号已冻结");
                    clear_user_session(state);
                }
                else
                {
                    snprintf(state->message, sizeof(state->message), "密码错误，剩余尝试: %d", 4 - state->user_login_fail_count);
                }
            }
            else
            {
                state->current_user_index = idx;
                state->user_login_fail_count = 0;
                state->user_security_fail_count = 0;
                snprintf(state->message, sizeof(state->message), "登录成功，欢迎 %s", users[idx].username);
            }
        }
    }

    if (nk_button_label(nk_ctx, "登出"))
    {
        clear_user_session(state);
        snprintf(state->message, sizeof(state->message), "已登出用户");
    }

    if (nk_button_label(nk_ctx, "刷新数据"))
    {
        readData();
        snprintf(state->message, sizeof(state->message), "数据已刷新");
    }

    if (state->current_user_index < 0)
    {
        return;
    }

    {
        su* cur = &users[state->current_user_index];
        char info[256];
        snprintf(info, sizeof(info), "当前用户: 账号:%d 姓名:%s 余额:%.2f 状态:%s",
            cur->acc_card, cur->username, cur->money, cur->status == 1 ? "正常" : "冻结");
        nk_layout_row_dynamic(nk_ctx, 28, 1);
        nk_label(nk_ctx, info, NK_TEXT_LEFT);

        nk_layout_row_dynamic(nk_ctx, 28, 1);
        nk_label(nk_ctx, "交易金额（用于存款/取款/转账） + 目标账号（仅转账） + 交易密码", NK_TEXT_LEFT);
        nk_layout_row_dynamic(nk_ctx, 30, 3);
        nk_edit_string_zero_terminated(nk_ctx, NK_EDIT_FIELD, state->user_amount, sizeof(state->user_amount), nk_filter_float);
        nk_edit_string_zero_terminated(nk_ctx, NK_EDIT_FIELD, state->user_target_account, sizeof(state->user_target_account), nk_filter_decimal);
        nk_edit_string_zero_terminated(nk_ctx, NK_EDIT_FIELD, state->user_security_password, sizeof(state->user_security_password), nk_filter_decimal);

        nk_layout_row_dynamic(nk_ctx, 34, 3);
        if (nk_button_label(nk_ctx, "查询账户信息"))
        {
            snprintf(state->message, sizeof(state->message), "查询成功: 账号:%d 姓名:%s 身份证:%s 余额:%.2f 状态:%s",
                cur->acc_card, cur->username, cur->id_card, cur->money, cur->status == 1 ? "正常" : "冻结");
        }

        if (nk_button_label(nk_ctx, "存款"))
        {
            double amount = 0.0;
            if (!to_double_checked(state->user_amount, &amount) || amount <= 0.0)
            {
                snprintf(state->message, sizeof(state->message), "存款金额无效");
            }
            else
            {
                cur->money += amount;
                persist_and_refresh(state->message, sizeof(state->message));
                snprintf(state->message, sizeof(state->message), "存款成功，当前余额: %.2f", users[state->current_user_index].money);
            }
        }

        if (nk_button_label(nk_ctx, "取款"))
        {
            double amount = 0.0;
            int security_pass = 0;
            if (!to_double_checked(state->user_amount, &amount) || amount <= 0.0)
            {
                snprintf(state->message, sizeof(state->message), "取款金额无效");
            }
            else if (!to_int_checked(state->user_security_password, &security_pass))
            {
                snprintf(state->message, sizeof(state->message), "请输入交易密码");
            }
            else if (security_pass != cur->password)
            {
                state->user_security_fail_count += 1;
                if (state->user_security_fail_count >= 3)
                {
                    cur->status = 0;
                    persist_and_refresh(state->message, sizeof(state->message));
                    snprintf(state->message, sizeof(state->message), "密码连续错误，账号已冻结");
                    clear_user_session(state);
                }
                else
                {
                    snprintf(state->message, sizeof(state->message), "交易密码错误，剩余尝试: %d", 3 - state->user_security_fail_count);
                }
            }
            else if (amount > cur->money)
            {
                snprintf(state->message, sizeof(state->message), "余额不足");
            }
            else
            {
                state->user_security_fail_count = 0;
                cur->money -= amount;
                persist_and_refresh(state->message, sizeof(state->message));
                snprintf(state->message, sizeof(state->message), "取款成功，当前余额: %.2f", users[state->current_user_index].money);
            }
        }

        nk_layout_row_dynamic(nk_ctx, 34, 1);
        if (nk_button_label(nk_ctx, "转账（行内）"))
        {
            int target_account = 0;
            int security_pass = 0;
            int target_index = -1;
            double amount = 0.0;
            if (!to_int_checked(state->user_target_account, &target_account) || !is_valid_account_format(target_account))
            {
                snprintf(state->message, sizeof(state->message), "目标账号无效");
            }
            else if (!to_double_checked(state->user_amount, &amount) || amount <= 0.0)
            {
                snprintf(state->message, sizeof(state->message), "转账金额无效");
            }
            else if (!to_int_checked(state->user_security_password, &security_pass))
            {
                snprintf(state->message, sizeof(state->message), "请输入交易密码");
            }
            else if (security_pass != cur->password)
            {
                state->user_security_fail_count += 1;
                if (state->user_security_fail_count >= 3)
                {
                    cur->status = 0;
                    persist_and_refresh(state->message, sizeof(state->message));
                    snprintf(state->message, sizeof(state->message), "密码连续错误，账号已冻结");
                    clear_user_session(state);
                }
                else
                {
                    snprintf(state->message, sizeof(state->message), "交易密码错误，剩余尝试: %d", 3 - state->user_security_fail_count);
                }
            }
            else {
                target_index = find_user_index(target_account);
                if (target_index < 0)
                {
                    snprintf(state->message, sizeof(state->message), "目标账号不存在");
                }
                else if (target_index == state->current_user_index)
                {
                    snprintf(state->message, sizeof(state->message), "不能给自己转账");
                }
                else if (amount > cur->money)
                {
                    snprintf(state->message, sizeof(state->message), "余额不足");
                }
                else {
                    state->user_security_fail_count = 0;
                    cur->money -= amount;
                    users[target_index].money += amount;
                    persist_and_refresh(state->message, sizeof(state->message));
                    snprintf(state->message, sizeof(state->message), "转账成功，当前余额: %.2f", users[state->current_user_index].money);
                }
            }
        }

        nk_layout_row_dynamic(nk_ctx, 28, 1);
        nk_label(nk_ctx, "修改密码：旧密码在“交易密码”栏，新密码输入两次", NK_TEXT_LEFT);
        nk_layout_row_dynamic(nk_ctx, 30, 2);
        nk_edit_string_zero_terminated(nk_ctx, NK_EDIT_FIELD, state->user_new_password1, sizeof(state->user_new_password1), nk_filter_decimal);
        nk_edit_string_zero_terminated(nk_ctx, NK_EDIT_FIELD, state->user_new_password2, sizeof(state->user_new_password2), nk_filter_decimal);

        nk_layout_row_dynamic(nk_ctx, 34, 1);
        if (nk_button_label(nk_ctx, "确认修改用户密码"))
        {
            int old_pass = 0;
            int new_pass_1 = 0;
            int new_pass_2 = 0;
            if (!to_int_checked(state->user_security_password, &old_pass))
            {
                snprintf(state->message, sizeof(state->message), "请输入原密码（交易密码栏）");
            }
            else if (old_pass != cur->password)
            {
                state->user_security_fail_count += 1;
                if (state->user_security_fail_count >= 3)
                {
                    cur->status = 0;
                    persist_and_refresh(state->message, sizeof(state->message));
                    snprintf(state->message, sizeof(state->message), "密码连续错误，账号已冻结");
                    clear_user_session(state);
                }
                else
                {
                    snprintf(state->message, sizeof(state->message), "原密码错误，剩余尝试: %d", 3 - state->user_security_fail_count);
                }
            }
            else if (!to_int_checked(state->user_new_password1, &new_pass_1) || !to_int_checked(state->user_new_password2, &new_pass_2))
            {
                snprintf(state->message, sizeof(state->message), "新密码输入无效");
            }
            else if (new_pass_1 != new_pass_2)
            {
                snprintf(state->message, sizeof(state->message), "两次新密码不一致");
            }
            else {
                state->user_security_fail_count = 0;
                cur->password = new_pass_1;
                persist_and_refresh(state->message, sizeof(state->message));
                snprintf(state->message, sizeof(state->message), "密码修改成功");
            }
        }
    }
}

static void render_admin_page(struct nk_context* nk_ctx, AppState* state)
{
    nk_layout_row_dynamic(nk_ctx, 32, 2);
    nk_label(nk_ctx, "管理员页面", NK_TEXT_LEFT);
    if (nk_button_label(nk_ctx, "返回主页面"))
    {
        state->page = PAGE_MAIN;
    }

    nk_layout_row_dynamic(nk_ctx, 28, 1);
    nk_label(nk_ctx, "管理员登录", NK_TEXT_LEFT);
    nk_layout_row_dynamic(nk_ctx, 30, 2);
    nk_edit_string_zero_terminated(nk_ctx, NK_EDIT_FIELD, state->admin_account, sizeof(state->admin_account), nk_filter_decimal);
    nk_edit_string_zero_terminated(nk_ctx, NK_EDIT_FIELD, state->admin_password, sizeof(state->admin_password), nk_filter_decimal);

    nk_layout_row_dynamic(nk_ctx, 30, 2);
    if (nk_button_label(nk_ctx, "登录管理员"))
    {
        int admin_id = 0;
        int admin_pass = 0;
        if (!to_int_checked(state->admin_account, &admin_id) || !to_int_checked(state->admin_password, &admin_pass))
        {
            snprintf(state->message, sizeof(state->message), "请输入有效管理员账号和密码");
        }
        else if (admin_id == 54615431 && admin_pass == 124568)
        {
            state->admin_logged_in = 1;
            snprintf(state->message, sizeof(state->message), "管理员登录成功");
        }
        else
        {
            state->admin_logged_in = 0;
            snprintf(state->message, sizeof(state->message), "管理员账号或密码错误");
        }
    }
    if (nk_button_label(nk_ctx, "登出管理员"))
    {
        state->admin_logged_in = 0;
        snprintf(state->message, sizeof(state->message), "已登出管理员");
    }

    if (!state->admin_logged_in)
    {
        return;
    }

    nk_layout_row_dynamic(nk_ctx, 28, 1);
    nk_label(nk_ctx, "信息查询（输入账号）", NK_TEXT_LEFT);
    nk_layout_row_dynamic(nk_ctx, 30, 2);
    nk_edit_string_zero_terminated(nk_ctx, NK_EDIT_FIELD, state->admin_query_account, sizeof(state->admin_query_account), nk_filter_decimal);
    if (nk_button_label(nk_ctx, "查询"))
    {
        int account = 0;
        int idx;
        if (!to_int_checked(state->admin_query_account, &account))
        {
            snprintf(state->message, sizeof(state->message), "账号输入无效");
        }
        else {
            idx = find_user_index(account);
            if (idx < 0)
            {
                snprintf(state->message, sizeof(state->message), "未找到该账户");
            }
            else
            {
                snprintf(state->message, sizeof(state->message),
                    "查询结果: 账号:%d 姓名:%s 身份证:%s 密码:%d 余额:%.2f 状态:%s",
                    users[idx].acc_card,
                    users[idx].username,
                    users[idx].id_card,
                    users[idx].password,
                    users[idx].money,
                    users[idx].status == 1 ? "正常" : "冻结");
            }
        }
    }

    nk_layout_row_dynamic(nk_ctx, 28, 1);
    nk_label(nk_ctx, "冻结/解冻（输入账号后点击切换）", NK_TEXT_LEFT);
    nk_layout_row_dynamic(nk_ctx, 30, 2);
    nk_edit_string_zero_terminated(nk_ctx, NK_EDIT_FIELD, state->admin_freeze_account, sizeof(state->admin_freeze_account), nk_filter_decimal);
    if (nk_button_label(nk_ctx, "切换冻结状态"))
    {
        int account = 0;
        int idx;
        if (!to_int_checked(state->admin_freeze_account, &account))
        {
            snprintf(state->message, sizeof(state->message), "账号输入无效");
        }
        else {
            idx = find_user_index(account);
            if (idx < 0)
            {
                snprintf(state->message, sizeof(state->message), "未找到该账户");
            }
            else {
                users[idx].status = users[idx].status == 1 ? 0 : 1;
                persist_and_refresh(state->message, sizeof(state->message));
                snprintf(state->message, sizeof(state->message), "状态更新成功: 账号%d 当前%s", account, users[idx].status == 1 ? "正常" : "冻结");
            }
        }
    }

    nk_layout_row_dynamic(nk_ctx, 28, 1);
    nk_label(nk_ctx, "修改用户信息（输入目标账号、新密码、新身份证）", NK_TEXT_LEFT);
    nk_layout_row_dynamic(nk_ctx, 30, 3);
    nk_edit_string_zero_terminated(nk_ctx, NK_EDIT_FIELD, state->admin_change_account, sizeof(state->admin_change_account), nk_filter_decimal);
    nk_edit_string_zero_terminated(nk_ctx, NK_EDIT_FIELD, state->admin_new_password, sizeof(state->admin_new_password), nk_filter_decimal);
    nk_edit_string_zero_terminated(nk_ctx, NK_EDIT_FIELD, state->admin_new_id, sizeof(state->admin_new_id), nk_filter_default);
    nk_layout_row_dynamic(nk_ctx, 32, 2);
    if (nk_button_label(nk_ctx, "仅改密码"))
    {
        int account = 0;
        int idx;
        int new_pass = 0;
        if (!to_int_checked(state->admin_change_account, &account) || !to_int_checked(state->admin_new_password, &new_pass))
        {
            snprintf(state->message, sizeof(state->message), "账号或新密码输入无效");
        }
        else {
            idx = find_user_index(account);
            if (idx < 0)
            {
                snprintf(state->message, sizeof(state->message), "未找到该账户");
            }
            else {
                users[idx].password = new_pass;
                persist_and_refresh(state->message, sizeof(state->message));
                snprintf(state->message, sizeof(state->message), "密码修改成功");
            }
        }
    }

    if (nk_button_label(nk_ctx, "仅改身份证号"))
    {
        int account = 0;
        int idx;
        if (!to_int_checked(state->admin_change_account, &account) || state->admin_new_id[0] == '\0')
        {
            snprintf(state->message, sizeof(state->message), "账号或身份证号输入无效");
        }
        else {
            idx = find_user_index(account);
            if (idx < 0)
            {
                snprintf(state->message, sizeof(state->message), "未找到该账户");
            }
            else {
                snprintf(users[idx].id_card, sizeof(users[idx].id_card), "%s", state->admin_new_id);
                persist_and_refresh(state->message, sizeof(state->message));
                snprintf(state->message, sizeof(state->message), "身份证号修改成功");
            }
        }
    }
}

static void render_create_page(struct nk_context* nk_ctx, AppState* state)
{
    nk_layout_row_dynamic(nk_ctx, 32, 2);
    nk_label(nk_ctx, "开户页面", NK_TEXT_LEFT);
    if (nk_button_label(nk_ctx, "返回主页面"))
    {
        state->page = PAGE_MAIN;
    }

    nk_layout_row_dynamic(nk_ctx, 28, 1);
    nk_label(nk_ctx, "输入：用户名、新密码、确认密码、身份证号、初始存款", NK_TEXT_LEFT);
    nk_layout_row_dynamic(nk_ctx, 30, 2);
    nk_edit_string_zero_terminated(nk_ctx, NK_EDIT_FIELD, state->create_username, sizeof(state->create_username), nk_filter_default);
    nk_edit_string_zero_terminated(nk_ctx, NK_EDIT_FIELD, state->create_id_card, sizeof(state->create_id_card), nk_filter_default);

    nk_layout_row_dynamic(nk_ctx, 30, 3);
    nk_edit_string_zero_terminated(nk_ctx, NK_EDIT_FIELD, state->create_password1, sizeof(state->create_password1), nk_filter_decimal);
    nk_edit_string_zero_terminated(nk_ctx, NK_EDIT_FIELD, state->create_password2, sizeof(state->create_password2), nk_filter_decimal);
    nk_edit_string_zero_terminated(nk_ctx, NK_EDIT_FIELD, state->create_money, sizeof(state->create_money), nk_filter_float);

    nk_layout_row_dynamic(nk_ctx, 34, 1);
    if (nk_button_label(nk_ctx, "确认开户"))
    {
        int pass1 = 0;
        int pass2 = 0;
        double initial_money = 0.0;
        int new_account;

        if (N >= upNum)
        {
            snprintf(state->message, sizeof(state->message), "用户已达上限，无法开户");
        }
        else if (state->create_username[0] == '\0' || state->create_id_card[0] == '\0')
        {
            snprintf(state->message, sizeof(state->message), "用户名和身份证号不能为空");
        }
        else if (!to_int_checked(state->create_password1, &pass1) || !to_int_checked(state->create_password2, &pass2))
        {
            snprintf(state->message, sizeof(state->message), "密码输入无效");
        }
        else if (pass1 != pass2)
        {
            snprintf(state->message, sizeof(state->message), "两次密码不一致");
        }
        else if (!to_double_checked(state->create_money, &initial_money) || initial_money < 0.0)
        {
            snprintf(state->message, sizeof(state->message), "初始存款无效");
        }
        else {
            new_account = generate_unique_account();
            users[N].acc_card = new_account;
            users[N].password = pass1;
            snprintf(users[N].username, sizeof(users[N].username), "%s", state->create_username);
            snprintf(users[N].id_card, sizeof(users[N].id_card), "%s", state->create_id_card);
            users[N].money = initial_money;
            users[N].status = 1;
            N += 1;
            persist_and_refresh(state->message, sizeof(state->message));
            snprintf(state->message, sizeof(state->message), "开户成功，新账号: %d", new_account);

            state->create_username[0] = '\0';
            state->create_password1[0] = '\0';
            state->create_password2[0] = '\0';
            state->create_id_card[0] = '\0';
            state->create_money[0] = '\0';
        }
    }
}

static int to_int_or_default(const char* s, int default_value)
{
    char* end = NULL;
    long value = strtol(s, &end, 10);
    if (s == end || *end != '\0')
    {
        return default_value;
    }
    return (int)value;
}

static int init_sdl_gl(SDL_Window** out_window, SDL_GLContext* out_context)
{
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_TIMER) != 0)
    {
        fprintf(stderr, "SDL_Init failed: %s\n", SDL_GetError());
        return 0;
    }

    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
    SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);

    SDL_Window* window = SDL_CreateWindow(
        "BankSystem GUI",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        1280,
        720,
        SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE
    );

    if (window == NULL)
    {
        fprintf(stderr, "SDL_CreateWindow failed: %s\n", SDL_GetError());
        SDL_Quit();
        return 0;
    }

    SDL_GLContext context = SDL_GL_CreateContext(window);
    if (context == NULL)
    {
        fprintf(stderr, "SDL_GL_CreateContext failed: %s\n", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 0;
    }

    if (!gladLoadGL((GLADloadfunc)SDL_GL_GetProcAddress))
    {
        fprintf(stderr, "gladLoadGL failed.\n");
        SDL_GL_DeleteContext(context);
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 0;
    }

    SDL_GL_SetSwapInterval(1);

    *out_window = window;
    *out_context = context;
    return 1;
}

int main(int argc, char *argv[])
{
    (void)argc;
    (void)argv;
    SDL_Window* window = NULL;
    SDL_GLContext context = NULL;
    struct nk_context* nk_ctx;
    struct nk_font_atlas* atlas;
    struct nk_font* cjk_font = NULL;
    AppState state;

    memset(&state, 0, sizeof(state));
    state.page = PAGE_MAIN;
    state.current_user_index = -1;

    if (!init_sdl_gl(&window, &context))
    {
        return 1;
    }

    nk_ctx = nk_sdl_init(window);
    nk_sdl_font_stash_begin(&atlas);
    {
        const char* font_path = pick_cjk_font_path();
        if (font_path != NULL)
        {
            struct nk_font_config config = nk_font_config(18.0f);
            config.range = nk_font_chinese_glyph_ranges();
            cjk_font = nk_font_atlas_add_from_file(atlas, font_path, 18.0f, &config);
        }
    }
    nk_sdl_font_stash_end();
    if (cjk_font != NULL)
    {
        nk_style_set_font(nk_ctx, &cjk_font->handle);
    }

    readData();
    srand((unsigned int)time(NULL));
    if (cjk_font != NULL)
    {
        snprintf(state.message, sizeof(state.message), "数据已加载，当前账户数: %d", N);
    }
    else
    {
        snprintf(state.message, sizeof(state.message), "未找到可用中文字体，中文可能显示异常。当前账户数: %d", N);
    }

    while (1)
    {
        SDL_Event event;
        nk_input_begin(nk_ctx);
        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_QUIT)
            {
                goto cleanup;
            }
            nk_sdl_handle_event(&event);
        }
        nk_input_end(nk_ctx);

        if (nk_begin(nk_ctx, "BankSystem GUI", nk_rect(20, 20, 1240, 680),
            NK_WINDOW_BORDER | NK_WINDOW_TITLE | NK_WINDOW_MOVABLE | NK_WINDOW_SCALABLE))
        {
            nk_layout_row_dynamic(nk_ctx, 30, 1);
            nk_label(nk_ctx, "SQLite + Nuklear GUI（主页面 + 用户/管理员/开户）", NK_TEXT_LEFT);

            nk_layout_row_dynamic(nk_ctx, 30, 2);
            if (nk_button_label(nk_ctx, "重新加载数据"))
            {
                readData();
                snprintf(state.message, sizeof(state.message), "数据已刷新，当前账户数: %d", N);
            }
            if (nk_button_label(nk_ctx, "退出"))
            {
                goto cleanup;
            }

            nk_layout_row_dynamic(nk_ctx, 25, 1);
            nk_label(nk_ctx, state.message, NK_TEXT_LEFT);

            nk_layout_row_dynamic(nk_ctx, 10, 1);
            nk_spacing(nk_ctx, 1);

            if (state.page == PAGE_MAIN)
            {
                render_main_page(nk_ctx, &state);
            }
            else if (state.page == PAGE_USER)
            {
                render_user_page(nk_ctx, &state);
            }
            else if (state.page == PAGE_ADMIN)
            {
                render_admin_page(nk_ctx, &state);
            }
            else if (state.page == PAGE_CREATE)
            {
                render_create_page(nk_ctx, &state);
            }
        }
        nk_end(nk_ctx);

        glClearColor(0.16f, 0.20f, 0.28f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        nk_sdl_render(NK_ANTI_ALIASING_ON, 512 * 1024, 128 * 1024);
        SDL_GL_SwapWindow(window);
    }

cleanup:
    nk_sdl_shutdown();
    SDL_GL_DeleteContext(context);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
