#pragma once
#ifndef BANK_H
#define BANK_H

#include "config.h"

enum AccountStatus {
    ACTIVE = 1,
    RESTRICTED = 2,
    CLOSED = 3
};

struct Client {
    int id;
    char name[NAME_LEN];
    char address[ADDR_LEN];
    int age;
    char national_id[NID_LEN + 1];
    double balance;
    int status;
    char password[PASS_LEN];
};

void init_bank(void);
int check_admin(const char* user, const char* pass);
int find_client_by_id(int id);
int check_client_login(int id, const char* pass);

int create_client_account(const char* name, const char* addr, int age,
    const char* nid, double balance, int* out_id, char* out_pass);

int make_transaction(int from_idx, int to_id, double amount);
int change_account_status(int idx, int new_status);
int get_cash(int idx, double amount);
int deposit_money(int idx, double amount);
int change_client_password(int idx, const char* old_pass, const char* new_pass);

void print_client_info(int idx);
const char* status_text(int status);

#endif
