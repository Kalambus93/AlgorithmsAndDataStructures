import std;
import algsort;
import tllist;

int main()
{
    std::vector<int> vec = {4, 2, 8, 3, 1, 342, 3256, 23};
    stats test_comb_sort = SimpleInclusion(vec);
    std::println("Vector: {}", vec);
    std::println("Copy count: {}, Comparison count: {}", test_comb_sort.copy_count, test_comb_sort.comparison_count);
    return 0;
}