import std;
import algsort;
import tllist;

void TestA(std::vector<int> sizes, int flag, int count_rand_arr, int flag_point, std::string file_name)
{
    std::ofstream out(file_name);
    if (!out)
    {
        std::println("No open {}", file_name);
        return;
    }
    std::println(out, "size;avg_comparison;avg_copy");

    switch (flag)
    {
    case 0:
        std::println("NaturalTwoWayMergeSort");
        for (int size : sizes)
        {
            std::println("{} arrays with {} size", count_rand_arr, size);
            long int average_copy = 0;
            long int average_comparison = 0;
            for (int i = 0; i < count_rand_arr; ++i)
            {
                std::vector<int> temp(size);
                switch (flag_point)
                {
                case 0:
                    temp = generateRandom(size);
                    break;
                case 1:
                    temp = generateSorted(size);
                    break;
                case 2:
                    temp = generateReverseSorted(size);
                    break;
                }
                stats result = NaturalTwoWayMergeSort(temp);

                average_copy += result.copy_count;
                average_comparison += result.comparison_count;
            }
            double average_copy_f = (double)average_copy / count_rand_arr;
            double average_comparison_f = (double)average_comparison / count_rand_arr;
            std::println("Average copy: {}, Average comparison: {}", average_copy_f, average_comparison_f);
            std::println(out, "{};{:.2f};{:.2f}", size, average_comparison_f, average_copy_f);
        }
        break;

    case 1:
        std::println("CombSort");
        for (int size : sizes)
        {
            std::println("{} arrays with {} size", count_rand_arr, size);
            long int average_copy = 0;
            long int average_comparison = 0;
            for (int i = 0; i < count_rand_arr; ++i)
            {
                std::vector<int> temp(size);
                switch (flag_point)
                {
                case 0:
                    temp = generateRandom(size);
                    break;
                case 1:
                    temp = generateSorted(size);
                    break;
                case 2:
                    temp = generateReverseSorted(size);
                    break;
                }

                stats result = CombSort(temp);

                average_copy += result.copy_count;
                average_comparison += result.comparison_count;
            }
            double average_copy_f = (double)average_copy / count_rand_arr;
            double average_comparison_f = (double)average_comparison / count_rand_arr;
            std::println("Average copy: {}, Average comparison: {}", average_copy_f, average_comparison_f);
            std::println(out, "{};{:.2f};{:.2f}", size, average_comparison_f, average_copy_f);
        }
        break;

    case 2:
        std::println("SimpleInclusion");
        for (int size : sizes)
        {
            if (size > 3000)
            {
                break;
            }
            std::println("{} arrays with {} size", count_rand_arr, size);
            long int average_copy = 0;
            long int average_comparison = 0;
            for (int i = 0; i < count_rand_arr; ++i)
            {
                std::vector<int> temp(size);
                switch (flag_point)
                {
                case 0:
                    temp = generateRandom(size);
                    break;
                case 1:
                    temp = generateSorted(size);
                    break;
                case 2:
                    temp = generateReverseSorted(size);
                    break;
                }

                stats result = SimpleInclusion(temp);

                average_copy += result.copy_count;
                average_comparison += result.comparison_count;
            }
            double average_copy_f = (double)average_copy / count_rand_arr;
            double average_comparison_f = (double)average_comparison / count_rand_arr;
            std::println("Average copy: {}, Average comparison: {}", average_copy_f, average_comparison_f);
            std::println(out, "{};{:.2f};{:.2f}", size, average_comparison_f, average_copy_f);
        }
        break;
    }
}

// 0 - двухпутевое, 1 - расческа, 2 - вставки
// 0 - a, 1 - b, 2 - c
int main()
{
    std::vector<int> sizes = {1000, 2000, 3000, 10000, 25000, 50000};

    std::cout << "Test\n";

    TestA(sizes, 0, 100, 0, "natural_random.csv");
    TestA(sizes, 0, 100, 1, "natural_sorted.csv");
    TestA(sizes, 0, 100, 2, "natural_reverse.csv");
    TestA(sizes, 1, 100, 0, "comb_random.csv");
    TestA(sizes, 1, 100, 1, "comb_sorted.csv");
    TestA(sizes, 1, 100, 2, "comb_reverse.csv");
    TestA(sizes, 2, 1, 0, "insertion_random.csv");
    TestA(sizes, 2, 1, 1, "insertion_sorted.csv");
    TestA(sizes, 2, 1, 2, "insertion_reverse.csv");

    return 0;
}