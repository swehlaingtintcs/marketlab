#pragma once 

enum class Side { 
    Buy, 
    Sell
}; 

struct Order { 
    int id; 
    Side side; 
    int priceTicks; 
    int remainingQuantity;
}; 