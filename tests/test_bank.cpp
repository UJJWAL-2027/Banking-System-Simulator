#define CATCH_CONFIG_MAIN
#include "catch.hpp"
#include "Bank.h"

TEST_CASE("Bank basic operations") {
    Bank bank;
    int uid = bank.create_user("Alice", "pwd");
    int acc = bank.create_account(uid, "SAVINGS", 100);
    REQUIRE_NOTHROW(bank.deposit(acc, 50));
    REQUIRE_NOTHROW(bank.withdraw(acc, 30));
}
