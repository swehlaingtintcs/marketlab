#include "OrderBook.h" 
#include <vector>
#include <algorithm>
#include <stdexcept>
#include <iostream>
#include <iomanip>
using namespace std;

void OrderBook::insertRestingOrder(const Order& order) { 
    if (order.side == Side::Buy) { 
        bids[order.priceTicks].push_back(order); 
    }
    else { 
        asks[order.priceTicks].push_back(order); 
    }
}

std::optional<int> OrderBook::bestBid() const { 
    if (bids.empty()) { 
        return std::nullopt; 
    }
    return bids.begin()->first; 
}

std::optional<int> OrderBook::bestAsk() const { 
    if (asks.empty()) { 
        return std::nullopt; 
    }
    return asks.begin()->first; 
}

vector<Trade> OrderBook::limitOrder(Order& order) { 
    if (order.remainingQuantity <= 0 || order.priceTicks <= 0) { 
        throw std::invalid_argument("Limit order requires positive quantity and price"); 
    }
    if (hasActiveOrder(order.id)) { 
        throw std::invalid_argument("Order ID is already active"); 
    }
    Side side = order.side; 
    vector<Trade> trades; 
    if (side == Side::Buy) { 
        while (order.remainingQuantity > 0 && !asks.empty() && asks.begin()->first <= order.priceTicks) { 
            Trade trade; 
            auto level = asks.begin(); 

            Order& restingSell = level->second.front(); 
            int fillQuantity = min(restingSell.remainingQuantity, order.remainingQuantity); 

            trade.buyOrderID = order.id; 
            trade.sellOrderID = restingSell.id; 
            trade.filledQuantity = fillQuantity; 
            trade.executionPrice = restingSell.priceTicks; 
            trades.push_back(trade); 

            order.remainingQuantity -= fillQuantity; 
            restingSell.remainingQuantity -= fillQuantity; 

            if (restingSell.remainingQuantity == 0) { 
                level->second.pop_front();  
                if (level->second.empty()) { 
                    asks.erase(level); 
                }
            }
        }
        if (order.remainingQuantity > 0) { 
            insertRestingOrder(order); 
        }
    }
    else { 
        while (order.remainingQuantity > 0 && !bids.empty() && bids.begin()->first >= order.priceTicks) { 
            Trade trade; 
            auto level = bids.begin(); 

            Order& restingBid = level->second.front(); 
            int fillQuantity = min(restingBid.remainingQuantity, order.remainingQuantity); 

            trade.buyOrderID = restingBid.id; 
            trade.sellOrderID = order.id; 
            trade.executionPrice = restingBid.priceTicks; 
            trade.filledQuantity = fillQuantity; 
            trades.push_back(trade); 

            restingBid.remainingQuantity -= fillQuantity; 
            order.remainingQuantity -= fillQuantity; 

            if (restingBid.remainingQuantity == 0) { 
                level->second.pop_front(); 
                if (level->second.empty()) { 
                    bids.erase(level); 
                }
            }
        }
        if (order.remainingQuantity > 0) { 
            insertRestingOrder(order); 
        }
    }
    return trades; 
}

vector<Trade> OrderBook::marketOrder(Order& order) { 
    if (order.remainingQuantity <= 0) { 
        throw std::invalid_argument("Market order requires positive quantity");
    }
    if (hasActiveOrder(order.id)) { 
        throw std::invalid_argument("Order ID is already active"); 
    }
    Side side = order.side; 
    vector<Trade> trades; 
    if (side == Side::Buy) { 
        while (order.remainingQuantity > 0 && !asks.empty()) { 
            Trade trade; 
            auto level = asks.begin(); 

            Order& restingSell = level->second.front(); 
            int fillQuantity = min(order.remainingQuantity, restingSell.remainingQuantity); 

            trade.buyOrderID = order.id; 
            trade.sellOrderID = restingSell.id; 
            trade.executionPrice = restingSell.priceTicks; 
            trade.filledQuantity = fillQuantity; 
            trades.push_back(trade); 
            
            restingSell.remainingQuantity -= fillQuantity; 
            order.remainingQuantity -= fillQuantity; 

            if (restingSell.remainingQuantity == 0) { 
                level->second.pop_front(); 
                if (level->second.empty()) { 
                    asks.erase(level); 
                }
            }
        }
    }
    else { 
        while (order.remainingQuantity > 0 && !bids.empty()) { 
            Trade trade; 
            auto level = bids.begin(); 

            Order& restingBid = level->second.front(); 
            int fillQuantity = min(restingBid.remainingQuantity, order.remainingQuantity); 

            trade.buyOrderID = restingBid.id; 
            trade.sellOrderID = order.id; 
            trade.executionPrice = restingBid.priceTicks; 
            trade.filledQuantity = fillQuantity;
            trades.push_back(trade); 

            restingBid.remainingQuantity -= fillQuantity; 
            order.remainingQuantity -= fillQuantity; 

            if (restingBid.remainingQuantity == 0) { 
                level->second.pop_front(); 
                if (level->second.empty()) { 
                    bids.erase(level); 
                }
            }
        }
    }
    return trades; 
}

bool OrderBook::cancelOrder(int orderID) { 
    for (auto& [priceTick, orders] : asks) { 
        for (auto it = orders.begin(); it != orders.end(); it++) { 
            if (it->id == orderID) { 
                orders.erase(it); 

                if (orders.empty()) { 
                    asks.erase(priceTick); 
                }

                return true; 
            }
        }
    }
    for (auto& [priceTick, orders] : bids) { 
        for (auto it = orders.begin(); it != orders.end(); it++) { 
            if (it->id == orderID) { 
                orders.erase(it); 

                if (orders.empty()) { 
                    bids.erase(priceTick); 
                }
                return true; 
            }
        }
    }
    return false; 
}

bool OrderBook::hasActiveOrder(int orderID) const { 
    for (auto& [priceTick, orders] : asks) { 
        for (const Order& order : orders) { 
            if (order.id == orderID) return true; 
        }
    }
    for (auto& [priceTick, orders] : bids) { 
        for (const Order& order : orders) { 
            if (order.id == orderID) return true; 
        }
    }
    return false; 
}

void OrderBook::printBook(ostream& out) const { 
    out << "Order Book" << "\n"; 
    out << left << setw(8) << "ID" << setw(8) << "Side" << setw(12) << "PriceTicks" << "Quantity\n"; 
    out << "========================================\n"; 
    for (auto& [priceTick, orders] : bids) { 
        for (const Order& order : orders) { 
            out << setw(8) << order.id << setw(8) << "Buy" << setw(12) << priceTick << order.remainingQuantity << '\n'; 
        }
    } 
    for (auto& [priceTick, orders] : asks) { 
        for (const Order& order : orders) { 
            out << setw(8) << order.id << setw(8) << "Sell" << setw(12) << priceTick << order.remainingQuantity << '\n'; 
        }
    }

}