import std;
import algsort;

int main()
{
    std::vector<int> vec = {4, 2, 8, 3, 1, 34, 342, 3256, 23};
    CombSort(vec);
    std::println("{}", vec);
    return 0;
}