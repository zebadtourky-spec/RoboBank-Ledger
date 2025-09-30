#include <iostream>
#include <cstring>
#include "function.h"
#include "cal.h"
using namespace std;

int main() {
    char continu = 'c';

    char ac_account_id[MAX_ACCOUNTS][MAX_ID_LEN];
    int ac_balance[MAX_ACCOUNTS];
    strcpy(ac_account_id[0], "CHK-001"); ac_balance[0] = 1000;
    strcpy(ac_account_id[1], "SAV-010"); ac_balance[1] = 2000;
    strcpy(ac_account_id[2], "CHK-002"); ac_balance[2] = 3000;
    int ac_count = 3;

    char tx_account_id[MAX_ACCOUNTS][MAX_ID_LEN];
    int tx_type[MAX_ACCOUNTS];
    int tx_amount_cents[MAX_ACCOUNTS];
    int tx_count = 0;

    char ID[MAX_ID_LEN];
    int index, type, amount, balance;
    int deposits=0, withdrawals=0, fees=0, interest=0, net=0;
    char cont_tx;

    do {
        int choice;
        cout << "============== RoboBank Ledger =================="<<endl;
        cout << "1. Get or create account\n";
        cout << "2. Apply one (record transaction)\n";
        cout << "3. Apply all + summary\n";
        cout << "4. Balance of\n";
        cout << "0. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch(choice) {
            case 1:
                cout << "Enter account ID: ";
                cin >> ID;
                index = find_account_index(ac_account_id, ac_count, ID);
                if(index != -1) {
                    cout << "Account exists at index [" << index << "] with balance " << ac_balance[index] <<endl;
                } else {
                    index = get_or_create_account(ac_account_id, ac_balance, MAX_ACCOUNTS, ac_count, ID);
                    if(index != -1)
                        cout << "Account created at index [" << index << "] with balance 0 cents\n";
                    else
                        cout << "Cannot create account: capacity full\n";
                }
                break;

            case 2:
                cont_tx = 'y';
                while(cont_tx == 'y') {
                    if(tx_count >= MAX_ACCOUNTS) {
                        cout << "Transaction limit reached!\n";
                        break;
                    }

                    cout << "Enter account ID: "; cin >> ID;
                    cout << "Transaction type (0=Deposit,1=Withdrawal,2=Fee,3=Interest,4=TransferIn,5=TransferOut): "; cin >> type;
                    cout << "Amount (cents): "; cin >> amount;

                    strcpy(tx_account_id[tx_count], ID);
                    tx_type[tx_count] = type;
                    tx_amount_cents[tx_count] = amount;
                    tx_count++;

                    cout << "Transaction recorded.\n";
                    cout << "Add another transaction? (y/n): "; cin >> cont_tx;
                }
                break;

            case 3:
                apply_all(tx_account_id, tx_type, tx_amount_cents, tx_count,
                          ac_account_id, ac_balance, MAX_ACCOUNTS, ac_count);

                cout << "\nBalances after apply_all:\n";
                for(int i=0;i<ac_count;i++)
                    cout << ac_account_id[i] << " = " << ac_balance[i] << " cents\n";

                bank_summary(tx_type, tx_amount_cents, tx_count, ac_balance, ac_count,
                             deposits, withdrawals, fees, interest, net);

                cout << "\n--- Bank Summary ---\n";
                cout << "Total Deposits = " << deposits << " cents\n";
                cout << "Total Withdrawals = " << withdrawals << " cents\n";
                cout << "Total Fees = " << fees << " cents\n";
                cout << "Total Interest = " << interest << " cents\n";
                cout << "Net Exposure = " << net << " cents\n";

                tx_count = 0;
                break;

            case 4:
                cout << "Enter account ID: "; cin >> ID;
                balance = balance_of(ac_account_id, ac_balance, ac_count, ID);
                cout << "Balance = " << balance << " cents\n";
                break;

            case 0:
                cout << "Goodbye!\n";
                break;

            default:
                cout << "Invalid choice!\n";
        }
            cout << "\nIf you want to continue enter c: ";
            cin >> continu;


    } while(continu=='c');

    cout << "\nThanks for using RoboBank Ledger!\n";
    return 0;
}
