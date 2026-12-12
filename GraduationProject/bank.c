#define _CRT_SECURE_NO_WARNINGS
#include "bank.h"
#include "private.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

static struct Client clients[MAX_CLIENTS];
static int client_count = 0;
static int next_id = START_ACC_ID;

static void generate_password(char* pass, int len)
{
    const char chars[] = "ABCDEFGHJKLMNPQRSTUVWXYZabcdefghijkmnpqrstuvwxyz23456789";
    int total = (int)strlen(chars);
    int i;

    for (i = 0; i < len; i++) {
        pass[i] = chars[rand() % total];
    }
    pass[len] = '\0';
}

static int valid_triple_name(const char* name)
{
    int i = 0;
    int words = 0;
    int inside = 0;

    if (name == NULL) return 0;

    while (name[i] != '\0') {
        if (!isspace((unsigned char)name[i]) && !inside) {
            inside = 1;
            words++;
        }
        else if (isspace((unsigned char)name[i])) {
            inside = 0;
        }
        i++;
    }
    return words >= MIN_NAME_WORDS;
}

static int valid_national_id(const char* nid)
{
    int i;
    if (nid == NULL || (int)strlen(nid) != NID_LEN) {
        return 0;
    }
    for (i = 0; i < NID_LEN; i++) {
        if (!isdigit((unsigned char)nid[i])) {
            return 0;
        }
    }
    return 1;
}

void init_bank(void)
{
    srand((unsigned int)time(NULL));
    client_count = 0;
    next_id = START_ACC_ID;
}

int check_admin(const char* user, const char* pass)
{
    if (strcmp(user, ADMIN_USERNAME) == 0 && strcmp(pass, ADMIN_PASSWORD) == 0) {
        return 1;
    }
    return 0;
}

int find_client_by_id(int id)
{
    int i;
    for (i = 0; i < client_count; i++) {
        if (clients[i].id == id) {
            return i;
        }
    }
    return -1;
}

int check_client_login(int id, const char* pass)
{
    int idx = find_client_by_id(id);
    if (idx == -1) return -1;

    if (strcmp(clients[idx].password, pass) != 0) {
        return -2;
    }

    if (clients[idx].status != ACTIVE) {
        return -3;
    }

    return idx;
}

int create_client_account(const char* name, const char* addr, int age,
    const char* nid, double balance, int* out_id, char* out_pass)
{
    struct Client c;

    if (client_count >= MAX_CLIENTS) {
        printf("Bank database is full.\n");
        return 0;
    }
    if (!valid_triple_name(name)) {
        printf("Please enter at least 3 names.\n");
        return 0;
    }
    if (strlen(addr) == 0) {
        printf("Address cannot be empty.\n");
        return 0;
    }
    if (age < MIN_CLIENT_AGE || age > MAX_CLIENT_AGE) {
        printf("Invalid age.\n");
        return 0;
    }
    if (!valid_national_id(nid)) {
        printf("National ID must be 14 digits.\n");
        return 0;
    }
    if (balance < 0) {
        printf("Balance cannot be negative.\n");
        return 0;
    }

    memset(&c, 0, sizeof(struct Client));
    c.id = next_id++;
    strcpy(c.name, name);
    strcpy(c.address, addr);
    c.age = age;
    strcpy(c.national_id, nid);
    c.balance = balance;
    c.status = ACTIVE;
    generate_password(c.password, GEN_PASS_LEN);

    clients[client_count] = c;
    client_count++;

    *out_id = c.id;
    strcpy(out_pass, c.password);
    return 1;
}

int make_transaction(int from_idx, int to_id, double amount)
{
    int to_idx = find_client_by_id(to_id);

    if (clients[from_idx].status != ACTIVE) {
        printf("Source account is not active.\n");
        return 0;
    }
    if (to_idx == -1) {
        printf("Target account not found.\n");
        return 0;
    }
    if (from_idx == to_idx) {
        printf("Cannot transfer to the same account.\n");
        return 0;
    }
    if (clients[to_idx].status != ACTIVE) {
        printf("Target account is not active.\n");
        return 0;
    }
    if (amount <= 0) {
        printf("Invalid amount.\n");
        return 0;
    }
    if (amount > clients[from_idx].balance) {
        printf("Not enough balance.\n");
        return 0;
    }

    clients[from_idx].balance -= amount;
    clients[to_idx].balance += amount;
    printf("Transaction done successfully.\n");
    return 1;
}

int change_account_status(int idx, int new_status)
{
    if (new_status != ACTIVE && new_status != RESTRICTED && new_status != CLOSED) {
        printf("Invalid status choice.\n");
        return 0;
    }
    clients[idx].status = new_status;
    printf("Status updated to %s.\n", status_text(new_status));
    return 1;
}

int get_cash(int idx, double amount)
{
    if (clients[idx].status != ACTIVE) {
        printf("Account is not active.\n");
        return 0;
    }
    if (amount <= 0) {
        printf("Invalid amount.\n");
        return 0;
    }
    if (amount > clients[idx].balance) {
        printf("Insufficient balance.\n");
        return 0;
    }

    clients[idx].balance -= amount;
    printf("Cash withdrawn. New balance: %.2f\n", clients[idx].balance);
    return 1;
}

int deposit_money(int idx, double amount)
{
    if (clients[idx].status != ACTIVE) {
        printf("Account is not active.\n");
        return 0;
    }
    if (amount <= 0) {
        printf("Invalid amount.\n");
        return 0;
    }

    clients[idx].balance += amount;
    printf("Deposited successfully. New balance: %.2f\n", clients[idx].balance);
    return 1;
}

int change_client_password(int idx, const char* old_pass, const char* new_pass)
{
    if (clients[idx].status != ACTIVE) {
        printf("Account is not active.\n");
        return 0;
    }
    if (strcmp(clients[idx].password, old_pass) != 0) {
        printf("Wrong old password.\n");
        return 0;
    }
    if (strlen(new_pass) == 0 || (int)strlen(new_pass) >= PASS_LEN) {
        printf("Invalid new password length.\n");
        return 0;
    }

    strcpy(clients[idx].password, new_pass);
    printf("Password changed successfully.\n");
    return 1;
}

const char* status_text(int status)
{
    if (status == ACTIVE) return "Active";
    if (status == RESTRICTED) return "Restricted";
    if (status == CLOSED) return "Closed";
    return "Unknown";
}

void print_client_info(int idx)
{
    printf("\n--- Account Details ---\n");
    printf("ID          : %d\n", clients[idx].id);
    printf("Name        : %s\n", clients[idx].name);
    printf("Address     : %s\n", clients[idx].address);
    printf("Age         : %d\n", clients[idx].age);
    printf("National ID : %s\n", clients[idx].national_id);
    printf("Status      : %s\n", status_text(clients[idx].status));
    printf("Balance     : %.2f\n", clients[idx].balance);
    printf("-----------------------\n");
}