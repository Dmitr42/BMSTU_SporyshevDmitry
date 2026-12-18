int hanoi(int n, int from, int to, int aux)
{
    if (n == 1)
    {
        std::cout << "  " << from << " -> " << to << "\n";
        return 1;
    }
    int moves = hanoi(n - 1, from, aux, to);
    std::cout << "  " << from << " -> " << to << "\n";
    ++moves;
    moves += hanoi(n - 1, aux, to, from);
    return moves;
}