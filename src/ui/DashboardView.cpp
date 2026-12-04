#include "ui/DashboardView.h"
#include "Wallet.h"
#include "ConsoleUtils.h"
#include <iostream>
#include <iomanip>

void DashboardView::renderDashboard(const Wallet* wallets, int walletCount, const std::string& statusBanner) {
    using namespace ConsoleUtils;
    long long totalBalance = getTotalBalance(wallets, walletCount);

    std::cout << CYAN << "╭──────────────────────────────────────────────────────────────────────────────╮\n"
              << "│" << BOLD << "                   PERSONAL FINANCE MANAGER - DASHBOARD                       " << RESET << CYAN << "│\n"
              << "├──────────────────────────────────────────────────────────────────────────────┤\n" << RESET;
    std::string netWorthLine = "  Total Net Worth : " + formatMoney(totalBalance);
    std::cout << CYAN << "│ " << RESET << BOLD << GREEN << fitText(netWorthLine, 76) << RESET << CYAN << " │\n" << RESET;

    if (!statusBanner.empty()) {
        const char* bannerColor = (statusBanner.find("[!]") != std::string::npos) ? RED : YELLOW;
        std::cout << CYAN << "│ " << RESET << bannerColor << fitText("  " + statusBanner, 76) << RESET << CYAN << " │\n" << RESET;
    }

    std::cout << DIM
              << "├────────┬────────────────────────────┬──────────────────────┬─────────────────┤\n"
              << "│ " << RESET << BOLD << "ID    " << RESET << DIM
              << " │ " << RESET << BOLD << "WALLET NAME               " << RESET << DIM
              << " │ " << RESET << BOLD << "             BALANCE" << RESET << DIM
              << " │ " << RESET << BOLD << "SHARE          " << RESET << DIM << " │\n"
              << "├────────┼────────────────────────────┼──────────────────────┼─────────────────┤\n" << RESET;

    if (walletCount == 0 || wallets == nullptr) {
        std::cout << DIM << "│ " << RESET << YELLOW
                  << fitText("No wallets available. Select [1] Manage Wallets to create one.", 76)
                  << RESET << DIM << " │\n" << RESET;
    } else {
        for (int i = 0; i < walletCount; ++i) {
            int pct = (totalBalance > 0)
                      ? static_cast<int>((static_cast<double>(wallets[i].balance) / totalBalance) * 100.0 + 0.5)
                      : 0;
            std::string pctText = std::to_string(pct) + "%";

            std::cout << DIM << "│ " << RESET
                      << fitText(std::to_string(wallets[i].id), 6)
                      << DIM << " │ " << RESET
                      << fitText(wallets[i].name, 26)
                      << DIM << " │ " << RESET
                      << GREEN << fitText(formatMoney(wallets[i].balance), 20, true) << RESET
                      << DIM << " │ " << RESET;

            // Thanh tỷ trọng 10 khối + 1 khoảng trắng + 4 ký tự phần trăm = 15 cột
            printBar(wallets[i].balance, totalBalance, 10, CYAN);
            std::cout << " " << fitText(pctText, 4, true)
                      << DIM << " │\n" << RESET;
        }
    }

    std::cout << DIM << "╰────────┴────────────────────────────┴──────────────────────┴─────────────────╯\n" << RESET;
}