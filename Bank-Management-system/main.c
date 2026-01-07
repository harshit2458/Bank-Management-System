#include <stdio.h>
#include <string.h>
#include "account.h"
#include "transaction.h"
#include "fileops.h"

  //   Account Functions 
void creatAccount(struct Account *acc){
    printf("Enter Account Number: ");
    scanf("%d", &acc->accNo);

    printf("Enter Name: ");
    scanf("%s", acc->name);

    printf("Enter phone Number: ");
    scanf("%s", acc->phone);

    printf("Enter Initial Balance: ");
    scanf("%lf", &acc->balance);
}

void displayAccount(struct Account acc){
printf("\n--- Account Details---\n");

printf("Account No: %d\n",acc.accNo);
printf("Name: %s\n",acc.name);
printf("Phone: %s\n",acc.phone);
printf("Balance: %.2lf\n",acc.balance);
}

  // Transaction Functions
  void deposite(struct Account *acc, double amount){
    acc->balance = acc->balance + amount;
  } 
   void withdraw(struct Account *acc, double amount){
    if(amount <= acc->balance){
        acc->balance = acc->balance - amount;
    } 
    else{
        printf("Insufficient Balance:\n");
    }
   }

   void cheakBalance(struct Account acc){
    printf("Current Balance: %.2lf\n",acc.balance);
   }

     // File operations 
     void saveAccount(struct Account acc){
        FILE *fp = fopen("accounts.dat","ab");
        fwrite(&acc, sizeof(acc), 1, fp);
        fclose(fp);
     }

     int loadAccount(struct Account *acc, int accNo){
        FILE *fp = fopen("accounts.dat","rb");
        if(!fp){
            return 0;
        }
        while(fread(acc,sizeof(*acc), 1, fp)){
            if(acc->accNo == accNo){
                fclose(fp);
                return 1;
            }
        }
        fclose(fp);
        return 0;
     }

     void saveTransaction(int accNo, char type[], double amount){
        FILE *fp = fopen("transaction.txt","a");
        fprintf(fp,"Account: %d | %s | Amount: %.2lf\n",accNo, type, amount);
        fclose(fp);
     }

     void showTransactions(int accNo){
        FILE *fp = fopen("transaction.txt","r");
                char line[200];

                printf("\n---Transaction History---\n");
                while(fgets(line,sizeof(line), fp)){
                    if(strstr(line,"Account")){
                        printf("%s", line);
                    }
                }
                fclose(fp);
        
     }


  // main Program

int main(){

  struct Account acc;
  int choice, accNo;
  double amount;

  do{
    printf("\n BANK MANAGEMENT SYSTEM\n");

    printf("1. Open new Account\n");
    printf("2. Deposite Money\n");
    printf("3. Withdraw Money\n");
    printf("4. Balance Inquiry\n");
    printf("5. Transaction History\n");
    printf("0. Exit\n");

    printf("Enter choice: ");
    scanf("%d",&choice);

     switch (choice){
        case 1:
        creatAccount(&acc);
        saveAccount(acc);
        printf("Account created successfully\n");
        break;

        case 2:
        printf("Enter Account No: ");
        scanf("%d", &accNo);
        if(loadAccount(&acc,accNo)){
            printf("Enter Amount: ");
            scanf("%lf", &amount);
            deposite(&acc, amount);
            saveTransaction(accNo,"Deposite",amount);
            printf("Deposite Successfully\n");
        }
        else{
            printf("Acount Not Found\n");
            break;
        }

        case 3:
        printf("Enter Account No: ");
        scanf("%d",&accNo);
        if(loadAccount(&acc, accNo)){
            printf("Enter Amount: ");
            scanf("%lf", &amount);
            withdraw(&acc,amount);
            saveTransaction(accNo,"withdraw",amount);
        }
        else{
            printf("Account Not Found\n");
            break;
        }

        case 4:
        printf("Enter Account No: ");
        scanf("%d", &accNo);
        if(loadAccount(&acc,accNo)){
            cheakBalance(acc);
        }
        else{
            printf("Account Not Found\n");
            break;
        }

        case 5:
        printf("Enter Account No: ");
        scanf("%d",&accNo);
        showTransactions(accNo);
        break;
     }
  } 
  while (choice != 0);

return 0;
}