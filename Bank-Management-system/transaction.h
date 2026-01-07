#ifndef TRANSACTION_H
#define TRANSACTION_H

#include "account.h"

void deposite(struct Account *acc, double amount);
void withdraw(struct Account *acc, double amount);
void cheakBalance(struct Account acc);

#endif