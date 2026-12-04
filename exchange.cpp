#include "exchange.hpp"
// WRITE YOUR CODE HERE

void Exchange::MakeDeposit(std::string username, std::string asset, int amount)
{
  portfolio.try_emplace(username);
  portfolio.at(username).try_emplace(asset, 0);
  portfolio.at(username).at(asset) += amount;
  //std::cout << username << " has " << portfolio.at(username).at(asset) << " " << asset << std::endl;
}
void Exchange::PrintUserPortfolios(std::ostream &os)
{
    os << "User Portfolios (in alphabetical order):\n";

    for (const auto& user : portfolio)
    {
        os << user.first << "'s Portfolio: ";

        for (const auto& asset : user.second)
        {
            os << asset.second << " "
               << asset.first << ", ";
        }

        os << '\n';
    }
}
bool Exchange::MakeWithdrawal(std::string username, std::string asset, int amount)
{
  if(portfolio.at(username).at(asset) < amount)
  {
    //std::cout << username << " has " << portfolio.at(username).at(asset) << " " << asset <<"FAIL" <<std::endl;
    return false;
  }
  else
  {
    portfolio.at(username).at(asset) -= amount;
    //std::cout<<username << " has " << portfolio.at(username).at(asset) << " " <<asset << std::endl;
    return true;
  }
  
}
bool Exchange::AddOrder(Order order)
{
  if(order.side == "Buy")
  {
    if(!portfolio.contains(order.username))
    {
      return false;
    }
    if(!portfolio.at(order.username).contains("USD"))
    {
      return false;
    }
    
    if(order.amount*order.price > portfolio.at(order.username).at("USD"))
    {
      return false;
    }
    else
    {
      portfolio.at(order.username).at("USD") -= order.amount*order.price;
    }
  }
  else
  {
    if(!portfolio.contains(order.username))
    {
      return false;
    }
    if(!portfolio.at(order.username).contains(order.asset))
    {
      return false;
    }
    if(order.amount > portfolio.at(order.username).at(order.asset))
    {
      return false;
    }
    else
    {
      portfolio.at(order.username).at(order.asset) -= order.amount;
    }
  }
  std::vector<size_t> candidates;
  for(size_t i{0}; i<openOrders.size(); i++)
    {
      if(order.side == "Buy")
      {
      if((openOrders.at(i).asset == order.asset) && openOrders.at(i).side == "Sell" &&openOrders.at(i).price<=order.price)
        {
          candidates.push_back(i);
        }
      }
      else if(order.side == "Sell") 
      {
        if((openOrders.at(i).asset == order.asset) && openOrders.at(i).side == "Buy" &&openOrders.at(i).price>=order.price)
        {
          candidates.push_back(i);
        }
      }
    }
     std::stable_sort(candidates.begin(), candidates.end(),[&](size_t a, size_t b){if(order.side == "Buy"){return openOrders.at(a).price < openOrders.at(b).price;} else{return openOrders.at(a).price > openOrders.at(b).price;}});
  for(size_t i{0}; i<candidates.size()&&order.amount >0; i++)
    {
      size_t index = candidates.at(i);
      int tradeAmount = std::min(openOrders.at(index).amount, order.amount);   
      if((openOrders.at(index).asset == order.asset) && order.side == "Buy" && openOrders.at(index).side == "Sell" &&openOrders.at(index).price<=order.price)
      {
        openOrders.at(index).amount -= tradeAmount;
        order.amount -= tradeAmount;
        MakeDeposit(openOrders.at(index).username, "USD", tradeAmount*order.price);
        MakeDeposit(order.username, order.asset, tradeAmount);
        Trade trade{order.username, openOrders.at(index).username, order.asset, tradeAmount, order.price};
        tradeHistory.push_back(trade);
        Order filledExisting = openOrders.at(index);
        filledExisting.amount = tradeAmount;
        Order filledNew = order;
        filledNew.amount = tradeAmount;
        filledOrders.push_back(filledExisting);
        filledOrders.push_back(filledNew);
      }
      if((openOrders.at(index).asset == order.asset) && openOrders.at(index).side == "Buy" &&order.side == "Sell" && openOrders.at(index).price>=order.price)
      {
        openOrders.at(index).amount -= tradeAmount;
        order.amount -= tradeAmount;
        MakeDeposit(openOrders.at(index).username, order.asset, tradeAmount);
        MakeDeposit(order.username, "USD", tradeAmount*order.price);
        MakeDeposit(openOrders.at(index).username, "USD",(openOrders.at(index).price - order.price) * tradeAmount);
        Trade trade{openOrders.at(index).username, order.username, order.asset, tradeAmount, order.price};
        tradeHistory.push_back(trade);
        Order filledExisting = openOrders.at(index);
        filledExisting.amount = tradeAmount;
        Order filledNew = order;
        filledNew.amount = tradeAmount;
        filledOrders.push_back(filledExisting);
        filledOrders.push_back(filledNew);
      }
      
    }
    if(order.amount > 0)
    {
      openOrders.push_back(order);
    }
    std::erase_if(openOrders, [](const Order& existing) {return existing.amount == 0;});
 return true;   
}
void Exchange::PrintUsersOrders(std::ostream &os)
{
    for (const auto& user : portfolio)
    {
        os << user.first << "'s Open Orders:\n";

        for (const auto& order : openOrders)
        {
            if (order.username == user.first)
            {
                os << order << "\n";
            }
        }

        os << user.first << "'s Filled Orders:\n";

        for (const auto& order : filledOrders)
        {
            if (order.username == user.first)
            {
                os << order << "\n";
            }
        }
    }
}
void Exchange::PrintTradeHistory(std::ostream &os)
{
  os << "Trade History (in chronological order):\n";

    for (size_t i{0}; i < tradeHistory.size(); i++)
    {
        os << tradeHistory.at(i).buyer_username
           << " Bought "
           << tradeHistory.at(i).amount
           << " of "
           << tradeHistory.at(i).asset
           << " From "
           << tradeHistory.at(i).seller_username
           << " for "
           << tradeHistory.at(i).price
           << " USD\n";
    }
}
void Exchange::PrintBidAskSpread(std::ostream &os)
{
    struct Prices {
        int highestBuy = 0;
        int lowestSell = 0;
        bool hasBuy = false;
        bool hasSell = false;
    };

    std::map<std::string, Prices> spreads;

    for (const auto& order : openOrders)
    {
        spreads.try_emplace(order.asset);
        Prices& prices = spreads.at(order.asset);

        if (order.side == "Buy")
        {
            if (!prices.hasBuy || order.price > prices.highestBuy)
            {
                prices.highestBuy = order.price;
                prices.hasBuy = true;
            }
        }
        else if (order.side == "Sell")
        {
            if (!prices.hasSell || order.price < prices.lowestSell)
            {
                prices.lowestSell = order.price;
                prices.hasSell = true;
            }
        }
    }

    os << "Asset Bid Ask Spread (in alphabetical order):\n";

    for (const auto& entry : spreads)
    {
        os << entry.first << ": Highest Open Buy = ";

        if (entry.second.hasBuy)
            os << entry.second.highestBuy;
        else
            os << "NA";

        os << " USD and Lowest Open Sell = ";

        if (entry.second.hasSell)
            os << entry.second.lowestSell;
        else
            os << "NA";

        os << " USD\n";
    }
}
std::vector<Order> Exchange::GetOpenOrders()
{
  return openOrders;
}