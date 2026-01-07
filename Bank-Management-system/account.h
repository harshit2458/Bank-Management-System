#ifndef ACCOUNT_H
#define ACCOUNT_H

struct Account {
    int accNo ;
    char name[50];
    double balance;
    char phone[15];
};
void createAccount(struct Account *acc);
void displayAcoount(struct Account acc);
#endif  