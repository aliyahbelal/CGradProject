#define _CRT_SECURE_NO_WARNINGS
#include "bank.h"
#include <stdio.h>
#include <string.h>

#define ROLE_ADMIN         1
#define ROLE_CLIENT        2

#define ADMIN_CREATE       1
#define ADMIN_OPEN         2
#define ADMIN_EXIT         3

#define MENU_TRANSACTION   1
#define MENU_STATUS        2
#define MENU_WITHDRAW      3
#define MENU_DEPOSIT       4
#define MENU_RETURN        5

#define CLIENT_PASS_MENU   2
#define CLIENT_CASH_MENU   3
#define CLIENT_DEP_MENU    4
#define CLIENT_RET_MENU    5

#define LINE_BUF           128

static void flush_line(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

static void read_text(char* buf, int size)
{
    if (fgets(buf, size, stdin) != NULL) {
        size_t len = strlen(buf);
        if (len > 0 && buf[len - 1] != '\n') {
            flush_line();
        }
        buf[strcspn(buf, "\r\n")] = '\0';
    }
}

static int read_int(const char* prompt, int* out_val)
{
    char line[LINE_BUF];
    printf("%s", prompt);
    read_text(line, LINE_BUF);
    return sscanf(line, "%d", out_val) == 1;
}

static int read_double(const char* prompt, double* out_val)
{
    char line[LINE_BUF];
    printf("%s", prompt);
    read_text(line, LINE_BUF);
    return sscanf(line, "%lf", out_val) == 1;
}

static void open_account_menu(int idx)
{
    int ch = 0;

    while (ch != MENU_RETURN) {
        print_client_info(idx);
        printf("1. Make Transaction\n");
        printf("2. Change Account Status\n");
        printf("3. Get Cash\n");
        printf("4. Deposit in Account\n");
        printf("5. Return to Main Menu\n");

        if (!read_int("Enter choice: ", &ch)) {
            printf("Invalid choice.\n");
            ch = 0;
            continue;
        }

        if (ch == MENU_TRANSACTION) {
            int to_id;
            double amount;
            if (!read_int("Target Account ID: ", &to_id) ||
                !read_double("Amount: ", &amount)) {
                printf("Invalid input.\n");
                continue;
            }
            make_transaction(idx, to_id, amount);
        }
        else if (ch == MENU_STATUS) {
            int st;
            printf("1- Active\n2- Restricted\n3- Closed\n");
            if (!read_int("Choose status: ", &st)) {
                printf("Invalid status choice.\n");
                continue;
            }
            change_account_status(idx, st);
        }
        else if (ch == MENU_WITHDRAW) {
            double amount;
            if (!read_double("Cash amount: ", &amount)) {
                printf("Invalid amount.\n");
                continue;
            }
            get_cash(idx, amount);
        }
        else if (ch == MENU_DEPOSIT) {
            double amount;
            if (!read_double("Deposit amount: ", &amount)) {
                printf("Invalid amount.\n");
                continue;
            }
            deposit_money(idx, amount);
        }
        else if (ch != MENU_RETURN) {
            printf("Invalid choice.\n");
        }
    }
}

static void admin_section(int* exit_flag)
{
    char user[LINE_BUF];
    char pass[LINE_BUF];
    int choice = 0;

    printf("Admin Username: ");
    read_text(user, LINE_BUF);
    printf("Admin Password: ");
    read_text(pass, LINE_BUF);

    if (!check_admin(user, pass)) {
        printf("Wrong username or password.\n");
        return;
    }

    while (choice != ADMIN_EXIT) {
        printf("\n=== Admin Window ===\n");
        printf("1. Create New Account\n");
        printf("2. Open Existing Account\n");
        printf("3. Exit System\n");

        if (!read_int("Enter choice: ", &choice)) {
            printf("Invalid choice.\n");
            choice = 0;
            continue;
        }

        if (choice == ADMIN_CREATE) {
            char name[NAME_LEN];
            char addr[ADDR_LEN];
            char nid[LINE_BUF];
            char gen_pass[PASS_LEN];
            int age = 0;
            int new_id = 0;
            double bal = 0.0;

            printf("Full Name (3 names at least): ");
            read_text(name, NAME_LEN);
            printf("Address: ");
            read_text(addr, ADDR_LEN);

            if (!read_int("Age: ", &age)) {
                printf("Invalid age.\n");
                continue;
            }

            printf("National ID (14 digits): ");
            read_text(nid, LINE_BUF);

            if (!read_double("Initial Balance: ", &bal)) {
                printf("Invalid balance.\n");
                continue;
            }

            if (create_client_account(name, addr, age, nid, bal, &new_id, gen_pass)) {
                printf("Account created!\n");
                printf("Account ID : %d\n", new_id);
                printf("Password   : %s\n", gen_pass);
                printf("Status     : Active\n");
            }
        }
        else if (choice == ADMIN_OPEN) {
            int acc_id, idx;
            if (!read_int("Enter Account ID: ", &acc_id)) {
                printf("Invalid Account ID.\n");
                continue;
            }

            idx = find_client_by_id(acc_id);
            if (idx == -1) {
                printf("Account not found.\n");
            }
            else {
                open_account_menu(idx);
                break;
            }
        }
        else if (choice == ADMIN_EXIT) {
            *exit_flag = 1;
        }
        else {
            printf("Invalid choice.\n");
        }
    }
}
//client section

static void client_section(void)
{
    int acc_id, idx;
    char pass[PASS_LEN];
    int ch = 0;

    if (!read_int("Account ID: ", &acc_id)) {
        printf("Invalid Account ID.\n");
        return;
    }

    printf("Password: ");
    read_text(pass, PASS_LEN);

    idx = check_client_login(acc_id, pass);
    if (idx == -1) {
        printf("Account not found.\n");
        return;
    }
    if (idx == -2) {
        printf("Incorrect password.\n");
        return;
    }
    if (idx == -3) {
        printf("Account is Restricted or Closed. Cannot perform actions.\n");
        return;
    }

    while (ch != CLIENT_RET_MENU) {
        print_client_info(idx);
        printf("\n=== Client Window ===\n");
        printf("1. Make Transaction\n");
        printf("2. Change Account Password\n");
        printf("3. Get Cash\n");
        printf("4. Deposit in Account\n");
        printf("5. Return to Main Menu\n");

        if (!read_int("Enter choice: ", &ch)) {
            printf("Invalid choice.\n");
            ch = 0;
            continue;
        }

        if (ch == MENU_TRANSACTION) {
            int to_id;
            double amount;
            if (!read_int("Target Account ID: ", &to_id) ||
                !read_double("Amount: ", &amount)) {
                printf("Invalid input.\n");
                continue;
            }
            make_transaction(idx, to_id, amount);
        }
        else if (ch == CLIENT_PASS_MENU) {
            char old_p[PASS_LEN], new_p[PASS_LEN];
            printf("Old Password: ");
            read_text(old_p, PASS_LEN);
            printf("New Password: ");
            read_text(new_p, PASS_LEN);
            change_client_password(idx, old_p, new_p);
        }
        else if (ch == CLIENT_CASH_MENU) {
            double amount;
            if (!read_double("Cash amount: ", &amount)) {
                printf("Invalid amount.\n");
                continue;
            }
            get_cash(idx, amount);
        }
        else if (ch == CLIENT_DEP_MENU) {
            double amount;
            if (!read_double("Deposit amount: ", &amount)) {
                printf("Invalid amount.\n");
                continue;
            }
            deposit_money(idx, amount);
        }
        else if (ch != CLIENT_RET_MENU) {
            printf("Invalid choice.\n");
        }
    }
}

int main(void)
{
    int role = 0;
    int exit_system = 0;

    init_bank();

    while (!exit_system) {
        printf("\n=== Bank System ===\n");
        printf("1. Admin\n");
        printf("2. Client / User\n");

        if (!read_int("Choose role: ", &role)) {
            printf("Invalid selection.\n");
            continue;
        }

        if (role == ROLE_ADMIN) {
            admin_section(&exit_system);
        }
        else if (role == ROLE_CLIENT) {
            client_section();
        }
        else {
            printf("Invalid selection.\n");
        }
    }

    printf("Exiting system. Bye!\n");
    return 0;
}
