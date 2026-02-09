struct Order {
    int id = 0;
    int price = 0;
    int time = 0;
    int volume = 0;
    side type = side::Buy; // 1 for buy, 0 for sell

    Order() = default; 
};