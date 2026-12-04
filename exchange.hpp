#pragma once
#include <iostream>
#include <map>
#include <string>
#include <vector>
#include <algorithm>
#include "useraccount.hpp"
#include "utility.hpp"

class Exchange 
{
// WRITE YOUR CODE HERE
private:
std::map<std::string, std::map<std::string, int>> portfolio;
std::vector<Order> openOrders;
std::vector<Trade> tradeHistory;
std::vector<Order> filledOrders;

public:
  void MakeDeposit(std::string username, std::string asset, int amount);
  void PrintUserPortfolios(std::ostream &os);
  bool MakeWithdrawal(std::string username, std::string asset, int amount);
  bool AddOrder(Order order);
  void PrintUsersOrders(std::ostream &os);
  void PrintTradeHistory(std::ostream &os);
  void PrintBidAskSpread(std::ostream &os);
  std::vector<Order> GetOpenOrders();
};