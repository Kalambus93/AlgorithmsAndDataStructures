import std;
import algsort;
import tllist;

void TestA(std::vector<int> sizes, int flag, int count_rand_arr)
{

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
                temp = generateRandom(size);

                stats result = NaturalTwoWayMergeSort(temp);

                average_copy += result.copy_count;
                average_comparison += result.comparison_count;
            }
            float average_copy_f = average_copy / 100.0f;
            float average_comparison_f = average_comparison / 100.0f;
            std::println("Average copy: {}, Average comparison: {}", average_copy_f, average_comparison_f);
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
                temp = generateRandom(size);

                stats result = CombSort(temp);

                average_copy += result.copy_count;
                average_comparison += result.comparison_count;
            }
            float average_copy_f = average_copy / 100.0f;
            float average_comparison_f = average_comparison / 100.0f;
            std::println("Average copy: {}, Average comparison: {}", average_copy_f, average_comparison_f);
        }
        break;

    case 2:
        std::println("SimpleInclusion");
        for (int size : sizes)
        {
            std::println("{} arrays with {} size", count_rand_arr, size);
            long int average_copy = 0;
            long int average_comparison = 0;
            for (int i = 0; i < count_rand_arr; ++i)
            {
                std::vector<int> temp(size);
                temp = generateRandom(size);

                stats result = SimpleInclusion(temp);

                average_copy += result.copy_count;
                average_comparison += result.comparison_count;
            }
            float average_copy_f = average_copy / 100.0f;
            float average_comparison_f = average_comparison / 100.0f;
            std::println("Average copy: {}, Average comparison: {}", average_copy_f, average_comparison_f);
        }
        break;
    }
}

// 0 - двухпутевое, 1 -расческа, 2-вставки
int main()
{
    std::vector<int> sizes = {1000, 2000, 3000, 10000, 25000, 50000};

    std::cout << "Начинаем тестирование алгоритмов...\n";

    TestA(sizes, 0, 100);
    TestA(sizes, 1, 100);
    TestA(sizes, 2, 1);

    return 0;
}