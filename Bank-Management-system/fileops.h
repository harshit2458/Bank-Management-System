#ifndef FILEOPS_H
#define FILEOPS_H

#include "account.h"

void saveAccount(struct Account acc);

int loadAccount(struct Account *acc, int accNo);

void saveTransaction(int accNo, char type[], double amount);

void showTransaction(int accNo);

#endif