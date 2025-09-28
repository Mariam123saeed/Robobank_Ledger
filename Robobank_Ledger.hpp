#ifndef ROBOBANK_LEDGER_HPP
#define ROBOBANK_LEDGER_HPP

#define TX_DEPOSIT      0 
#define TX_WITHDRAWAL   1
#define TX_FEE          2
#define TX_INTEREST     3
#define TX_TRANSFER_IN  4
#define TX_TRANSFER_OUT 5

// Original array/pointer based functions
int find_account_index(const char** ac_account_id, int ac_count, const char* account_id);
int get_or_create_account(const char** ac_account_id, int* ac_balance, int ac_capacity, int& ac_count, const char* account_id);
void apply_one(const char** ac_account_id, int* ac_balance, int ac_capacity, int& ac_count, const char* account_id, int tx_type, int amount_cents);
void apply_all(const char** tx_account_id, const int* tx_type, const int* tx_amount_cents, int tx_count, const char** ac_account_id, int* ac_balance, int ac_capacity, int& ac_count);
int balance_of(const char** ac_account_id, const int* ac_balance, int ac_count, const char* account_id);
void bank_summary(const int* tx_type, const int* tx_amount_cents, int tx_count, const int* ac_balance, int ac_count, int& out_total_deposits, int& out_total_withdrawals, int& out_total_fees, int& out_total_interest, int& out_net_exposure);

void test_ledger_functions();
void RoboBank_Ledger_APP();
#endif